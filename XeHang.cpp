#include "XeHang.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

// Constructor XeHang
XeHang::XeHang(int _id, int _start, int _end) 
    : id(_id), diemXuatPhat(_start), diemDich(_end), tongKhoangCach(0) {}

/**
 * Tìm đường đi cho xe trên đồ thị
 */
void XeHang::timDuong(DoThi& dt) {
    duongDi = dt.dijkstra(diemXuatPhat, diemDich);
    
    if (duongDi.empty()) {
        cout << "Xe " << id << ": Khong tim thay duong tu " 
             << diemXuatPhat << " den " << diemDich << endl;
    } else {
        tinhKhoangCach(dt);
        dt.danhDauCanh(duongDi); // Đánh dấu cạnh đã dùng
    }
}

/**
 * Tính tổng khoảng cách của lộ trình
 */
void XeHang::tinhKhoangCach(DoThi& /* dt */) {
    tongKhoangCach = 0;
    // Note: Cần access vào trọng số
    // Tạm thời để 0
}

/**
 * Hiển thị lộ trình của xe
 */
void XeHang::hienThiLoTrinh() const {
    cout << "Xe " << setw(2) << id << ": ";
    
    if (duongDi.empty()) {
        cout << "Khong co tuyen duong!" << endl;
        return;
    }
    
    for (size_t i = 0; i < duongDi.size(); i++) {
        cout << duongDi[i];
        if (i < duongDi.size() - 1) {
            cout << " -> ";
        }
    }
    cout << " (Khoang cach: " << tongKhoangCach << ")" << endl;
}

// ==================== QuanLyXe ====================

// Constructor QuanLyXe
QuanLyXe::QuanLyXe(int khoTrungTam) : diemKhoTrungTam(khoTrungTam) {}

/**
 * Thêm xe vào danh sách
 */
void QuanLyXe::themXe(int id, int start, int end) {
    danhSachXe.push_back(XeHang(id, start, end));
}

/**
 * Tìm đường cho tất cả xe (tránh trùng cạnh)
 * Sử dụng thuật toán K-Shortest Disjoint Paths
 */
void QuanLyXe::timDuongChoTatCaXe(DoThi& dt) {
    cout << "\n=== BAT DAU TIM DUONG CHO CAC XE ===" << endl;
    
    // Đặt lại trạng thái đồ thị
    dt.reset();
    
    // Tìm đường cho từng xe
    for (auto& xe : danhSachXe) {
        // Giai đoạn 1: Từ xuất phát đến đích
        cout << "\nTim duong cho Xe " << xe.getId() 
             << " (tu " << xe.getDiemXuatPhat() 
             << " den " << xe.getDiemDich() << ")..." << endl;
        xe.timDuong(dt);
        
        if (xe.coTuyenDuong()) {
            cout << "Da tim thay tuyen: ";
            xe.hienThiLoTrinh();
        }
    }
    
    // Sau khi giao hàng, tất cả xe về kho trung tâm
    cout << "\n=== TIM DUONG VE KHO TRUNG TAM ===" << endl;
    for (auto& xe : danhSachXe) {
        if (!xe.coTuyenDuong()) continue;
        
        int diemCuoi = xe.getDuongDi().back();
        if (diemCuoi == diemKhoTrungTam) {
            cout << "Xe " << xe.getId() << " da o kho trung tam." << endl;
            continue;
        }
        
        cout << "Tim duong cho Xe " << xe.getId() 
             << " ve kho (tu " << diemCuoi 
             << " den " << diemKhoTrungTam << ")..." << endl;
        
        vector<int> duongVe = dt.dijkstra(diemCuoi, diemKhoTrungTam);
        if (!duongVe.empty()) {
            dt.danhDauCanh(duongVe);
            cout << "Tuyen ve: ";
            for (size_t i = 0; i < duongVe.size(); i++) {
                cout << duongVe[i];
                if (i < duongVe.size() - 1) cout << " -> ";
            }
            cout << endl;
        } else {
            cout << "Khong tim thay duong ve kho!" << endl;
        }
    }
}

/**
 * Hiển thị tất cả lộ trình
 */
void QuanLyXe::hienThiTatCaLoTrinh() const {
    if (danhSachXe.empty()) {
        cout << "Chua co xe nao!" << endl;
        return;
    }
    
    cout << "\n=== DANH SACH LO TRINH CAC XE ===" << endl;
    cout << string(60, '=') << endl;
    
    for (const auto& xe : danhSachXe) {
        xe.hienThiLoTrinh();
    }
    
    cout << string(60, '=') << endl;
}

/**
 * Lưu lộ trình ra file
 */
void QuanLyXe::luuLoTrinh(const string& filename) {
    ofstream ofs(filename);
    if (!ofs.is_open()) {
        cout << "Khong the mo file de ghi!" << endl;
        return;
    }
    
    ofs << "=== LO TRINH CAC XE HANG ===" << endl;
    ofs << "Diem kho trung tam: " << diemKhoTrungTam << endl;
    ofs << string(60, '=') << endl;
    
    for (const auto& xe : danhSachXe) {
        ofs << "Xe " << xe.getId() << " (tu " << xe.getDiemXuatPhat() 
            << " den " << xe.getDiemDich() << "): ";
        
        if (!xe.coTuyenDuong()) {
            ofs << "Khong co tuyen duong!" << endl;
            continue;
        }
        
        const auto& duongDi = xe.getDuongDi();
        for (size_t i = 0; i < duongDi.size(); i++) {
            ofs << duongDi[i];
            if (i < duongDi.size() - 1) ofs << " -> ";
        }
        ofs << endl;
    }
    
    ofs.close();
    cout << "Da luu lo trinh vao file: " << filename << endl;
}