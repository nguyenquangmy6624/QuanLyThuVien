#include "cay_avl.h"
#include "cay_do_den.h"
#include "bangbam_docgia.h"

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
using namespace std::chrono;

static string taoMa(int i) {
    string s = to_string(i);
    while (s.size() < 10) s = "0" + s;
    return s;
}

static Sach taoSach(int i) {
    Sach s = {taoMa(i), "Sach " + to_string(i), "Tac gia", "CNTT", 2025, 5, 5};
    return s;
}

static DocGia taoDocGia(int i) {
    DocGia d = {taoMa(i), "Doc gia " + to_string(i), "test@example.com", "0900000000", "Thuong"};
    return d;
}

template <typename Ham>
static long long doThoiGian(Ham ham) {
    high_resolution_clock::time_point batDau = high_resolution_clock::now();
    ham();
    high_resolution_clock::time_point ketThuc = high_resolution_clock::now();
    return duration_cast<microseconds>(ketThuc - batDau).count();
}

int main(int argc, char* argv[]) {
    int n = 10000;
    if (argc > 1) n = atoi(argv[1]);
    if (n < 100 || n > 200000) {
        cerr << "Nhap so luong tu 100 den 200000.\n";
        return 1;
    }

    vector<Sach> sach;
    vector<DocGia> docGia;
    for (int i = 1; i <= n; ++i) {
        sach.push_back(taoSach(i));
        docGia.push_back(taoDocGia(i));
    }

    volatile int demTimThay = 0;
    long long avlThem = doThoiGian([&]() {
        CayAVL cay;
        for (int i = 0; i < n; ++i) cay.them(sach[i]);
    });
    long long rbThem = doThoiGian([&]() {
        CayDoDen cay;
        for (int i = 0; i < n; ++i) cay.them(sach[i]);
    });
    long long hashThem = doThoiGian([&]() {
        BangBamDocGia bang;
        for (int i = 0; i < n; ++i) bang.them(docGia[i]);
    });

    CayAVL avl;
    CayDoDen rb;
    BangBamDocGia hash;
    for (int i = 0; i < n; ++i) { avl.them(sach[i]); rb.them(sach[i]); hash.them(docGia[i]); }

    long long avlTim = doThoiGian([&]() {
        for (int i = 0; i < n; ++i) if (avl.timKiem(sach[i].isbn)) ++demTimThay;
    });
    long long rbTim = doThoiGian([&]() {
        for (int i = 0; i < n; ++i) if (rb.timKiem(sach[i].isbn)) ++demTimThay;
    });
    long long hashTim = doThoiGian([&]() {
        for (int i = 0; i < n; ++i) if (hash.timKiem(docGia[i].cmndCccd)) ++demTimThay;
    });

    ofstream file("data/ketqua_benchmark_tuan9.csv");
    if (!file.is_open()) {
        cerr << "Khong mo duoc data/ketqua_benchmark_tuan9.csv\n";
        return 1;
    }
    file << "SoLuong,CauTruc,Them_us,Tim_us\n";
    file << n << ",AVL," << avlThem << "," << avlTim << "\n";
    file << n << ",Red-Black Tree," << rbThem << "," << rbTim << "\n";
    file << n << ",Hash Table," << hashThem << "," << hashTim << "\n";
    file.close();

    cout << "So luong du lieu: " << n << "\n";
    cout << "AVL           - Them: " << avlThem << " us, Tim: " << avlTim << " us\n";
    cout << "Red-Black     - Them: " << rbThem << " us, Tim: " << rbTim << " us\n";
    cout << "Hash Table    - Them: " << hashThem << " us, Tim: " << hashTim << " us\n";
    cout << "Da ghi ket qua vao data/ketqua_benchmark_tuan9.csv\n";
    return demTimThay == 3 * n ? 0 : 2;
}
