#include <iostream>
#include <limits>
#include "KhoHang.h"
#include "DoThi.h"
#include "XeHang.h"
#include "HangHoa.h"

using namespace std;

/**
 * Hiển thị menu chính
 */
void hienThiMenu() {
    cout << "\n";
    cout << "========= QUAN LY KHO & XE HANG =========" << endl;
    cout << "1. Quan ly hang hoa" << endl;
    cout << "2. Tim duong xe hang" << endl;
    cout << "3. Hien thi danh sach hang hoa" << endl;
    cout << "4. Tim kiem / Sua hang hoa" << endl;
    cout << "5. Quan ly do thi" << endl;
    cout << "6. Luu va Thoat" << endl;
    cout << "==========================================" << endl;
    cout << "Chon chuc nang: ";
}

/**
 * Menu quản lý hàng hóa
 */
void menuQuanLyHangHoa(KhoHang& kho) {
    int luaChon;
    do {
        cout << "\n=== QUAN LY HANG HOA ===" << endl;
        cout << "1. Nhap hang moi" << endl;
        cout << "2. Xuat hang" << endl;
        cout << "3. Hien thi danh sach" << endl;
        cout << "4. Tim kiem hang hoa" << endl;
        cout << "5. Sua thong tin hang hoa" << endl;
        cout << "0. Quay lai" << endl;
        cout << "Chon: ";
        
        while (!(cin >> luaChon)) {
            cout << "Lua chon khong hop le! Nhap lai: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        switch (luaChon) {
            case 1:
                kho.nhapHang();
                break;
            case 2:
                kho.xuatHang();
                break;
            case 3:
                kho.hienThiDanhSach();
                break;
            case 4:
                kho.timKiem();
                break;
            case 5:
                kho.suaThongTin();
                break;
            case 0:
                cout << "Quay lai menu chinh..." << endl;
                break;
            default:
                cout << "Lua chon khong hop le!" << endl;
        }
    } while (luaChon != 0);
}

/**
 * Menu tìm đường xe hàng
 */
void menuTimDuongXe(DoThi& dt) {
    if (dt.getSoDinh() == 0) {
        cout << "Do thi chua duoc khoi tao! Vui long nhap do thi truoc." << endl;
        return;
    }
    
    cout << "\n=== TIM DUONG XE HANG ===" << endl;
    
    int soXe;
    cout << "Nhap so luong xe: ";
    while (!(cin >> soXe) || soXe <= 0) {
        cout << "So luong xe phai la so nguyen duong! Nhap lai: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    int khoTrungTam;
    cout << "Nhap diem kho trung tam (diem ve cuoi): ";
    while (!(cin >> khoTrungTam) || khoTrungTam < 0 || khoTrungTam >= dt.getSoDinh()) {
        cout << "Diem khong hop le! Nhap lai (0-" << dt.getSoDinh() - 1 << "): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    QuanLyXe qlx(khoTrungTam);
    
    // Nhập thông tin các xe
    for (int i = 1; i <= soXe; i++) {
        int xuatPhat, dich;
        cout << "\n--- Xe " << i << " ---" << endl;
        
        cout << "Diem xuat phat (lay hang): ";
        while (!(cin >> xuatPhat) || xuatPhat < 0 || xuatPhat >= dt.getSoDinh()) {
            cout << "Diem khong hop le! Nhap lai (0-" << dt.getSoDinh() - 1 << "): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        cout << "Diem dich (giao hang): ";
        while (!(cin >> dich) || dich < 0 || dich >= dt.getSoDinh()) {
            cout << "Diem khong hop le! Nhap lai (0-" << dt.getSoDinh() - 1 << "): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        qlx.themXe(i, xuatPhat, dich);
    }
    
    // Tìm đường cho tất cả xe
    qlx.timDuongChoTatCaXe(dt);
    
    // Hiển thị kết quả
    qlx.hienThiTatCaLoTrinh();
    
    // Lưu lộ trình
    cout << "\nBan co muon luu lo trinh vao file? (y/n): ";
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        qlx.luuLoTrinh("data/lotrinh.txt");
    }
}

/**
 * Menu quản lý đồ thị
 */
void menuQuanLyDoThi(DoThi& dt) {
    int luaChon;
    do {
        cout << "\n=== QUAN LY DO THI ===" << endl;
        cout << "1. Nhap do thi moi" << endl;
        cout << "2. Hien thi do thi" << endl;
        cout << "3. Luu do thi vao file" << endl;
        cout << "4. Doc do thi tu file" << endl;
        cout << "5. Reset trang thai (bo danh dau canh)" << endl;
        cout << "0. Quay lai" << endl;
        cout << "Chon: ";
        
        while (!(cin >> luaChon)) {
            cout << "Lua chon khong hop le! Nhap lai: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        switch (luaChon) {
            case 1:
                dt.nhapDoThi();
                break;
            case 2:
                dt.hienThiDoThi();
                break;
            case 3:
                dt.luuFile();
                break;
            case 4:
                dt.docFile();
                break;
            case 5:
                dt.reset();
                break;
            case 0:
                cout << "Quay lai menu chinh..." << endl;
                break;
            default:
                cout << "Lua chon khong hop le!" << endl;
        }
    } while (luaChon != 0);
}

/**
 * Hàm main - Điểm vào chương trình
 */
int main() {
    cout << "=========================================" << endl;
    cout << "  HE THONG QUAN LY KHO & XE HANG" << endl;
    cout << "=========================================" << endl;
    
    // Khởi tạo các đối tượng
    KhoHang kho("data/hanghoa.txt");
    DoThi doThi("data/duongdi.txt");
    
    int luaChon;
    do {
        hienThiMenu();
        
        while (!(cin >> luaChon)) {
            cout << "Lua chon khong hop le! Nhap lai: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        switch (luaChon) {
            case 1:
                menuQuanLyHangHoa(kho);
                break;
            case 2:
                menuTimDuongXe(doThi);
                break;
            case 3:
                kho.hienThiDanhSach();
                break;
            case 4: {
                int subChoice;
                cout << "\n1. Tim kiem" << endl;
                cout << "2. Sua thong tin" << endl;
                cout << "Chon: ";
                cin >> subChoice;
                if (subChoice == 1) {
                    kho.timKiem();
                } else if (subChoice == 2) {
                    kho.suaThongTin();
                }
                break;
            }
            case 5:
                menuQuanLyDoThi(doThi);
                break;
            case 6:
                cout << "\nDang luu du lieu..." << endl;
                kho.luuFile();
                doThi.luuFile();
                cout << "Cam on ban da su dung chuong trinh!" << endl;
                cout << "Tam biet!" << endl;
                break;
            default:
                cout << "Lua chon khong hop le! Vui long chon lai." << endl;
        }
    } while (luaChon != 6);
    
    return 0;
}