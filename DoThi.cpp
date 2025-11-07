#include "DoThi.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <algorithm> 
#include <limits>
#include <iomanip>
using namespace std;

const int INF = numeric_limits<int>::max();

// Constructor
DoThi::DoThi(string filename) : n(0), tenFile(filename) {
    docFile();
}

/**
 * Nhập đồ thị từ bàn phím
 */
void DoThi::nhapDoThi() {
    cout << "\n=== NHAP DO THI ===" << endl;
    cout << "Nhap so dinh: ";
    while (!(cin >> n) || n <= 0) {
        cout << "So dinh phai la so nguyen duong! Nhap lai: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    
    // Khởi tạo ma trận
    trongSo.assign(n, vector<int>(n, 0));
    daDung.assign(n, vector<bool>(n, false));
    
    cout << "Nhap ma tran trong so (0 = khong co duong):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << "Trong so [" << i << "][" << j << "]: ";
            while (!(cin >> trongSo[i][j]) || trongSo[i][j] < 0) {
                cout << "Trong so khong hop le! Nhap lai: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
    }
    
    cout << "Nhap do thi thanh cong!" << endl;
}

/**
 * Đọc đồ thị từ file
 * Format: Dòng đầu là số đỉnh, sau đó là ma trận trọng số
 */
void DoThi::docFile() {
    ifstream ifs(tenFile);
    if (!ifs.is_open()) {
        cout << "Chua co file do thi. Vui long nhap moi." << endl;
        return;
    }
    
    ifs >> n;
    if (n <= 0) {
        cout << "File do thi khong hop le!" << endl;
        return;
    }
    
    trongSo.assign(n, vector<int>(n));
    daDung.assign(n, vector<bool>(n, false));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ifs >> trongSo[i][j];
        }
    }
    
    ifs.close();
    cout << "Da doc do thi co " << n << " dinh tu file." << endl;
}

/**
 * Lưu đồ thị ra file
 */
void DoThi::luuFile() {
    ofstream ofs(tenFile);
    if (!ofs.is_open()) {
        cout << "Khong the mo file de ghi!" << endl;
        return;
    }
    
    ofs << n << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ofs << trongSo[i][j] << " ";
        }
        ofs << endl;
    }
    
    ofs.close();
    cout << "Da luu do thi vao file." << endl;
}

/**
 * Thuật toán Dijkstra tìm đường đi ngắn nhất
 * Bỏ qua các cạnh đã được đánh dấu sử dụng
 */
vector<int> DoThi::dijkstra(int start, int end) {
    vector<int> dist(n, INF);           // Khoảng cách ngắn nhất
    vector<int> truoc(n, -1);           // Đỉnh trước đó trên đường đi
    vector<bool> visited(n, false);     // Đánh dấu đã thăm
    
    // Priority queue: pair<khoảng cách, đỉnh>
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    dist[start] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();
        
        if (visited[u]) continue;
        visited[u] = true;
        
        // Nếu đã đến đích
        if (u == end) break;
        
        // Duyệt các đỉnh kề
        for (int v = 0; v < n; v++) {
            // Bỏ qua nếu không có cạnh, cạnh đã dùng, hoặc đã thăm
            if (trongSo[u][v] == 0 || daDung[u][v] || visited[v]) continue;
            
            int khoangCachMoi = dist[u] + trongSo[u][v];
            if (khoangCachMoi < dist[v]) {
                dist[v] = khoangCachMoi;
                truoc[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    
    // Truy vết đường đi
    vector<int> duongDi;
    if (dist[end] == INF) {
        return duongDi; // Không có đường đi
    }
    
    int current = end;
    while (current != -1) {
        duongDi.push_back(current);
        current = truoc[current];
    }
    
    reverse(duongDi.begin(), duongDi.end());
    return duongDi;
}

/**
 * Đánh dấu các cạnh trên đường đi đã sử dụng
 */
void DoThi::danhDauCanh(const vector<int>& duongDi) {
    for (size_t i = 0; i < duongDi.size() - 1; i++) {
        int u = duongDi[i];
        int v = duongDi[i + 1];
        daDung[u][v] = true;
        // Nếu đồ thị vô hướng, đánh dấu cả chiều ngược lại
        // daDung[v][u] = true;
    }
}

/**
 * Kiểm tra cạnh đã sử dụng chưa
 */
bool DoThi::canhDaDung(int u, int v) {
    return daDung[u][v];
}

/**
 * Hiển thị ma trận trọng số của đồ thị
 */
void DoThi::hienThiDoThi() {
    if (n == 0) {
        cout << "Do thi chua duoc khoi tao!" << endl;
        return;
    }
    
    cout << "\n=== MA TRAN TRONG SO DO THI ===" << endl;
    cout << "So dinh: " << n << endl;
    cout << setw(5) << " ";
    for (int i = 0; i < n; i++) {
        cout << setw(5) << i;
    }
    cout << endl;
    
    for (int i = 0; i < n; i++) {
        cout << setw(5) << i;
        for (int j = 0; j < n; j++) {
            cout << setw(5) << trongSo[i][j];
        }
        cout << endl;
    }
}

/**
 * Reset trạng thái đồ thị (bỏ đánh dấu tất cả cạnh)
 */
void DoThi::reset() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            daDung[i][j] = false;
        }
    }
    cout << "Da reset trang thai do thi." << endl;
}