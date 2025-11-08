#include "KhoHang.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sstream>
using namespace std;

// Constructor
KhoHang::KhoHang(string filename) : tenFile(filename) {
    docFile();
}

/**
 * Nhập hàng hóa mới vào kho
 */
void KhoHang::nhapHang() {
    cout << "\n=== NHAP HANG HOA MOI ===" << endl;
    HangHoa hh;
    hh.nhap();

    // Kiểm tra trùng mã hàng
    if (kiemTraMaHang(hh.getMaHang())) {
        cout << "Ma hang da ton tai! Ban co muon cap nhat so luong? (y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            for (auto& h : danhSach) {
                if (h.getMaHang() == hh.getMaHang()) {
                    h.setSoLuong(h.getSoLuong() + hh.getSoLuong());
                    cout << "Da cap nhat so luong hang hoa!" << endl;
                    return;
                }
            }
        }
        return;
    }

    danhSach.push_back(hh);
    cout << "Nhap hang thanh cong!" << endl;
    cout << "Hang duoc phan vao Khu " << hh.getKhuLuuTru() << ", Ke " << hh.getKe() << endl;
}

/**
 * Xuất hàng (giảm số lượng hoặc xóa nếu hết)
 */
void KhoHang::xuatHang() {
    cout << "\n=== XUAT HANG HOA ===" << endl;
    string maHang;
    int soLuongXuat;

    cout << "Nhap ma hang can xuat: ";
    cin >> maHang;

    auto it = find_if(danhSach.begin(), danhSach.end(),
                      [&maHang](const HangHoa& h) { return h.getMaHang() == maHang; });

    if (it == danhSach.end()) {
        cout << "Khong tim thay ma hang!" << endl;
        return;
    }

    cout << "So luong hien tai: " << it->getSoLuong() << endl;
    cout << "Nhap so luong can xuat: ";
    while (!(cin >> soLuongXuat) || soLuongXuat < 0) {
        cout << "So luong khong hop le! Nhap lai: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    if (soLuongXuat > it->getSoLuong()) {
        cout << "So luong xuat vuot qua ton kho!" << endl;
        return;
    }

    it->setSoLuong(it->getSoLuong() - soLuongXuat);

    if (it->getSoLuong() == 0) {
        danhSach.erase(it);
        cout << "Hang hoa da het, da xoa khoi kho!" << endl;
    } else {
        cout << "Xuat hang thanh cong! Con lai: " << it->getSoLuong() << endl;
    }
}

/**
 * Hiển thị danh sách hàng hóa dạng bảng
 */
void KhoHang::hienThiDanhSach() {
    if (danhSach.empty()) {
        cout << "\nKho hang trong!" << endl;
        return;
    }

    cout << "\n=== DANH SACH HANG HOA ===" << endl;
    cout << string(75, '=') << endl;
    cout << left << setw(10) << "Ma Hang"
         << setw(20) << "Ten Hang"
         << setw(12) << "Trong Luong"
         << setw(10) << "So Luong"
         << setw(8) << "Khu"
         << setw(5) << "Ke" << endl;
    cout << string(75, '=') << endl;

    for (const auto& hh : danhSach) {
        hh.xuat();
    }
    cout << string(75, '=') << endl;
    cout << "Tong so mat hang: " << danhSach.size() << endl;
}

/**
 * Tìm kiếm hàng hóa theo nhiều tiêu chí
 */
void KhoHang::timKiem() {
    cout << "\n=== TIM KIEM HANG HOA ===" << endl;
    cout << "1. Tim theo ma hang" << endl;
    cout << "2. Tim theo ten hang" << endl;
    cout << "3. Tim theo khu luu tru" << endl;
    cout << "4. Tim theo so ke" << endl;
    cout << "Chon: ";

    int luaChon;
    cin >> luaChon;
    cin.ignore();

    vector<HangHoa> ketQua;

    switch (luaChon) {
        case 1: {
            string ma;
            cout << "Nhap ma hang: ";
            cin >> ma;
            for (const auto& hh : danhSach) {
                if (hh.getMaHang() == ma) {
                    ketQua.push_back(hh);
                }
            }
            break;
        }
        case 2: {
            string ten;
            cout << "Nhap ten hang: ";
            getline(cin, ten);
            for (const auto& hh : danhSach) {
                if (hh.getTenHang().find(ten) != string::npos) {
                    ketQua.push_back(hh);
                }
            }
            break;
        }
        case 3: {
            string khu;
            cout << "Nhap khu (A/B/C/D): ";
            cin >> khu;
            for (const auto& hh : danhSach) {
                if (hh.getKhuLuuTru() == khu) {
                    ketQua.push_back(hh);
                }
            }
            break;
        }
        case 4: {
            int ke;
            cout << "Nhap so ke (1/2/3): ";
            cin >> ke;
            for (const auto& hh : danhSach) {
                if (hh.getKe() == ke) {
                    ketQua.push_back(hh);
                }
            }
            break;
        }
        default:
            cout << "Lua chon khong hop le!" << endl;
            return;
    }

    if (ketQua.empty()) {
        cout << "Khong tim thay ket qua nao!" << endl;
    } else {
        cout << "\n=== KET QUA TIM KIEM ===" << endl;
        cout << string(75, '=') << endl;
        cout << left << setw(10) << "Ma Hang"
             << setw(20) << "Ten Hang"
             << setw(12) << "Trong Luong"
             << setw(10) << "So Luong"
             << setw(8) << "Khu"
             << setw(5) << "Ke" << endl;
        cout << string(75, '=') << endl;
        for (const auto& hh : ketQua) {
            hh.xuat();
        }
        cout << "Tim thay " << ketQua.size() << " ket qua." << endl;
    }
}

/**
 * Sửa thông tin hàng hóa
 */
void KhoHang::suaThongTin() {
    cout << "\n=== SUA THONG TIN HANG HOA ===" << endl;
    string maHang;
    cout << "Nhap ma hang can sua: ";
    cin >> maHang;

    auto it = find_if(danhSach.begin(), danhSach.end(),
                      [&maHang](const HangHoa& h) { return h.getMaHang() == maHang; });

    if (it == danhSach.end()) {
        cout << "Khong tim thay ma hang!" << endl;
        return;
    }

    cout << "\nThong tin hien tai:" << endl;
    cout << string(75, '=') << endl;
    cout << left << setw(10) << "Ma Hang"
         << setw(20) << "Ten Hang"
         << setw(12) << "Trong Luong"
         << setw(10) << "So Luong"
         << setw(8) << "Khu"
         << setw(5) << "Ke" << endl;
    cout << string(75, '=') << endl;
    it->xuat();

    it->suaThongTin();
    cout << "Cap nhat thanh cong!" << endl;
}

/**
 * Đọc dữ liệu từ file - FIXED VERSION
 */
void KhoHang::docFile() {
    ifstream ifs(tenFile);
    if (!ifs.is_open()) {
        cout << "Khong the mo file: " << tenFile << endl;
        cout << "Chua co file du lieu. Se tao moi khi luu." << endl;
        return;
    }

    danhSach.clear();
    string line;
    int count = 0;

    while (getline(ifs, line)) {
        // Bỏ qua dòng trống
        if (line.empty() || line == "\r" || line == "\n") {
            continue;
        }

        // Parse dòng CSV
        stringstream ss(line);
        string maHang, tenHang, trongLuongStr, soLuongStr, khuLuuTru, keStr;

        try {
            getline(ss, maHang, ',');
            getline(ss, tenHang, ',');
            getline(ss, trongLuongStr, ',');
            getline(ss, soLuongStr, ',');
            getline(ss, khuLuuTru, ',');
            getline(ss, keStr);

            // Loại bỏ khoảng trắng
            maHang.erase(remove(maHang.begin(), maHang.end(), ' '), maHang.end());
            tenHang.erase(remove(tenHang.begin(), tenHang.end(), '\r'), tenHang.end());
            khuLuuTru.erase(remove(khuLuuTru.begin(), khuLuuTru.end(), ' '), khuLuuTru.end());
            keStr.erase(remove(keStr.begin(), keStr.end(), '\r'), keStr.end());
            keStr.erase(remove(keStr.begin(), keStr.end(), '\n'), keStr.end());

            if (maHang.empty()) continue;

            double trongLuong = stod(trongLuongStr);
            int soLuong = stoi(soLuongStr);
            int ke = stoi(keStr);

            HangHoa hh(maHang, tenHang, trongLuong, soLuong, khuLuuTru, ke);
            danhSach.push_back(hh);
            count++;

        } catch (const exception& e) {
            cout << "Loi doc dong: " << line << endl;
            cout << "Chi tiet: " << e.what() << endl;
            continue;
        }
    }

    ifs.close();
    cout << "Da doc " << count << " hang hoa tu file." << endl;
}

/**
 * Lưu dữ liệu ra file
 */
void KhoHang::luuFile() {
    ofstream ofs(tenFile);
    if (!ofs.is_open()) {
        cout << "Khong the mo file de ghi!" << endl;
        return;
    }

    for (auto& hh : danhSach) {
        hh.luuFile(ofs);
    }

    ofs.close();
    cout << "Da luu " << danhSach.size() << " hang hoa vao file." << endl;
}

/**
 * Kiểm tra mã hàng có tồn tại không
 */
bool KhoHang::kiemTraMaHang(const string& ma) {
    return any_of(danhSach.begin(), danhSach.end(),
                  [&ma](const HangHoa& h) { return h.getMaHang() == ma; });
}