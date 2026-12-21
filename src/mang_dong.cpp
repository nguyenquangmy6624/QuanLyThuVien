#include "mang_dong.h"
#include <iostream>

using namespace std;

// Chuc nang: Khoi tao Dynamic Array voi suc chua ban dau.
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

// Chuc nang: Them giao dich vao cuoi mang; tu mo rong khi mang da day.
void MangDong::themCuoi(const GiaoDich& giaoDich) {
    if (soPhanTu == sucChua) {
        tangSucChua();
    }

    duLieu[soPhanTu] = giaoDich;
    soPhanTu++;
}

// Chuc nang: Xoa giao dich tai vi tri va dich cac phan tu phia sau sang trai.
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

// Chuc nang: Giai phong mang dong va dua kich thuoc ve 0.
void MangDong::xoaTatCa() {
    soPhanTu = 0;
}
