#include "DoThi.h"
#include "XeGiaoHang.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

const int INF = 1e9;

/**
 * Constructor: Khởi tạo đồ thị và đọc file
 */
DoThi::DoThi(string filename) {
    // Khởi tạo tên đỉnh A-O + END
    for (char c = 'A'; c <= 'O'; c++) {
        tenDinh.push_back(string(1, c));
        chiSoDinh[string(1, c)] = tenDinh.size() - 1;
    }
    tenDinh.push_back("END");
    chiSoDinh["END"] = 15;

    // Khởi tạo ma trận = 0
    for (int i = 0; i < SO_DINH; i++) {
        for (int j = 0; j < SO_DINH; j++) {
            maTran[i][j] = 0;
        }
    }

    docFile(filename);
}

/**
 * Đọc ma trận kề từ file
 */
void DoThi::docFile(string filename) {
    ifstream ifs(filename);
    if (!ifs.is_open()) {
        cout << "Khong the mo file: " << filename << endl;
        cout << "Tao do thi mac dinh..." << endl;

        // Tạo đồ thị mặc định (ví dụ)
        maTran[0][1] = 10; maTran[1][0] = 10; // A-B
        maTran[0][3] = 30; maTran[3][0] = 30; // A-D
        maTran[1][2] = 50; maTran[2][1] = 50; // B-C
        maTran[2][3] = 20; maTran[3][2] = 20; // C-D
        maTran[3][4] = 60; maTran[4][3] = 60; // D-E
        maTran[14][15] = 20; maTran[15][14] = 20; // O-END
        return;
    }

    int soDinh;
    ifs >> soDinh;

    for (int i = 0; i < soDinh && i < SO_DINH; i++) {
        for (int j = 0; j < soDinh && j < SO_DINH; j++) {
            ifs >> maTran[i][j];
        }
    }

    ifs.close();
    cout << "Da doc do thi tu file: " << filename << endl;
}

/**
 * Lưu ma trận kề ra file
 */
void DoThi::luuFile(string filename) {
    ofstream ofs(filename);
    if (!ofs.is_open()) {
        cout << "Khong the ghi file: " << filename << endl;
        return;
    }

    ofs << SO_DINH << endl;
    for (int i = 0; i < SO_DINH; i++) {
        for (int j = 0; j < SO_DINH; j++) {
            ofs << maTran[i][j];
            if (j < SO_DINH - 1) ofs << " ";
        }
        ofs << endl;
    }

    ofs.close();
}

/**
 * Hiển thị ma trận kề
 */
void DoThi::hienThiMaTran() {
    cout << "\n=== MA TRAN KE DO THI KHO HANG ===" << endl;
    cout << setw(6) << " ";
    for (const auto& dinh : tenDinh) {
        cout << setw(5) << dinh;
    }
    cout << endl;

    for (int i = 0; i < SO_DINH; i++) {
        cout << setw(5) << tenDinh[i] << "|";
        for (int j = 0; j < SO_DINH; j++) {
            cout << setw(5) << maTran[i][j];
        }
        cout << endl;
    }
}

/**
 * Cập nhật trọng số cạnh
 */
void DoThi::capNhatTrongSo() {
    string from, to;
    int trongSo;

    cout << "Nhap dinh bat dau (A-O hoac END): ";
    cin >> from;
    cout << "Nhap dinh ket thuc (A-O hoac END): ";
    cin >> to;
    cout << "Nhap trong so moi: ";
    cin >> trongSo;

    if (chiSoDinh.find(from) == chiSoDinh.end() ||
        chiSoDinh.find(to) == chiSoDinh.end()) {
        cout << "Dinh khong hop le!" << endl;
        return;
    }

    int i = chiSoDinh[from];
    int j = chiSoDinh[to];

    maTran[i][j] = trongSo;
    maTran[j][i] = trongSo; // Đồ thị vô hướng

    cout << "Da cap nhat trong so " << from << "-" << to << " = " << trongSo << endl;
}

/**
 * Thuật toán Dijkstra tìm đường đi ngắn nhất
 */
vector<int> DoThi::dijkstra(int start, int end) {
    vector<int> dist(SO_DINH, INF);
    vector<int> parent(SO_DINH, -1);
    vector<bool> visited(SO_DINH, false);

    dist[start] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        if (u == end) break;

        for (int v = 0; v < SO_DINH; v++) {
            if (maTran[u][v] > 0 && !visited[v]) {
                int newDist = dist[u] + maTran[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                    pq.push({newDist, v});
                }
            }
        }
    }

    // Truy vết đường đi
    vector<int> path;
    if (dist[end] == INF) return path; // Không có đường

    int current = end;
    while (current != -1) {
        path.push_back(current);
        current = parent[current];
    }

    reverse(path.begin(), path.end());
    return path;
}

/**
 * Tính lộ trình cho xe giao hàng
 */
void DoThi::tinhLoTrinh(XeGiaoHang& xe) {
    vector<string> diemGhe = xe.getDiemGhe();
    vector<string> loTrinh;

    int currentPos = 0; // Bắt đầu từ A
    loTrinh.push_back("A");

    // Đi qua tất cả các điểm cần ghé
    for (const string& diem : diemGhe) {
        if (chiSoDinh.find(diem) == chiSoDinh.end()) continue;

        int target = chiSoDinh[diem];
        vector<int> path = dijkstra(currentPos, target);

        // Thêm các điểm trung gian (bỏ điểm đầu vì đã có)
        for (size_t i = 1; i < path.size(); i++) {
            loTrinh.push_back(tenDinh[path[i]]);
        }

        currentPos = target;
    }

    // Cuối cùng về END
    int endIndex = chiSoDinh["END"];
    vector<int> finalPath = dijkstra(currentPos, endIndex);
    for (size_t i = 1; i < finalPath.size(); i++) {
        loTrinh.push_back(tenDinh[finalPath[i]]);
    }

    xe.setLoTrinh(loTrinh);
}

/**
 * Tối ưu hóa lộ trình tránh trùng tuyến
 */
void DoThi::toiUuLoTrinh(vector<XeGiaoHang>& danhSachXe) {
    cout << "\n=== TOI UU LO TRINH ===" << endl;

    // Tính số lượt tối đa
    int maxBuoc = 0;
    for (const auto& xe : danhSachXe) {
        maxBuoc = max(maxBuoc, (int)xe.getLoTrinh().size() - 1);
    }

    // Duyệt qua từng lượt
    for (int luot = 0; luot < maxBuoc; luot++) {
        resetDemSuDung();

        // Đếm số xe sử dụng mỗi cạnh
        for (auto& xe : danhSachXe) {
            const vector<string>& loTrinh = xe.getLoTrinh();
            if (luot < (int)loTrinh.size() - 1) {
                int from = chiSoDinh[loTrinh[luot]];
                int to = chiSoDinh[loTrinh[luot + 1]];

                if (!kiemTraCanhKhaDung(from, to)) {
                    // Cạnh đã quá tải, tìm đường thay thế
                    cout << "Canh " << loTrinh[luot] << "-" << loTrinh[luot + 1]
                         << " qua tai, tim duong khac cho xe " << xe.getId() << endl;

                    // Tạm thời chưa implement đường thay thế phức tạp
                } else {
                    dangKySuDungCanh(from, to);
                }
            }
        }
    }

    cout << "Hoan thanh toi uu!" << endl;
}

/**
 * Getter trọng số
 */
int DoThi::getTrongSo(int from, int to) const {
    if (from >= 0 && from < SO_DINH && to >= 0 && to < SO_DINH) {
        return maTran[from][to];
    }
    return 0;
}

int DoThi::getTrongSo(string from, string to) const {
    if (chiSoDinh.find(from) != chiSoDinh.end() &&
        chiSoDinh.find(to) != chiSoDinh.end()) {
        return getTrongSo(chiSoDinh.at(from), chiSoDinh.at(to));
    }
    return 0;
}

string DoThi::getTenDinh(int index) const {
    if (index >= 0 && index < SO_DINH) {
        return tenDinh[index];
    }
    return "";
}

int DoThi::getChiSo(string ten) const {
    if (chiSoDinh.find(ten) != chiSoDinh.end()) {
        return chiSoDinh.at(ten);
    }
    return -1;
}

/**
 * Kiểm tra cạnh có khả dụng không
 */
bool DoThi::kiemTraCanhKhaDung(int from, int to) {
    pair<int, int> canh = {min(from, to), max(from, to)};
    return demSuDungCanh[canh] < 2; // Max 2 xe/cạnh
}

void DoThi::dangKySuDungCanh(int from, int to) {
    pair<int, int> canh = {min(from, to), max(from, to)};
    demSuDungCanh[canh]++;
}

void DoThi::resetDemSuDung() {
    demSuDungCanh.clear();
}

/**
 * Tìm đường thay thế (A* hoặc Dijkstra với cạnh cấm)
 */
vector<int> DoThi::timDuongThayThe(int start, int end, set<pair<int, int>>& canhCam) {
    vector<int> dist(SO_DINH, INF);
    vector<int> parent(SO_DINH, -1);
    vector<bool> visited(SO_DINH, false);

    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        if (u == end) break;

        for (int v = 0; v < SO_DINH; v++) {
            if (maTran[u][v] > 0 && !visited[v]) {
                // Kiểm tra cạnh có bị cấm không
                pair<int, int> canh = {min(u, v), max(u, v)};
                if (canhCam.find(canh) != canhCam.end()) continue;

                int newDist = dist[u] + maTran[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                    pq.push({newDist, v});
                }
            }
        }
    }

    vector<int> path;
    if (dist[end] == INF) return path;

    int current = end;
    while (current != -1) {
        path.push_back(current);
        current = parent[current];
    }

    reverse(path.begin(), path.end());
    return path;
}