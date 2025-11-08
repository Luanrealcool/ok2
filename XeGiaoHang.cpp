#include "XeGiaoHang.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

/**
 * Constructor
 */
XeGiaoHang::XeGiaoHang(int id) : id(id), viTriHienTai(0) {
    taoMauNgauNhien();
}

/**
 * Nhập các điểm cần ghé từ người dùng
 */
void XeGiaoHang::nhapDiemGhe() {
    int soDiem;
    cout << "Nhap so diem can ghe: ";
    while (!(cin >> soDiem) || soDiem < 1 || soDiem > 15) {
        cout << "So diem khong hop le (1-15)! Nhap lai: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore();

    cout << "Nhap cac diem can ghe (A-O), cach nhau boi khoang trang: " << endl;
    cout << "Vi du: B D F G" << endl;
    cout << "Nhap: ";

    diemGhe.clear();
    for (int i = 0; i < soDiem; i++) {
        string diem;
        cin >> diem;

        // Chuyển thành chữ hoa
        for (char& c : diem) {
            c = toupper(c);
        }

        // Kiểm tra hợp lệ
        if (diem.length() == 1 && diem[0] >= 'A' && diem[0] <= 'O') {
            diemGhe.push_back(diem);
        } else {
            cout << "Diem " << diem << " khong hop le! Bo qua." << endl;
            i--;
        }
    }

    cout << "Xe " << id << " can ghe " << diemGhe.size() << " diem: ";
    for (const auto& d : diemGhe) {
        cout << d << " ";
    }
    cout << endl;
}

/**
 * Lấy điểm hiện tại
 */
string XeGiaoHang::getDiemHienTai() const {
    if (viTriHienTai >= 0 && viTriHienTai < (int)loTrinh.size()) {
        return loTrinh[viTriHienTai];
    }
    return "";
}

/**
 * Lấy điểm tiếp theo
 */
string XeGiaoHang::getDiemTiepTheo() const {
    if (viTriHienTai + 1 < (int)loTrinh.size()) {
        return loTrinh[viTriHienTai + 1];
    }
    return "";
}

/**
 * Di chuyển đến điểm tiếp theo
 */
bool XeGiaoHang::diChuyenTiep() {
    if (viTriHienTai < (int)loTrinh.size() - 1) {
        viTriHienTai++;
        return true;
    }
    return false;
}

/**
 * Kiểm tra xe đã hoàn thành chưa
 */
bool XeGiaoHang::daHoanThanh() const {
    return viTriHienTai >= (int)loTrinh.size() - 1;
}

/**
 * Hiển thị thông tin xe
 */
void XeGiaoHang::hienThiThongTin() const {
    cout << "\n=== XE " << id << " ===" << endl;
    cout << "Diem can ghe: ";
    for (const auto& d : diemGhe) {
        cout << d << " ";
    }
    cout << endl;

    cout << "Lo trinh day du (" << loTrinh.size() << " diem): ";
    for (const auto& d : loTrinh) {
        cout << d << " -> ";
    }
    cout << endl;

    cout << "Vi tri hien tai: " << getDiemHienTai() << " (" << viTriHienTai << ")" << endl;
    cout << "Trang thai: ";
    if (daHoanThanh()) {
        cout << "DA HOAN THANH" << endl;
    } else {
        cout << "DANG DI CHUYEN" << endl;
    }
}

/**
 * Tạo màu ngẫu nhiên cho xe
 */
void XeGiaoHang::taoMauNgauNhien() {
    static bool seeded = false;
    if (!seeded) {
        srand(time(0));
        seeded = true;
    }

    // Tạo màu sáng để dễ nhìn
    mauSac[0] = 100 + rand() % 156; // R: 100-255
    mauSac[1] = 100 + rand() % 156; // G: 100-255
    mauSac[2] = 100 + rand() % 156; // B: 100-255

    // Đảm bảo ít nhất 1 kênh màu đủ sáng
    int maxChannel = rand() % 3;
    mauSac[maxChannel] = 200 + rand() % 56;
}