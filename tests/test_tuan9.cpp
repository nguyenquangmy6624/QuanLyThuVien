#include "cay_avl.h"
#include "cay_do_den.h"
#include "bangbam_docgia.h"
#include "phanquyen.h"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static Sach taoSach(int i) {
    string isbn = "978000000" + to_string(1000 + i);
    Sach s = {isbn, "Sach " + to_string(i), "Tac gia", "CNTT", 2025, 5, 5};
    return s;
}

static DocGia taoDocGia(int i) {
    string ma = "07900000" + to_string(1000 + i);
    DocGia d = {ma, "Doc gia " + to_string(i), "test@example.com", "0900000000", "Thuong"};
    return d;
}

int main() {
    // So sanh tinh dung: AVL va Red-Black phai tra ve cung tap ISBN.
    CayAVL avl;
    CayDoDen doDen;
    for (int i = 1; i <= 200; ++i) {
        Sach s = taoSach(i);
        assert(avl.them(s));
        assert(doDen.them(s));
    }
    assert(avl.kichThuoc() == 200);
    assert(doDen.kichThuoc() == 200);
    assert(avl.cayCanBang());
    assert(doDen.kiemTraCay());

    vector<Sach> dsAVL, dsDoDen;
    avl.duyetTangDan(dsAVL);
    doDen.duyetTangDan(dsDoDen);
    assert(dsAVL.size() == dsDoDen.size());
    for (size_t i = 0; i < dsAVL.size(); ++i) {
        assert(dsAVL[i].isbn == dsDoDen[i].isbn);
        assert(avl.timKiem(dsAVL[i].isbn) != NULL);
        assert(doDen.timKiem(dsDoDen[i].isbn) != NULL);
    }

    // Xoa mot phan tu va kiem tra lai hai cay.
    for (int i = 1; i <= 200; i += 2) {
        string isbn = taoSach(i).isbn;
        assert(avl.xoa(isbn));
        assert(doDen.xoa(isbn));
    }
    assert(avl.kichThuoc() == 100);
    assert(doDen.kichThuoc() == 100);
    assert(avl.cayCanBang());
    assert(doDen.kiemTraCay());

    // Kiem tra Hash Table khi co nhieu du lieu va mo rong.
    BangBamDocGia bang(3);
    for (int i = 1; i <= 150; ++i) assert(bang.them(taoDocGia(i)));
    assert(bang.kichThuoc() == 150);
    assert(bang.sucChua() > 3);
    for (int i = 1; i <= 150; ++i) assert(bang.timKiem(taoDocGia(i).cmndCccd) != NULL);

    // Kiem tra phan quyen cac vai tro.
    assert(coQuyen(VaiTro::Admin, ChucNang::XuatCSV));
    assert(coQuyen(VaiTro::ThuThu, ChucNang::ThongKe));
    assert(!coQuyen(VaiTro::DocGia, ChucNang::QuanLyDocGia));
    assert(coQuyen(VaiTro::DocGia, ChucNang::TimKiem));

    cout << "[PASS] Tuan 9: kiem thu mo rong, doi chieu AVL/Red-Black, Hash Table va phan quyen.\n";
    return 0;
}
