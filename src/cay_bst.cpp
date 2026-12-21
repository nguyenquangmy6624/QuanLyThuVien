#include "cay_bst.h"

using namespace std;

// Chuc nang: Khoi tao cay BST rong.
CayBSTSach::CayBSTSach() {
    goc = NULL;
    soLuong = 0;
}

CayBSTSach::~CayBSTSach() {
    giaiPhong(goc);
}

// Them mot nut theo quy tac BST: nho hon sang trai, lon hon sang phai.
NutBST* CayBSTSach::themNut(NutBST* nut, Sach sach, bool& themThanhCong) {
    if (nut == NULL) {
        NutBST* nutMoi = new NutBST;
        nutMoi->duLieu = sach;
        nutMoi->trai = NULL;
        nutMoi->phai = NULL;
        themThanhCong = true;
        return nutMoi;
    }

    if (sach.isbn < nut->duLieu.isbn) {
        nut->trai = themNut(nut->trai, sach, themThanhCong);
    } else if (sach.isbn > nut->duLieu.isbn) {
        nut->phai = themNut(nut->phai, sach, themThanhCong);
    }

    return nut;
}

// Chuc nang: Them mot sach vao cay BST neu ISBN chua ton tai.
bool CayBSTSach::them(const Sach& sach) {
    bool themThanhCong = false;
    goc = themNut(goc, sach, themThanhCong);
    if (themThanhCong) soLuong++;
    return themThanhCong;
}

// Danh sach dau vao da duoc sap xep tang dan.
// Lay phan tu o giua lam goc de cay khong bi lech ve mot ben.
void CayBSTSach::chenTheoTrungVi(const vector<Sach>& danhSach, int dau, int cuoi) {
    if (dau >= cuoi) return;

    int giua = (dau + cuoi) / 2;
    them(danhSach[giua]);

    chenTheoTrungVi(danhSach, dau, giua);
    chenTheoTrungVi(danhSach, giua + 1, cuoi);
}

// Chuc nang: Tao BST tu danh sach sach, uu tien chen phan tu giua de cay it lech.
void CayBSTSach::taoTuDanhSach(const vector<Sach>& danhSach) {
    // Xoa cay cu truoc khi tao cay moi.
    giaiPhong(goc);
    goc = NULL;
    soLuong = 0;

    chenTheoTrungVi(danhSach, 0, static_cast<int>(danhSach.size()));
}

// In-order: duyet cay con trai, in nut hien tai, duyet cay con phai.
void CayBSTSach::duyetInOrder(NutBST* nut, vector<Sach>& ketQua) const {
    if (nut == NULL) return;

    duyetInOrder(nut->trai, ketQua);
    ketQua.push_back(nut->duLieu);
    duyetInOrder(nut->phai, ketQua);
}

// Chuc nang: Duyet BST theo In-order de lay danh sach ISBN tang dan.
void CayBSTSach::duyetInOrder(vector<Sach>& ketQua) const {
    ketQua.clear();
    duyetInOrder(goc, ketQua);
}

// Chuc nang: Giai phong cac node BST khi huy cay.
void CayBSTSach::giaiPhong(NutBST* nut) {
    if (nut == NULL) return;

    giaiPhong(nut->trai);
    giaiPhong(nut->phai);
    delete nut;
}

int CayBSTSach::kichThuoc() const {
    return soLuong;
}
