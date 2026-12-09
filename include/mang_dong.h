#ifndef MANG_DONG_H
#define MANG_DONG_H

#include "cacstruct.h"

// Mang dong dung de luu lich su giao dich.
// Khi mang day, chuong trinh cap phat mang moi co suc chua gap doi.
class MangDong {
private:
    GiaoDich* duLieu;
    int soPhanTu;
    int sucChua;

    void tangSucChua();

public:
    MangDong(int sucChuaBanDau = 4);
    ~MangDong();

    // Khong cho sao chep de tranh hai mang cung quan ly mot vung nho.
    MangDong(const MangDong&) = delete;
    MangDong& operator=(const MangDong&) = delete;

    void themCuoi(const GiaoDich& giaoDich);
    bool xoaTai(int viTri);
    GiaoDich& operator[](int viTri);
    const GiaoDich& operator[](int viTri) const;

    int kichThuoc() const;
    int sucChuaHienTai() const;
    bool rong() const;
    void xoaTatCa();
};

#endif
