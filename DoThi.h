#ifndef DOTHI_H
#define DOTHI_H

#include <vector>
#include <string>
using namespace std;

/**
 * Class DoThi: Biểu diễn đồ thị giao thông
 * Sử dụng ma trận kề để lưu trọng số
 * Hỗ trợ đánh dấu cạnh đã sử dụng để tìm đường không trùng
 */
class DoThi {
private:
    int n;                              // Số đỉnh
    vector<vector<int>> trongSo;        // Ma trận trọng số (0 = không có đường)
    vector<vector<bool>> daDung;        // Ma trận đánh dấu cạnh đã dùng
    string tenFile;                      // Tên file lưu dữ liệu đồ thị

public:
    // Constructor
    DoThi(string filename = "data/duongdi.txt");
    
    // Nhập đồ thị từ bàn phím
    void nhapDoThi();
    
    // Đọc đồ thị từ file
    void docFile();
    
    // Lưu đồ thị ra file
    void luuFile();
    
    // Thuật toán Dijkstra tìm đường đi ngắn nhất
    // Trả về vector các đỉnh trên đường đi (rỗng nếu không có đường)
    vector<int> dijkstra(int start, int end);
    
    // Đánh dấu các cạnh trên đường đi đã được sử dụng
    void danhDauCanh(const vector<int>& duongDi);
    
    // Kiểm tra cạnh đã được sử dụng chưa
    bool canhDaDung(int u, int v);
    
    // Hiển thị đồ thị
    void hienThiDoThi();
    
    // Reset trạng thái đồ thị (bỏ đánh dấu tất cả các cạnh)
    void reset();
    
    // Lấy số đỉnh
    int getSoDinh() const { return n; }
    
    // Lưu lộ trình xe vào file
    void luuLoTrinh(const string& filename);
};

#endif