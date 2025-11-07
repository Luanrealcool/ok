#ifndef XEHANG_H
#define XEHANG_H

#include "DoThi.h"
#include <vector>
using namespace std;

/**
 * Class XeHang: Đại diện cho một xe hàng
 * Mỗi xe có điểm xuất phát, điểm đích, và lộ trình đi
 */
class XeHang {
private:
    int id;                     // ID xe
    int diemXuatPhat;           // Điểm lấy hàng
    int diemDich;               // Điểm giao hàng
    vector<int> duongDi;        // Lộ trình đi
    int tongKhoangCach;         // Tổng khoảng cách

public:
    // Constructor
    XeHang(int _id, int _start, int _end);
    
    // Tìm đường đi tối ưu trên đồ thị
    void timDuong(DoThi& dt);
    
    // Hiển thị lộ trình
    void hienThiLoTrinh() const;
    
    // Tính tổng khoảng cách
    void tinhKhoangCach(DoThi& dt);
    
    // Getter
    int getId() const { return id; }
    int getDiemXuatPhat() const { return diemXuatPhat; }
    int getDiemDich() const { return diemDich; }
    vector<int> getDuongDi() const { return duongDi; }
    int getTongKhoangCach() const { return tongKhoangCach; }
    
    // Kiểm tra xe có tìm được đường không
    bool coTuyenDuong() const { return !duongDi.empty(); }
};

/**
 * Class QuanLyXe: Quản lý nhiều xe hàng
 */
class QuanLyXe {
private:
    vector<XeHang> danhSachXe;
    int diemKhoTrungTam;        // Điểm kho trung tâm (điểm về cuối)

public:
    // Constructor
    QuanLyXe(int khoTrungTam = 0);
    
    // Thêm xe vào danh sách
    void themXe(int id, int start, int end);
    
    // Tìm đường cho tất cả xe (tránh trùng cạnh)
    void timDuongChoTatCaXe(DoThi& dt);
    
    // Hiển thị tất cả lộ trình
    void hienThiTatCaLoTrinh() const;
    
    // Lưu lộ trình ra file
    void luuLoTrinh(const string& filename);
    
    // Xóa tất cả xe
    void xoaTatCa() { danhSachXe.clear(); }
};

#endif