#include <iostream>
#include <limits>

// Định nghĩa SDL_MAIN_HANDLED để tránh SDL chiếm main
#define SDL_MAIN_HANDLED
#include <SDL.h>

#include "KhoHang.h"
#include "HangHoa.h"
#include "SDL_Visualizer.h"
#include "DoThi.h"
#include "XeGiaoHang.h"

using namespace std;

/**
 * Hiển thị menu chính
 */
void hienThiMenu() {
    cout << "\n";
    cout << "========= QUAN LY KHO & XE HANG =========" << endl;
    cout << "1. Quan ly hang hoa" << endl;
    cout << "2. Tim duong xe hang (SDL2 Visualization)" << endl;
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
 * Menu tìm đường xe hàng với SDL2
 */
void menuTimDuongXeHang(DoThi& doThi) {
    cout << "\n=== TIM DUONG XE HANG ===" << endl;

    int soXe;
    cout << "Nhap so luong xe: ";
    while (!(cin >> soXe) || soXe <= 0 || soXe > 20) {
        cout << "So xe khong hop le (1-20)! Nhap lai: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore();

    vector<XeGiaoHang> danhSachXe;

    for (int i = 0; i < soXe; i++) {
        cout << "\n--- Xe " << (i + 1) << " ---" << endl;
        XeGiaoHang xe(i + 1);
        xe.nhapDiemGhe();
        danhSachXe.push_back(xe);
    }

    // Tính toán lộ trình cho tất cả xe
    cout << "\nDang tinh toan lo trinh..." << endl;
    for (auto& xe : danhSachXe) {
        doThi.tinhLoTrinh(xe);
    }

    // Tối ưu hóa để tránh trùng tuyến
    doThi.toiUuLoTrinh(danhSachXe);

    cout << "Hoan thanh! Nhan phim bat ky de mo SDL2 visualization..." << endl;
    cin.get();

    // Khởi tạo SDL2 Visualizer
    SDL_Visualizer visualizer(1200, 800);
    if (!visualizer.init()) {
        cout << "Khong the khoi tao SDL2!" << endl;
        return;
    }

    // Chạy visualization
    visualizer.chayMoPhong(doThi, danhSachXe);

    visualizer.cleanup();
}

/**
 * Menu quản lý đồ thị
 */
void menuQuanLyDoThi(DoThi& doThi) {
    int luaChon;
    do {
        cout << "\n=== QUAN LY DO THI ===" << endl;
        cout << "1. Hien thi ma tran ke" << endl;
        cout << "2. Cap nhat trong so canh" << endl;
        cout << "3. Tai lai do thi tu file" << endl;
        cout << "4. Luu do thi ra file" << endl;
        cout << "0. Quay lai" << endl;
        cout << "Chon: ";

        while (!(cin >> luaChon)) {
            cout << "Lua chon khong hop le! Nhap lai: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (luaChon) {
            case 1:
                doThi.hienThiMaTran();
                break;
            case 2:
                doThi.capNhatTrongSo();
                break;
            case 3:
                doThi.docFile("data/duongdi.txt");
                cout << "Da tai lai do thi!" << endl;
                break;
            case 4:
                doThi.luuFile("data/duongdi.txt");
                cout << "Da luu do thi!" << endl;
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
 * Main function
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
                menuTimDuongXeHang(doThi);
                break;
            case 3:
                kho.hienThiDanhSach();
                break;
            case 4: {
                int subChoice;
                cout << "\n1. Tim kiem" << endl;
                cout << "2. Sua thong tin" << endl;
                cout << "Chon: ";
                while (!(cin >> subChoice)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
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
                doThi.luuFile("data/duongdi.txt");
                cout << "Cam on ban da su dung chuong trinh!" << endl;
                cout << "Tam biet!" << endl;
                break;
            default:
                cout << "Lua chon khong hop le! Vui long chon lai." << endl;
        }
    } while (luaChon != 6);

    return 0;
}