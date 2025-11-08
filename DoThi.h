#ifndef DOTHI_H
#define DOTHI_H

#include <vector>
#include <string>
#include <map>
#include <set>
#include "XeGiaoHang.h"

using namespace std;

// Forward declaration
class XeGiaoHang;

/**
 * Class DoThi: Quản lý đồ thị kho hàng
 * - 15 khu từ A-O + điểm END
 * - Ma trận kề lưu trọng số giữa các khu
 * - Tính toán đường đi ngắn nhất (Dijkstra)
 * - Tối ưu hóa tránh trùng tuyến
 */
class DoThi {
private:
    static const int SO_DINH = 16; // A-O (15) + END (1)
    int maTran[SO_DINH][SO_DINH];
    vector<string> tenDinh; // "A", "B", ..., "O", "END"
    map<string, int> chiSoDinh; // "A" -> 0, "B" -> 1, ...

    // Thống kê sử dụng cạnh trong mỗi lượt
    map<pair<int, int>, int> demSuDungCanh; // (from, to) -> count

public:
    // Constructor
    DoThi(string filename = "data/duongdi.txt");

    // Đọc/Ghi file
    void docFile(string filename);
    void luuFile(string filename);

    // Hiển thị
    void hienThiMaTran();

    // Cập nhật
    void capNhatTrongSo();

    // Thuật toán Dijkstra tìm đường ngắn nhất
    vector<int> dijkstra(int start, int end);

    // Tính lộ trình cho xe
    void tinhLoTrinh(XeGiaoHang& xe);

    // Tối ưu hóa lộ trình tránh trùng tuyến
    void toiUuLoTrinh(vector<XeGiaoHang>& danhSachXe);

    // Getter
    int getTrongSo(int from, int to) const;
    int getTrongSo(string from, string to) const;
    string getTenDinh(int index) const;
    int getChiSo(string ten) const;
    int getSoDinh() const { return SO_DINH; }
    vector<string> getDanhSachDinh() const { return tenDinh; }

    // Kiểm tra cạnh có khả dụng không (max 2 xe)
    bool kiemTraCanhKhaDung(int from, int to);
    void dangKySuDungCanh(int from, int to);
    void resetDemSuDung();

    // Tìm đường thay thế tránh cạnh bị tắc
    vector<int> timDuongThayThe(int start, int end, set<pair<int, int>>& canhCam);
};

#endif