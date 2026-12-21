#include "goiysach.h"
#include "dothi_sach.h"
#include "luutru.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
void inDanhSachGoiY(const vector<Sach>& danhSach) {
    if (danhSach.empty()) { cout << "Khong co sach cung the loai de goi y.\n"; return; }
    cout << left << setw(16) << "ISBN" << setw(34) << "Ten sach" << setw(24) << "Tac gia" << "The loai\n";
    cout << string(95, '-') << "\n";
    for (vector<Sach>::const_iterator it = danhSach.begin(); it != danhSach.end(); ++it)
        cout << left << setw(16) << it->isbn << setw(34) << it->tenSach.substr(0, 32)
             << setw(24) << it->tacGia.substr(0, 22) << it->theLoai << "\n";
}
}

// Chuc nang: Hien thi menu chon sach goc va thuat toan BFS hoac DFS de goi y sach.
void menuGoiYSach() {
    vector<Sach> sach;
    string loi;
    if (!docDanhSachSach(sach, loi)) { cout << "Khong doc duoc danh sach sach: " << loi << "\n"; return; }
    DoThiSach doThi;
    doThi.xayDung(sach);
    cout << "\n========== GOI Y SACH BANG DO THI (TUAN 7) ==========\n"
         << "So dinh: " << doThi.soDinh() << " | So canh: " << doThi.soCanh() << "\n"
         << "1. Goi y bang BFS\n2. Goi y bang DFS\n0. Quay lai\nChon: ";
    string chon;
    getline(cin, chon);
    if (chon == "0") return;
    if (chon != "1" && chon != "2") { cout << "Lua chon khong hop le.\n"; return; }
    cout << "Nhap ISBN cua sach ban dang quan tam: ";
    string isbn;
    getline(cin, isbn);
    vector<Sach> ketQua;
    const bool timThay = chon == "1" ? doThi.goiYBFS(isbn, ketQua) : doThi.goiYDFS(isbn, ketQua);
    if (!timThay) { cout << "Khong tim thay ISBN trong do thi.\n"; return; }
    cout << (chon == "1" ? "\nKET QUA GOI Y BFS\n" : "\nKET QUA GOI Y DFS\n");
    inDanhSachGoiY(ketQua);
}
