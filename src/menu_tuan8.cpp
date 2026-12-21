#include "menu_tuan8.h"
#include "cay_do_den.h"
#include "cay_avl.h"
#include "luutru.h"

#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

namespace {
void inThongTinSach(const Sach& sach) {
    cout << "ISBN: " << sach.isbn << "\n";
    cout << "Ten sach: " << sach.tenSach << "\n";
    cout << "Tac gia: " << sach.tacGia << "\n";
    cout << "The loai: " << sach.theLoai << "\n";
    cout << "Nam xuat ban: " << sach.namXuatBan << "\n";
    cout << "So luong con: " << sach.soLuongCon << "\n";
}

// Ham phu: Hien thi cac lua chon thao tac voi cay Do-Den.
void inMenuDoDen() {
    cout << "\n========== CAY DO-DEN (TUAN 8) ==========\n";
    cout << "1. In danh sach sach theo ISBN (In-order)\n";
    cout << "2. Tim sach theo ISBN bang cay Do-Den\n";
    cout << "3. Them sach vao cay Do-Den tam thoi\n";
    cout << "4. Xoa ISBN khoi cay Do-Den tam thoi\n";
    cout << "5. So sanh cay Do-Den voi AVL\n";
    cout << "6. Kiem tra tinh chat cay Do-Den\n";
    cout << "0. Quay lai\n";
    cout << "Nhap lua chon: ";
}
}

// Chuc nang: Dieu khien cac thao tac them, tim, xoa, duyet, so sanh va kiem tra Cay Do-Den.
void menuCayDoDen() {
    vector<Sach> danhSachSach;
    string loi;

    // Nap danh sach sach that tu file .dat hien co.
    if (!docDanhSachSach(danhSachSach, loi)) {
        cout << "Khong doc duoc danh sach sach: " << loi << "\n";
        return;
    }

    // Tao hai cay tu cung mot danh sach de demo va so sanh.
    CayDoDen cayDoDen;
    CayAVL cayAVL;

    for (size_t i = 0; i < danhSachSach.size(); ++i) {
        cayDoDen.them(danhSachSach[i]);
        cayAVL.them(danhSachSach[i]);
    }

    bool tiepTuc = true;
    while (tiepTuc) {
        inMenuDoDen();
        int luaChon;
        if (!(cin >> luaChon)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (luaChon == 1) {
            vector<Sach> ketQua;
            cayDoDen.duyetTangDan(ketQua);
            cout << "\nDanh sach sach theo ISBN tang dan (Cay Do-Den):\n";
            for (size_t i = 0; i < ketQua.size(); ++i) {
                cout << i + 1 << ". " << ketQua[i].isbn << " - " << ketQua[i].tenSach << "\n";
            }
            if (ketQua.empty()) cout << "Cay hien chua co sach.\n";
        } else if (luaChon == 2) {
            string isbn;
            cout << "Nhap ISBN can tim: ";
            getline(cin, isbn);
            const Sach* sach = cayDoDen.timKiem(isbn);
            if (sach == NULL) {
                cout << "Khong tim thay sach trong cay Do-Den.\n";
            } else {
                cout << "Tim thay sach:\n";
                inThongTinSach(*sach);
            }
        } else if (luaChon == 3) {
            Sach sachMoi;
            cout << "Nhap ISBN sach can them: ";
            getline(cin, sachMoi.isbn);
            cout << "Nhap ten sach: ";
            getline(cin, sachMoi.tenSach);
            cout << "Nhap tac gia: ";
            getline(cin, sachMoi.tacGia);
            cout << "Nhap the loai: ";
            getline(cin, sachMoi.theLoai);
            sachMoi.namXuatBan = 2025;
            sachMoi.soLuongTong = 1;
            sachMoi.soLuongCon = 1;

            if (sachMoi.isbn.empty() || sachMoi.tenSach.empty()) {
                cout << "ISBN va ten sach khong duoc de trong.\n";
            } else if (cayDoDen.them(sachMoi)) {
                cout << "Da them sach vao cay Do-Den.\n";
                cout << "Luu y: sach chi ton tai trong cay tam thoi, khong ghi de sach.dat.\n";
            } else {
                cout << "ISBN da ton tai trong cay Do-Den.\n";
            }
        } else if (luaChon == 4) {
            string isbn;
            cout << "Nhap ISBN can xoa khoi cay Do-Den tam thoi: ";
            getline(cin, isbn);
            if (cayDoDen.xoa(isbn)) {
                cout << "Da xoa sach khoi cay Do-Den tam thoi. File sach.dat khong thay doi.\n";
            } else {
                cout << "Khong tim thay ISBN trong cay Do-Den.\n";
            }
        } else if (luaChon == 5) {
            CayDoDen cayDoDenGoc;
            for (size_t i = 0; i < danhSachSach.size(); ++i) {
                cayDoDenGoc.them(danhSachSach[i]);
            }
            cout << "\nSo sanh hai cay tren cung danh sach sach ban dau:\n";
            cout << "Cay AVL: " << cayAVL.kichThuoc() << " sach, tinh chat can bang: "
                 << (cayAVL.cayCanBang() ? "hop le" : "khong hop le") << "\n";
            cout << "Cay Do-Den: " << cayDoDenGoc.kichThuoc() << " sach, tinh chat mau: "
                 << (cayDoDenGoc.kiemTraCay() ? "hop le" : "khong hop le") << "\n";
            cout << "Ca hai deu tim kiem O(log n) trong truong hop xau nhat.\n";
            cout << "AVL can bang chat hon; Do-Den co the cao hon mot chut nhung dung quy tac mau de giu O(log n).\n";
        } else if (luaChon == 6) {
            cout << "Kiem tra cay Do-Den: "
                 << (cayDoDen.kiemTraCay() ? "HOP LE" : "KHONG HOP LE") << "\n";
            cout << "So nut hien tai: " << cayDoDen.kichThuoc() << "\n";
        } else if (luaChon == 0) {
            tiepTuc = false;
        } else {
            cout << "Lua chon khong hop le.\n";
        }
    }
}
