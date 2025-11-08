#include "HangHoa.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
using namespace std;

// Constructor mặc định
HangHoa::HangHoa() : maHang(""), tenHang(""), trongLuong(0), soLuong(0), khuLuuTru("A"), ke(1) {}

// Constructor có tham số
HangHoa::HangHoa(string ma, string ten, double tl, int sl, string khu, int k)
    : maHang(ma), tenHang(ten), trongLuong(tl), soLuong(sl), khuLuuTru(khu), ke(k) {}

/**
 * Nhập thông tin hàng hóa từ người dùng
 */
void HangHoa::nhap() {
    cout << "Nhap ma hang: ";
    cin >> maHang;
    cin.ignore();

    cout << "Nhap ten hang: ";
    getline(cin, tenHang);

    cout << "Nhap trong luong (kg): ";
    while (!(cin >> trongLuong) || trongLuong < 0) {
        cout << "Trong luong khong hop le! Nhap lai: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "Nhap so luong: ";
    while (!(cin >> soLuong) || soLuong < 0) {
        cout << "So luong khong hop le! Nhap lai: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    // Tự động phân khu dựa trên trọng lượng và số lượng
    tinhPhanKhu();
}

/**
 * Hiển thị thông tin hàng hóa
 */
void HangHoa::xuat() const {
    cout << left << setw(10) << maHang
         << setw(20) << tenHang
         << setw(12) << fixed << setprecision(2) << trongLuong
         << setw(10) << soLuong
         << setw(8) << khuLuuTru
         << setw(5) << ke << endl;
}

/**
 * Tự động phân khu lưu trữ dựa trên trọng lượng và số lượng
 * Logic phân khu:
 * - Khu D: Hàng nặng (>30kg) và nhiều (>50 đơn vị)
 * - Khu C: Hàng nặng hoặc hàng nhiều
 * - Khu B: Hàng trung bình
 * - Khu A: Hàng nhẹ và ít
 */
void HangHoa::tinhPhanKhu() {
    double tongTrongLuong = trongLuong * soLuong;

    if (trongLuong > 30 && soLuong > 50) {
        khuLuuTru = "D";
        ke = 1; // Kệ thấp cho hàng nặng
    } else if (trongLuong > 30 || soLuong > 50) {
        khuLuuTru = "C";
        ke = (soLuong > 100) ? 1 : 2;
    } else if (trongLuong > 10 || soLuong > 20) {
        khuLuuTru = "B";
        ke = (tongTrongLuong > 300) ? 1 : 2;
    } else {
        khuLuuTru = "A";
        ke = (trongLuong < 5) ? 3 : 2; // Hàng nhẹ để kệ cao
    }
}

/**
 * Lưu thông tin vào file
 * Format: maHang,tenHang,trongLuong,soLuong,khuLuuTru,ke
 */
void HangHoa::luuFile(ofstream& ofs) {
    ofs << maHang << "," << tenHang << "," << trongLuong << ","
        << soLuong << "," << khuLuuTru << "," << ke << endl;
}

/**
 * Đọc thông tin từ file - FIXED VERSION
 */
void HangHoa::docFile(ifstream& ifs) {
    string line;
    if (!getline(ifs, line) || line.empty()) {
        maHang = "";
        return;
    }

    // Loại bỏ ký tự đặc biệt
    line.erase(remove(line.begin(), line.end(), '\r'), line.end());
    line.erase(remove(line.begin(), line.end(), '\n'), line.end());

    stringstream ss(line);
    string token;

    try {
        // Đọc mã hàng
        if (!getline(ss, maHang, ',')) {
            maHang = "";
            return;
        }

        // Đọc tên hàng
        if (!getline(ss, tenHang, ',')) {
            maHang = "";
            return;
        }

        // Đọc trọng lượng
        if (!getline(ss, token, ',')) {
            maHang = "";
            return;
        }
        trongLuong = stod(token);

        // Đọc số lượng
        if (!getline(ss, token, ',')) {
            maHang = "";
            return;
        }
        soLuong = stoi(token);

        // Đọc khu lưu trữ
        if (!getline(ss, khuLuuTru, ',')) {
            maHang = "";
            return;
        }

        // Đọc số kệ
        if (!getline(ss, token)) {
            maHang = "";
            return;
        }
        ke = stoi(token);

    } catch (const exception& e) {
        maHang = ""; // Đánh dấu không hợp lệ
    }
}

/**
 * Sửa thông tin hàng hóa
 */
void HangHoa::suaThongTin() {
    int luaChon;
    cout << "\n=== SUA THONG TIN HANG HOA ===" << endl;
    cout << "1. Sua ten hang" << endl;
    cout << "2. Sua trong luong" << endl;
    cout << "3. Sua so luong" << endl;
    cout << "4. Tu dong phan khu lai" << endl;
    cout << "Chon: ";
    cin >> luaChon;
    cin.ignore();

    switch (luaChon) {
        case 1:
            cout << "Nhap ten moi: ";
            getline(cin, tenHang);
            break;
        case 2:
            cout << "Nhap trong luong moi (kg): ";
            while (!(cin >> trongLuong) || trongLuong < 0) {
                cout << "Trong luong khong hop le! Nhap lai: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            tinhPhanKhu();
            break;
        case 3:
            cout << "Nhap so luong moi: ";
            while (!(cin >> soLuong) || soLuong < 0) {
                cout << "So luong khong hop le! Nhap lai: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            tinhPhanKhu();
            break;
        case 4:
            tinhPhanKhu();
            cout << "Da phan khu lai thanh cong!" << endl;
            break;
        default:
            cout << "Lua chon khong hop le!" << endl;
    }
}