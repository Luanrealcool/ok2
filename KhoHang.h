#ifndef KHOHANG_H
#define KHOHANG_H

#include "HangHoa.h"
#include <vector>
#include <string>
using namespace std;

/**
 * Class KhoHang: Quản lý toàn bộ hàng hóa trong kho
 * Bao gồm các chức năng: nhập, xuất, tìm kiếm, sửa, lưu/đọc file
 */
class KhoHang {
private:
    vector<HangHoa> danhSach;  // Danh sách các hàng hóa
    string tenFile;             // Tên file lưu dữ liệu

public:
    // Constructor
    KhoHang(string filename = "data/hanghoa.txt");
    
    // Nhập hàng hóa mới vào kho
    void nhapHang();
    
    // Xuất hàng (giảm số lượng hoặc xóa)
    void xuatHang();
    
    // Hiển thị danh sách hàng hóa dạng bảng
    void hienThiDanhSach();
    
    // Tìm kiếm hàng hóa
    void timKiem();
    
    // Sửa thông tin hàng hóa
    void suaThongTin();
    
    // Đọc dữ liệu từ file
    void docFile();
    
    // Lưu dữ liệu ra file
    void luuFile();
    
    // Kiểm tra mã hàng có tồn tại không
    bool kiemTraMaHang(const string& ma);
    
    // Lấy số lượng hàng hóa
    int getSoLuongHang() const { return danhSach.size(); }
};

#endif