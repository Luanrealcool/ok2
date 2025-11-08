#ifndef SDL_VISUALIZER_H
#define SDL_VISUALIZER_H

#include <SDL.h>
#include <map>
#include <string>
#include <vector>
#include "DoThi.h"
#include "XeGiaoHang.h"

using namespace std;

// Forward declarations
class DoThi;
class XeGiaoHang;

/**
 * Class SDL_Visualizer: Hiển thị đồ họa SDL2
 * - Vẽ đồ thị kho hàng (15 khu + END)
 * - Vẽ các xe giao hàng di chuyển theo lượt
 * - Animation mượt mà
 * - Hiển thị thông tin real-time
 */
class SDL_Visualizer {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    int screenWidth;
    int screenHeight;
    bool running;

    // Vị trí các đỉnh trên màn hình
    map<string, pair<int, int>> viTriDinh;

    // Animation
    int luotHienTai;
    float tienTrinhLuot; // 0.0 -> 1.0
    const float ANIMATION_SPEED = 0.02f;

    // Màu sắc
    SDL_Color mauNen = {240, 240, 240, 255};
    SDL_Color mauDinh = {70, 130, 180, 255};
    SDL_Color mauCanh = {180, 180, 180, 255};
    SDL_Color mauChu = {0, 0, 0, 255};
    SDL_Color mauDiemGhe = {255, 100, 100, 255};
    SDL_Color mauDiemEND = {255, 215, 0, 255};

public:
    // Constructor & Destructor
    SDL_Visualizer(int width = 1200, int height = 800);
    ~SDL_Visualizer();

    // Khởi tạo và dọn dẹp SDL
    bool init();
    void cleanup();

    // Vẽ đồ thị
    void veDinh(string ten, int x, int y, bool laDiemGhe = false, bool laEND = false);
    void veCanh(int x1, int y1, int x2, int y2, int trongSo);
    void veDoThi(const DoThi& doThi, const vector<XeGiaoHang>& danhSachXe);

    // Vẽ xe
    void veXe(int x, int y, const int* mauSac, int id);
    void veXeDiChuyen(const XeGiaoHang& xe, const DoThi& doThi, float tienTrinh);

    // Vẽ thông tin
    void veThongTin(int luot, const vector<XeGiaoHang>& danhSachXe);
    void veText(string text, int x, int y, SDL_Color color = {0, 0, 0, 255});

    // Chạy mô phỏng
    void chayMoPhong(DoThi& doThi, vector<XeGiaoHang>& danhSachXe);

    // Xử lý sự kiện
    void xuLySuKien();

    // Tính toán vị trí đỉnh
    void tinhViTriDinh(const DoThi& doThi);

    // Vẽ một frame
    void veFrame(const DoThi& doThi, vector<XeGiaoHang>& danhSachXe);
};

#endif