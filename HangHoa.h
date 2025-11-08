#ifndef HANGHOA_H
#define HANGHOA_H

#include <string>
#include <fstream>
using namespace std;

/**
 * Class HangHoa: Đại diện cho một mặt hàng trong kho
 * Bao gồm thông tin: mã, tên, trọng lượng, số lượng, khu lưu trữ và số kệ
 */
class HangHoa {
protected:
    string maHang;      // Mã hàng hóa (ví dụ: HH01)
    string tenHang;     // Tên hàng hóa
    double trongLuong;  // Trọng lượng một đơn vị (kg)
    int soLuong;        // Số lượng tồn kho
    string khuLuuTru;   // Khu lưu trữ: A, B, C, D
    int ke;             // Số kệ: 1, 2, 3

public:
    // Constructor
    HangHoa();
    HangHoa(string ma, string ten, double tl, int sl, string khu, int k);
    
    // Nhập thông tin hàng hóa từ bàn phím
    void nhap();
    
    // Xuất thông tin hàng hóa ra màn hình
    void xuat() const;
    
    // Tự động tính khu lưu trữ và kệ dựa trên trọng lượng và số lượng
    void tinhPhanKhu();
    
    // Lưu thông tin vào file
    void luuFile(ofstream& ofs);
    
    // Đọc thông tin từ file
    void docFile(ifstream& ifs);
    
    // Getter methods
    string getMaHang() const { return maHang; }
    string getTenHang() const { return tenHang; }
    double getTrongLuong() const { return trongLuong; }
    int getSoLuong() const { return soLuong; }
    string getKhuLuuTru() const { return khuLuuTru; }
    int getKe() const { return ke; }
    
    // Setter methods
    void setSoLuong(int sl) { soLuong = sl; }
    
    // Sửa thông tin hàng hóa
    void suaThongTin();
};

#endif