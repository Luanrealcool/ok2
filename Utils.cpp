#include "Utils.h"
#include <cmath>
#include <sstream>
#include <iomanip>

using namespace std;

/**
 * Vẽ text đơn giản
 */
void Utils::drawText(SDL_Renderer* renderer, const string& text, int x, int y, int size) {
    int offsetX = 0;
    for (char c : text) {
        drawChar(renderer, c, x + offsetX, y, size);
        offsetX += (CHAR_WIDTH + 2) * size; // Spacing between chars
    }
}

/**
 * Vẽ một ký tự bằng bitmap đơn giản
 */
void Utils::drawChar(SDL_Renderer* renderer, char c, int x, int y, int size) {
    c = toupper(c);

    for (int py = 0; py < CHAR_HEIGHT; py++) {
        for (int px = 0; px < CHAR_WIDTH; px++) {
            if (getPixel(c, px, py)) {
                SDL_Rect rect = {
                    x + px * size,
                    y + py * size,
                    size,
                    size
                };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

/**
 * Bitmap font đơn giản (5x7 pixels)
 * Chỉ hỗ trợ A-Z, 0-9 và một số ký tự đặc biệt
 */
bool Utils::getPixel(char c, int x, int y) {
    // Định nghĩa bitmap cho từng ký tự (7 dòng, mỗi dòng 5 bit)
    // 1 = vẽ, 0 = không vẽ
    static const unsigned char font[][7] = {
        // A
        {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001},
        // B
        {0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001, 0b11110},
        // C
        {0b01110, 0b10001, 0b10000, 0b10000, 0b10000, 0b10001, 0b01110},
        // D
        {0b11110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b11110},
        // E
        {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b11111},
        // F
        {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b10000},
        // G
        {0b01110, 0b10001, 0b10000, 0b10111, 0b10001, 0b10001, 0b01111},
        // H
        {0b10001, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001},
        // I
        {0b01110, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110},
        // J
        {0b00111, 0b00010, 0b00010, 0b00010, 0b00010, 0b10010, 0b01100},
        // K
        {0b10001, 0b10010, 0b10100, 0b11000, 0b10100, 0b10010, 0b10001},
        // L
        {0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b11111},
        // M
        {0b10001, 0b11011, 0b10101, 0b10101, 0b10001, 0b10001, 0b10001},
        // N
        {0b10001, 0b11001, 0b10101, 0b10101, 0b10011, 0b10001, 0b10001},
        // O
        {0b01110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110},
        // P
        {0b11110, 0b10001, 0b10001, 0b11110, 0b10000, 0b10000, 0b10000},
        // Q
        {0b01110, 0b10001, 0b10001, 0b10001, 0b10101, 0b10010, 0b01101},
        // R
        {0b11110, 0b10001, 0b10001, 0b11110, 0b10100, 0b10010, 0b10001},
        // S
        {0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001, 0b11110},
        // T
        {0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100},
        // U
        {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110},
        // V
        {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01010, 0b00100},
        // W
        {0b10001, 0b10001, 0b10001, 0b10101, 0b10101, 0b11011, 0b10001},
        // X
        {0b10001, 0b10001, 0b01010, 0b00100, 0b01010, 0b10001, 0b10001},
        // Y
        {0b10001, 0b10001, 0b01010, 0b00100, 0b00100, 0b00100, 0b00100},
        // Z
        {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b10000, 0b11111},
        // 0
        {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110},
        // 1
        {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110},
        // 2
        {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111},
        // 3
        {0b11111, 0b00010, 0b00100, 0b00010, 0b00001, 0b10001, 0b01110},
        // 4
        {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010},
        // 5
        {0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110},
        // 6
        {0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110},
        // 7
        {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000},
        // 8
        {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110},
        // 9
        {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010, 0b01100},
        // Space
        {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000},
        // -
        {0b00000, 0b00000, 0b00000, 0b11111, 0b00000, 0b00000, 0b00000},
        // >
        {0b01000, 0b00100, 0b00010, 0b00001, 0b00010, 0b00100, 0b01000},
    };

    int index = -1;
    if (c >= 'A' && c <= 'Z') {
        index = c - 'A';
    } else if (c >= '0' && c <= '9') {
        index = 26 + (c - '0');
    } else if (c == ' ') {
        index = 36;
    } else if (c == '-') {
        index = 37;
    } else if (c == '>') {
        index = 38;
    }

    if (index < 0 || index >= 39) return false;
    if (y < 0 || y >= 7) return false;
    if (x < 0 || x >= 5) return false;

    return (font[index][y] >> (4 - x)) & 1;
}

/**
 * Tính khoảng cách Euclidean
 */
double Utils::distance(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

/**
 * Convert int sang string
 */
string Utils::toString(int num) {
    return to_string(num);
}

/**
 * Convert double sang string với precision
 */
string Utils::toString(double num, int precision) {
    ostringstream oss;
    oss << fixed << setprecision(precision) << num;
    return oss.str();
}

/**
 * Kiểm tra điểm có trong rect không
 */
bool Utils::pointInRect(int px, int py, SDL_Rect rect) {
    return (px >= rect.x && px <= rect.x + rect.w &&
            py >= rect.y && py <= rect.y + rect.h);
}

/**
 * Linear interpolation
 */
double Utils::lerp(double a, double b, double t) {
    return a + (b - a) * t;
}