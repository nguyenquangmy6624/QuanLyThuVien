#include "cay_do_den.h"

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <ctime>
#include <string>
#include <vector>

using namespace std;

static Sach taoSach(const string& isbn) {
    Sach sach = {isbn, "Ten sach " + isbn, "Tac gia", "CNTT", 2025, 2, 2};
    return sach;
}

static string taoISBN(int so) {
    string isbn = "000000";
    if (so < 10) isbn += "000";
    else if (so < 100) isbn += "00";
    else if (so < 1000) isbn += "0";
    isbn += to_string(so);
    return isbn;
}

static void kiemThuMotThuTu(const vector<int>& thuTuThem, const vector<int>& thuTuXoa) {
    CayDoDen cay;

    for (size_t i = 0; i < thuTuThem.size(); ++i) {
        assert(cay.them(taoSach(taoISBN(thuTuThem[i]))));
        assert(cay.kiemTraCay());
    }

    assert(cay.kichThuoc() == static_cast<int>(thuTuThem.size()));
    assert(!cay.them(taoSach(taoISBN(thuTuThem[0]))));

    vector<Sach> danhSach;
    cay.duyetTangDan(danhSach);
    assert(danhSach.size() == thuTuThem.size());
    for (size_t i = 1; i < danhSach.size(); ++i) {
        assert(danhSach[i - 1].isbn < danhSach[i].isbn);
    }

    for (size_t i = 0; i < thuTuXoa.size(); ++i) {
        assert(cay.xoa(taoISBN(thuTuXoa[i])));
        assert(cay.kiemTraCay());
    }

    assert(cay.kichThuoc() == 0);
    assert(!cay.xoa(taoISBN(thuTuThem[0])));
}

int main() {
    // Thu thu tu tang dan, giam dan va thu tu tron.
    vector<int> tangDan, giamDan, tron;
    for (int i = 1; i <= 80; ++i) {
        tangDan.push_back(i);
        giamDan.push_back(81 - i);
        tron.push_back(i);
    }
    random_shuffle(tron.begin(), tron.end());

    kiemThuMotThuTu(tangDan, tangDan);
    kiemThuMotThuTu(tangDan, giamDan);
    kiemThuMotThuTu(giamDan, tangDan);
    kiemThuMotThuTu(giamDan, giamDan);
    kiemThuMotThuTu(tron, tron);

    // Thu them nhieu thu tu ngau nhien de kiem tra cac truong hop xoa.
    srand(2026);
    for (int lan = 0; lan < 10; ++lan) {
        vector<int> dsThem, dsXoa;
        for (int i = 1; i <= 80; ++i) {
            dsThem.push_back(i);
            dsXoa.push_back(i);
        }
        random_shuffle(dsThem.begin(), dsThem.end());
        random_shuffle(dsXoa.begin(), dsXoa.end());
        kiemThuMotThuTu(dsThem, dsXoa);
    }

    // Kiem tra tim kiem va noi dung sach.
    CayDoDen cay;
    assert(cay.them(taoSach("9786041234567")));
    assert(cay.timKiem("9786041234567") != NULL);
    assert(cay.timKiem("9786000000000") == NULL);
    assert(cay.timKiem("9786041234567")->tenSach == "Ten sach 9786041234567");
    assert(cay.kiemTraCay());

    cay.xoaTatCa();
    assert(cay.kichThuoc() == 0);
    assert(cay.kiemTraCay());

    cout << "[PASS] Tuan 8: Red-Black Tree them, tim, xoa, in-order va kiem tra tinh chat mau.\n";
    return 0;
}
