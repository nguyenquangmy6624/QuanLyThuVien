#include "mang_dong.h"
#include <iostream>

using namespace std;

MangDong::MangDong(int sucChuaBanDau) {
    if (sucChuaBanDau < 1) sucChuaBanDau = 4;

    sucChua = sucChuaBanDau;
    soPhanTu = 0;
    duLieu = new GiaoDich[sucChua];
}

MangDong::~MangDong() {
    delete[] duLieu;
}

// Tao mang moi co suc chua gap doi va chep du lieu cu sang.
void MangDong::tangSucChua() {
    int sucChuaMoi = sucChua * 2;
    GiaoDich* mangMoi = new GiaoDich[sucChuaMoi];

    for (int i = 0; i < soPhanTu; i++) {
        mangMoi[i] = duLieu[i];
    }

    delete[] duLieu;
    duLieu = mangMoi;
    sucChua = sucChuaMoi;
}

void MangDong::themCuoi(const GiaoDich& giaoDich) {
    if (soPhanTu == sucChua) {
        tangSucChua();
    }

    duLieu[soPhanTu] = giaoDich;
    soPhanTu++;
}

bool MangDong::xoaTai(int viTri) {
    if (viTri < 0 || viTri >= soPhanTu) return false;

    for (int i = viTri; i < soPhanTu - 1; i++) {
        duLieu[i] = duLieu[i + 1];
    }

    soPhanTu--;
    return true;
}

GiaoDich& MangDong::operator[](int viTri) {
    return duLieu[viTri];
}

const GiaoDich& MangDong::operator[](int viTri) const {
    return duLieu[viTri];
}

int MangDong::kichThuoc() const {
    return soPhanTu;
}

int MangDong::sucChuaHienTai() const {
    return sucChua;
}

bool MangDong::rong() const {
    return soPhanTu == 0;
}

void MangDong::xoaTatCa() {
    soPhanTu = 0;
}
