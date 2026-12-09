#ifndef CAY_AVL_H
#define CAY_AVL_H

#include "cacstruct.h"
#include <string>
#include <vector>

// Moi nut trong cay AVL chua thong tin cua mot cuon sach.
struct NutAVL {
    Sach duLieu;
    NutAVL* trai;
    NutAVL* phai;
    int chieuCao;
};

// Cay AVL quan ly sach theo ISBN.
class CayAVL {
private:
    NutAVL* goc;
    int soLuong;

    int layChieuCao(NutAVL* nut);
    int tinhCanBang(NutAVL* nut);
    int soLonHon(int a, int b) const;

    NutAVL* quayPhai(NutAVL* nut);
    NutAVL* quayTrai(NutAVL* nut);
    NutAVL* themNut(NutAVL* nut, Sach sach, bool& themThanhCong);
    NutAVL* xoaNut(NutAVL* nut, std::string isbn, bool& xoaThanhCong);
    NutAVL* timNut(NutAVL* nut, std::string isbn) const;
    NutAVL* timNutNhoNhat(NutAVL* nut);

    void duyetInOrder(NutAVL* nut, std::vector<Sach>& danhSach) const;
    void giaiPhong(NutAVL* nut);
    bool kiemTraCanBang(NutAVL* nut, int& chieuCaoThucTe) const;

public:
    CayAVL();
    ~CayAVL();

    // Khong sao chep cay vi cac nut dang duoc quan ly bang con tro.
    CayAVL(const CayAVL&) = delete;
    CayAVL& operator=(const CayAVL&) = delete;

    bool them(const Sach& sach);
    bool capNhat(const Sach& sach);
    bool xoa(const std::string& isbn);
    const Sach* timKiem(const std::string& isbn) const;
    void duyetTangDan(std::vector<Sach>& danhSach) const;
    int kichThuoc() const;
    bool rong() const;
    bool cayCanBang() const;
    void xoaTatCa();
};

#endif
