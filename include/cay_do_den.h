#ifndef CAY_DO_DEN_H
#define CAY_DO_DEN_H

#include "cacstruct.h"
#include <string>
#include <vector>

// Moi nut cua cay do-den luu mot cuon sach.
// mauDo = true: nut do; mauDo = false: nut den.
struct NutDoDen {
    Sach duLieu;
    bool mauDo;
    NutDoDen* trai;
    NutDoDen* phai;
    NutDoDen* cha;
};

// Cay do-den dung lam chi muc thu nghiem de tim sach theo ISBN.
class CayDoDen {
private:
    NutDoDen* goc;
    int soLuong;

    void quayTrai(NutDoDen* nut);
    void quayPhai(NutDoDen* nut);
    void canBangSauKhiThem(NutDoDen* nut);
    void canBangSauKhiXoa(NutDoDen* nut, NutDoDen* chaNut, bool nutLaConTrai);
    void thayNut(NutDoDen* nutCu, NutDoDen* nutMoi);
    NutDoDen* timNutNhoNhat(NutDoDen* nut) const;
    NutDoDen* timNut(const std::string& isbn) const;
    void duyetInOrder(NutDoDen* nut, std::vector<Sach>& ketQua) const;
    void giaiPhong(NutDoDen* nut);
    int kiemTraMau(NutDoDen* nut, bool& hopLe) const;
    bool kiemTraConTroCha(NutDoDen* nut, NutDoDen* cha) const;

public:
    CayDoDen();
    ~CayDoDen();

    // Cay quan ly bang con tro, khong sao chep truc tiep.
    CayDoDen(const CayDoDen&) = delete;
    CayDoDen& operator=(const CayDoDen&) = delete;

    bool them(const Sach& sach);
    const Sach* timKiem(const std::string& isbn) const;
    bool xoa(const std::string& isbn);
    void duyetTangDan(std::vector<Sach>& ketQua) const;
    int kichThuoc() const;
    bool kiemTraCay() const;
    void xoaTatCa();
};

#endif
