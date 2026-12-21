#include "dothi_sach.h"

using namespace std;

// Tim vi tri cua sach trong mang danh sach sach.
size_t DoThiSach::timViTriISBN(const string& isbn) const {
    for (size_t i = 0; i < danhSachSach_.size(); i++) {
        if (danhSachSach_[i].isbn == isbn) return i;
    }
    return danhSachSach_.size();
}

// Moi sach la mot dinh. Hai sach cung the loai thi co mot canh noi voi nhau.
void DoThiSach::xayDung(const vector<Sach>& danhSachSach) {
    danhSachSach_ = danhSachSach;
    danhSachKe_.clear();
    danhSachKe_.resize(danhSachSach_.size());

    for (int i = 0; i < (int)danhSachSach_.size(); i++) {
        for (int j = i + 1; j < (int)danhSachSach_.size(); j++) {
            if (danhSachSach_[i].theLoai == danhSachSach_[j].theLoai &&
                danhSachSach_[i].theLoai != "") {
                danhSachKe_[i].push_back(j);
                danhSachKe_[j].push_back(i);
            }
        }
    }
}

// BFS: su dung vector lam hang doi. Bien dauHang cho biet vi tri can lay tiep.
bool DoThiSach::goiYBFS(const string& isbn, vector<Sach>& ketQua) const {
    ketQua.clear();
    size_t batDau = timViTriISBN(isbn);
    if (batDau == danhSachSach_.size()) return false;

    vector<int> daTham(danhSachSach_.size(), 0);
    vector<size_t> hangDoi;
    int dauHang = 0;

    hangDoi.push_back(batDau);
    daTham[batDau] = 1;

    while (dauHang < (int)hangDoi.size()) {
        size_t u = hangDoi[dauHang];
        dauHang++;

        if (u != batDau) ketQua.push_back(danhSachSach_[u]);

        for (int i = 0; i < (int)danhSachKe_[u].size(); i++) {
            size_t v = danhSachKe_[u][i];
            if (daTham[v] == 0) {
                daTham[v] = 1;
                hangDoi.push_back(v);
            }
        }
    }

    return true;
}

// DFS: su dung vector nhu mot ngan xep, lay phan tu cuoi cung ra truoc.
bool DoThiSach::goiYDFS(const string& isbn, vector<Sach>& ketQua) const {
    ketQua.clear();
    size_t batDau = timViTriISBN(isbn);
    if (batDau == danhSachSach_.size()) return false;

    vector<int> daTham(danhSachSach_.size(), 0);
    vector<size_t> nganXep;

    nganXep.push_back(batDau);
    daTham[batDau] = 1;

    while (!nganXep.empty()) {
        size_t u = nganXep.back();
        nganXep.pop_back();

        if (u != batDau) ketQua.push_back(danhSachSach_[u]);

        // Duyet nguoc danh sach ke de thu tu hien thi de theo doi hon.
        for (int i = (int)danhSachKe_[u].size() - 1; i >= 0; i--) {
            size_t v = danhSachKe_[u][i];
            if (daTham[v] == 0) {
                daTham[v] = 1;
                nganXep.push_back(v);
            }
        }
    }

    return true;
}

// Chuc nang: Tra ve so luong sach (so dinh) trong do thi.
size_t DoThiSach::soDinh() const {
    return danhSachSach_.size();
}

// Chuc nang: Dem so canh cua do thi de hien thi thong tin cau truc.
size_t DoThiSach::soCanh() const {
    size_t tong = 0;
    for (int i = 0; i < (int)danhSachKe_.size(); i++) {
        tong += danhSachKe_[i].size();
    }
    return tong / 2; // Moi canh vo huong duoc dem o ca hai dinh.
}
