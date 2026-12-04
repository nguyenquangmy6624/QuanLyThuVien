#include "dothi_sach.h"

#include <queue>

std::size_t DoThiSach::timViTriISBN(const std::string& isbn) const {
    for (std::size_t i = 0; i < danhSachSach_.size(); ++i)
        if (danhSachSach_[i].isbn == isbn) return i;
    return danhSachSach_.size();
}

void DoThiSach::xayDung(const std::vector<Sach>& danhSachSach) {
    danhSachSach_ = danhSachSach;
    danhSachKe_.assign(danhSachSach_.size(), std::vector<std::size_t>());

    // Noi canh vo huong giua moi cap sach co cung the loai.
    for (std::size_t i = 0; i < danhSachSach_.size(); ++i) {
        for (std::size_t j = i + 1; j < danhSachSach_.size(); ++j) {
            if (!danhSachSach_[i].theLoai.empty() &&
                danhSachSach_[i].theLoai == danhSachSach_[j].theLoai) {
                danhSachKe_[i].push_back(j);
                danhSachKe_[j].push_back(i);
            }
        }
    }
}

bool DoThiSach::goiYBFS(const std::string& isbn, std::vector<Sach>& ketQua) const {
    ketQua.clear();
    const std::size_t batDau = timViTriISBN(isbn);
    if (batDau == danhSachSach_.size()) return false;

    std::vector<bool> daTham(danhSachSach_.size(), false);
    std::queue<std::size_t> hangDoi;
    daTham[batDau] = true;
    hangDoi.push(batDau);

    while (!hangDoi.empty()) {
        const std::size_t u = hangDoi.front();
        hangDoi.pop();
        if (u != batDau) ketQua.push_back(danhSachSach_[u]);
        for (std::size_t i = 0; i < danhSachKe_[u].size(); ++i) {
            const std::size_t v = danhSachKe_[u][i];
            if (!daTham[v]) { daTham[v] = true; hangDoi.push(v); }
        }
    }
    return true;
}

bool DoThiSach::goiYDFS(const std::string& isbn, std::vector<Sach>& ketQua) const {
    ketQua.clear();
    const std::size_t batDau = timViTriISBN(isbn);
    if (batDau == danhSachSach_.size()) return false;

    std::vector<bool> daTham(danhSachSach_.size(), false);
    std::vector<std::size_t> nganXep;
    nganXep.push_back(batDau);
    daTham[batDau] = true;

    while (!nganXep.empty()) {
        const std::size_t u = nganXep.back();
        nganXep.pop_back();
        if (u != batDau) ketQua.push_back(danhSachSach_[u]);
        // Dua theo thu tu nguoc de ket qua tuong doi on dinh voi BFS.
        for (std::size_t i = danhSachKe_[u].size(); i > 0; --i) {
            const std::size_t v = danhSachKe_[u][i - 1];
            if (!daTham[v]) { daTham[v] = true; nganXep.push_back(v); }
        }
    }
    return true;
}

std::size_t DoThiSach::soDinh() const { return danhSachSach_.size(); }

std::size_t DoThiSach::soCanh() const {
    std::size_t tongBac = 0;
    for (std::size_t i = 0; i < danhSachKe_.size(); ++i) tongBac += danhSachKe_[i].size();
    return tongBac / 2;
}
