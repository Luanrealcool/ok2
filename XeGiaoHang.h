#ifndef XEGIAOHANG_H
#define XEGIAOHANG_H

#include <vector>
#include <string>
using namespace std;

/**
 * Class XeGiaoHang: Đại diện cho một xe giao hàng
 * - ID xe
 * - Các điểm cần ghé (B, C, D, E...)
 * - Lộ trình đầy đủ (A -> B -> C -> ... -> END)
 * - Vị trí hiện tại trong lộ trình
 */
class XeGiaoHang {
private:
    int id;
    vector<string> diemGhe;      // Các điểm cần ghé: ["B", "D", "F"]
    vector<string> loTrinh;      // Lộ trình đầy đủ: ["A", "B", "C", "D", "E", "END"]
    int viTriHienTai;            // Đang ở index nào trong loTrinh
    int mauSac[3];               // RGB color cho visualization

public:
    // Constructor
    XeGiaoHang(int id = 0);

    // Nhập điểm ghé từ người dùng
    void nhapDiemGhe();

    // Getter
    int getId() const { return id; }
    vector<string> getDiemGhe() const { return diemGhe; }
    vector<string> getLoTrinh() const { return loTrinh; }
    int getViTriHienTai() const { return viTriHienTai; }
    string getDiemHienTai() const;
    string getDiemTiepTheo() const;
    const int* getMauSac() const { return mauSac; }

    // Setter
    void setLoTrinh(const vector<string>& lt) { loTrinh = lt; }
    void setViTriHienTai(int vt) { viTriHienTai = vt; }

    // Di chuyển
    bool diChuyenTiep(); // Di chuyển đến điểm tiếp theo
    bool daHoanThanh() const; // Đã đến END chưa

    // Hiển thị thông tin
    void hienThiThongTin() const;

    // Tạo màu ngẫu nhiên cho xe
    void taoMauNgauNhien();
};

#endif