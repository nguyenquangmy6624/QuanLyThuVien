#ifndef CAY_BST_H
#define CAY_BST_H

#include "cacstruct.h"
#include <vector>

// Moi nut BST luu mot cuon sach.
struct NutBST {
    Sach duLieu;
    NutBST* trai;
    NutBST* phai;
};

// BST dung de liet ke danh muc sach tang dan theo ISBN.
class CayBSTSach {
private:
    NutBST* goc;
    int soLuong;

    NutBST* themNut(NutBST* nut, Sach sach, bool& themThanhCong);
    void chenTheoTrungVi(const std::vector<Sach>& danhSach, int dau, int cuoi);
    void duyetInOrder(NutBST* nut, std::vector<Sach>& ketQua) const;
    void giaiPhong(NutBST* nut);

public:
    CayBSTSach();
    ~CayBSTSach();

    CayBSTSach(const CayBSTSach&) = delete;
    CayBSTSach& operator=(const CayBSTSach&) = delete;

    bool them(const Sach& sach);
    void taoTuDanhSach(const std::vector<Sach>& danhSach);
    void duyetInOrder(std::vector<Sach>& ketQua) const;
    int kichThuoc() const;
};

#endif
