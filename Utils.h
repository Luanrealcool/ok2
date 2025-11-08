#ifndef UTILS_H
#define UTILS_H

#include <SDL.h>
#include <string>
#include <map>
using namespace std;

/**
 * Class Utils: Các hàm tiện ích
 * - Vẽ text đơn giản không cần TTF
 * - Tính toán khoảng cách
 * - Format string
 */
class Utils {
public:
    /**
     * Vẽ text đơn giản sử dụng pixel art
     * Chỉ hỗ trợ chữ in hoa và số
     */
    static void drawText(SDL_Renderer* renderer, const string& text, int x, int y, int size = 1);

    /**
     * Vẽ ký tự đơn
     */
    static void drawChar(SDL_Renderer* renderer, char c, int x, int y, int size = 1);

    /**
     * Tính khoảng cách Euclidean
     */
    static double distance(int x1, int y1, int x2, int y2);

    /**
     * Format số thành string
     */
    static string toString(int num);
    static string toString(double num, int precision = 2);

    /**
     * Kiểm tra va chạm điểm với hình chữ nhật
     */
    static bool pointInRect(int px, int py, SDL_Rect rect);

    /**
     * Interpolation tuyến tính
     */
    static double lerp(double a, double b, double t);

private:
    // Bitmap font 5x7 cho các ký tự (0-9, A-Z)
    static const int CHAR_WIDTH = 5;
    static const int CHAR_HEIGHT = 7;
    static bool getPixel(char c, int x, int y);
};

#endif