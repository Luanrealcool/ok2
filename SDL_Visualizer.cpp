#include "SDL_Visualizer.h"
#include "Utils.h"
#include <iostream>
#include <cmath>
#include <sstream>
#include <set>

using namespace std;

/**
 * Constructor
 */
SDL_Visualizer::SDL_Visualizer(int width, int height)
    : window(nullptr), renderer(nullptr), screenWidth(width),
      screenHeight(height), running(false), luotHienTai(0), tienTrinhLuot(0.0f) {
}

/**
 * Destructor
 */
SDL_Visualizer::~SDL_Visualizer() {
    cleanup();
}

/**
 * Khởi tạo SDL
 */
bool SDL_Visualizer::init() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << "SDL init failed: " << SDL_GetError() << endl;
        return false;
    }

    window = SDL_CreateWindow(
        "He Thong Quan Ly Kho & Xe Hang - Visualization",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screenWidth,
        screenHeight,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        cout << "Window creation failed: " << SDL_GetError() << endl;
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        cout << "Renderer creation failed: " << SDL_GetError() << endl;
        return false;
    }

    running = true;
    return true;
}

/**
 * Dọn dẹp SDL
 */
void SDL_Visualizer::cleanup() {
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    SDL_Quit();
}

/**
 * Tính toán vị trí các đỉnh trên màn hình (layout dạng lưới)
 */
void SDL_Visualizer::tinhViTriDinh(const DoThi& doThi) {
    viTriDinh.clear();

    int margin = 100;
    int usableWidth = screenWidth - 2 * margin;
    int usableHeight = screenHeight - 2 * margin - 100; // Để chỗ cho info panel

    // Layout 15 đỉnh (A-O) thành lưới 5x3
    vector<string> danhSach = doThi.getDanhSachDinh();

    int cols = 5;
    int rows = 3;
    int spacingX = usableWidth / (cols - 1);
    int spacingY = usableHeight / (rows - 1);

    for (int i = 0; i < 15; i++) {
        int row = i / cols;
        int col = i % cols;
        int x = margin + col * spacingX;
        int y = margin + row * spacingY;
        viTriDinh[danhSach[i]] = make_pair(x, y);
    }

    // END ở giữa phía dưới
    viTriDinh["END"] = make_pair(screenWidth / 2, screenHeight - 150);
}

/**
 * Vẽ đỉnh
 */
void SDL_Visualizer::veDinh(string ten, int x, int y, bool laDiemGhe, bool laEND) {
    // Chọn màu
    SDL_Color mau = mauDinh;
    if (laEND) {
        mau = mauDiemEND;
    } else if (laDiemGhe) {
        mau = mauDiemGhe;
    }

    // Vẽ hình tròn (dùng các điểm)
    int radius = laEND ? 30 : 25;
    SDL_SetRenderDrawColor(renderer, mau.r, mau.g, mau.b, mau.a);

    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w;
            int dy = radius - h;
            if ((dx*dx + dy*dy) <= (radius * radius)) {
                SDL_RenderDrawPoint(renderer, x + dx, y + dy);
            }
        }
    }

    // Vẽ viền
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < 360; i++) {
        float angle = i * M_PI / 180.0f;
        int px = x + radius * cos(angle);
        int py = y + radius * sin(angle);
        SDL_RenderDrawPoint(renderer, px, py);
    }

    // Vẽ text tên đỉnh
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    int textWidth = ten.length() * 7;
    Utils::drawText(renderer, ten, x - textWidth/2, y - 3, 1);
}

/**
 * Vẽ cạnh
 */
void SDL_Visualizer::veCanh(int x1, int y1, int x2, int y2, int trongSo) {
    // Vẽ đường thẳng
    SDL_SetRenderDrawColor(renderer, mauCanh.r, mauCanh.g, mauCanh.b, mauCanh.a);
    SDL_RenderDrawLine(renderer, x1, y1, x2, y2);

    // Vẽ trọng số ở giữa cạnh
    int midX = (x1 + x2) / 2;
    int midY = (y1 + y2) / 2;

    // Vẽ background cho số
    SDL_Rect bg = {midX - 15, midY - 10, 30, 20};
    SDL_SetRenderDrawColor(renderer, 255, 255, 200, 255);
    SDL_RenderFillRect(renderer, &bg);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &bg);

    // Vẽ text trọng số
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    string trongSoStr = Utils::toString(trongSo);
    int textWidth = trongSoStr.length() * 7;
    Utils::drawText(renderer, trongSoStr, midX - textWidth/2, midY - 3, 1);
}

/**
 * Vẽ toàn bộ đồ thị
 */
void SDL_Visualizer::veDoThi(const DoThi& doThi, const vector<XeGiaoHang>& danhSachXe) {
    // Tìm các điểm ghé của tất cả xe
    set<string> diemGhe;
    for (const auto& xe : danhSachXe) {
        for (const auto& diem : xe.getDiemGhe()) {
            diemGhe.insert(diem);
        }
    }

    // Vẽ tất cả các cạnh
    for (int i = 0; i < doThi.getSoDinh(); i++) {
        for (int j = i + 1; j < doThi.getSoDinh(); j++) {
            int trongSo = doThi.getTrongSo(i, j);
            if (trongSo > 0) {
                string dinh1 = doThi.getTenDinh(i);
                string dinh2 = doThi.getTenDinh(j);

                if (viTriDinh.find(dinh1) != viTriDinh.end() &&
                    viTriDinh.find(dinh2) != viTriDinh.end()) {
                    auto [x1, y1] = viTriDinh[dinh1];
                    auto [x2, y2] = viTriDinh[dinh2];
                    veCanh(x1, y1, x2, y2, trongSo);
                }
            }
        }
    }

    // Vẽ tất cả các đỉnh
    for (const auto& [ten, pos] : viTriDinh) {
        auto [x, y] = pos;
        bool laDiemGhe = diemGhe.find(ten) != diemGhe.end();
        bool laEND = (ten == "END");
        veDinh(ten, x, y, laDiemGhe, laEND);
    }
}

/**
 * Vẽ xe
 */
void SDL_Visualizer::veXe(int x, int y, const int* mauSac, int id) {
    // Vẽ hình chữ nhật đại diện cho xe
    int size = 15;
    SDL_Rect rect = {x - size/2, y - size/2, size, size};

    SDL_SetRenderDrawColor(renderer, mauSac[0], mauSac[1], mauSac[2], 255);
    SDL_RenderFillRect(renderer, &rect);

    // Viền đen
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &rect);
}

/**
 * Vẽ xe đang di chuyển với animation
 */
void SDL_Visualizer::veXeDiChuyen(const XeGiaoHang& xe, const DoThi& doThi, float tienTrinh) {
    string diemHienTai = xe.getDiemHienTai();
    string diemTiepTheo = xe.getDiemTiepTheo();

    if (diemHienTai.empty() || diemTiepTheo.empty()) {
        // Xe đã hoàn thành hoặc chưa có lộ trình
        if (!diemHienTai.empty() && viTriDinh.find(diemHienTai) != viTriDinh.end()) {
            auto [x, y] = viTriDinh[diemHienTai];
            veXe(x, y, xe.getMauSac(), xe.getId());
        }
        return;
    }

    if (viTriDinh.find(diemHienTai) == viTriDinh.end() ||
        viTriDinh.find(diemTiepTheo) == viTriDinh.end()) {
        return;
    }

    auto [x1, y1] = viTriDinh[diemHienTai];
    auto [x2, y2] = viTriDinh[diemTiepTheo];

    // Interpolation tuyến tính
    int x = x1 + (x2 - x1) * tienTrinh;
    int y = y1 + (y2 - y1) * tienTrinh;

    veXe(x, y, xe.getMauSac(), xe.getId());
}

/**
 * Vẽ thông tin panel
 */
void SDL_Visualizer::veThongTin(int luot, const vector<XeGiaoHang>& danhSachXe) {
    // Background panel
    SDL_Rect panel = {10, screenHeight - 90, screenWidth - 20, 80};
    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 200);
    SDL_RenderFillRect(renderer, &panel);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &panel);

    // Vẽ thông tin lượt
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    string luotText = "LUOT " + Utils::toString(luot);
    Utils::drawText(renderer, luotText, 20, screenHeight - 80, 2);

    // Đếm số xe đang hoạt động
    int xeDangChay = 0;
    int xeHoanThanh = 0;
    for (const auto& xe : danhSachXe) {
        if (xe.daHoanThanh()) {
            xeHoanThanh++;
        } else {
            xeDangChay++;
        }
    }

    string statusText = "HOAT DONG " + Utils::toString(xeDangChay) +
                       " - HOAN THANH " + Utils::toString(xeHoanThanh);
    Utils::drawText(renderer, statusText, 20, screenHeight - 55, 1);

    // Vẽ các xe đang hoạt động
    int y = screenHeight - 35;
    int x = 20;

    for (const auto& xe : danhSachXe) {
        if (xe.daHoanThanh()) continue;

        // Vẽ ô màu đại diện xe
        SDL_Rect xeRect = {x, y, 20, 20};
        const int* mau = xe.getMauSac();
        SDL_SetRenderDrawColor(renderer, mau[0], mau[1], mau[2], 255);
        SDL_RenderFillRect(renderer, &xeRect);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &xeRect);

        // Vẽ ID xe
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        string idText = Utils::toString(xe.getId());
        Utils::drawText(renderer, idText, x + 25, y + 6, 1);

        x += 60;
        if (x > screenWidth - 100) {
            x = 20;
            y += 30;
        }
    }
}

/**
 * Chạy mô phỏng
 */
void SDL_Visualizer::chayMoPhong(DoThi& doThi, vector<XeGiaoHang>& danhSachXe) {
    tinhViTriDinh(doThi);

    // Reset vị trí xe
    for (auto& xe : danhSachXe) {
        xe.setViTriHienTai(0);
    }

    // Tìm số lượt tối đa
    int maxLuot = 0;
    for (const auto& xe : danhSachXe) {
        maxLuot = max(maxLuot, (int)xe.getLoTrinh().size() - 1);
    }

    luotHienTai = 0;
    tienTrinhLuot = 0.0f;
    running = true;

    cout << "\n=== BAT DAU MO PHONG ===" << endl;
    cout << "Nhan ESC de thoat, SPACE de tam dung" << endl;

    bool paused = false;

    while (running && luotHienTai < maxLuot) {
        xuLySuKien();

        // Xử lý phím
        const Uint8* keyState = SDL_GetKeyboardState(NULL);
        if (keyState[SDL_SCANCODE_ESCAPE]) {
            running = false;
            break;
        }
        if (keyState[SDL_SCANCODE_SPACE]) {
            paused = !paused;
            SDL_Delay(200); // Debounce
        }

        if (!paused) {
            // Cập nhật tiến trình animation
            tienTrinhLuot += ANIMATION_SPEED;

            if (tienTrinhLuot >= 1.0f) {
                // Hoàn thành lượt này, chuyển sang lượt tiếp theo
                tienTrinhLuot = 0.0f;
                luotHienTai++;

                // Di chuyển tất cả xe
                for (auto& xe : danhSachXe) {
                    if (!xe.daHoanThanh()) {
                        xe.diChuyenTiep();
                    }
                }

                cout << "Luot " << luotHienTai << "/" << maxLuot << " hoan thanh" << endl;
            }
        }

        // Vẽ frame
        veFrame(doThi, danhSachXe);

        SDL_Delay(16); // ~60 FPS
    }

    cout << "\n=== KET THUC MO PHONG ===" << endl;
    cout << "Nhan phim bat ky de tiep tuc..." << endl;

    // Giữ cửa sổ cho đến khi nhấn phím
    bool waiting = true;
    while (waiting) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT || e.type == SDL_KEYDOWN) {
                waiting = false;
            }
        }
        SDL_Delay(100);
    }
}

/**
 * Vẽ một frame
 */
void SDL_Visualizer::veFrame(const DoThi& doThi, vector<XeGiaoHang>& danhSachXe) {
    // Clear màn hình
    SDL_SetRenderDrawColor(renderer, mauNen.r, mauNen.g, mauNen.b, mauNen.a);
    SDL_RenderClear(renderer);

    // Vẽ đồ thị
    veDoThi(doThi, danhSachXe);

    // Vẽ các xe
    for (const auto& xe : danhSachXe) {
        if (!xe.daHoanThanh()) {
            veXeDiChuyen(xe, doThi, tienTrinhLuot);
        }
    }

    // Vẽ thông tin
    veThongTin(luotHienTai, danhSachXe);

    // Present
    SDL_RenderPresent(renderer);
}

/**
 * Xử lý sự kiện
 */
void SDL_Visualizer::xuLySuKien() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            running = false;
        }
    }
}