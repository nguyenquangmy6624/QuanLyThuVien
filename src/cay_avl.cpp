#include "cay_avl.h"
#include <iostream>

using namespace std;

// Khoi tao cay rong.
CayAVL::CayAVL() {
    goc = NULL;
    soLuong = 0;
}

// Khi ket thuc, giai phong toan bo cac nut da cap phat.
CayAVL::~CayAVL() {
    xoaTatCa();
}

// Cay rong co chieu cao bang 0.
int CayAVL::layChieuCao(NutAVL* nut) {
    if (nut == NULL) return 0;
    return nut->chieuCao;
}

int CayAVL::soLonHon(int a, int b) const {
    if (a > b) return a;
    return b;
}

// He so can bang = chieu cao cay con trai - chieu cao cay con phai.
int CayAVL::tinhCanBang(NutAVL* nut) {
    if (nut == NULL) return 0;
    return layChieuCao(nut->trai) - layChieuCao(nut->phai);
}

// Quay phai dung cho truong hop mat can bang LL.
NutAVL* CayAVL::quayPhai(NutAVL* nut) {
    NutAVL* nutMoi = nut->trai;
    NutAVL* cayPhu = nutMoi->phai;

    nutMoi->phai = nut;
    nut->trai = cayPhu;

    nut->chieuCao = 1 + soLonHon(layChieuCao(nut->trai), layChieuCao(nut->phai));
    nutMoi->chieuCao = 1 + soLonHon(layChieuCao(nutMoi->trai), layChieuCao(nutMoi->phai));

    return nutMoi;
}

// Quay trai dung cho truong hop mat can bang RR.
NutAVL* CayAVL::quayTrai(NutAVL* nut) {
    NutAVL* nutMoi = nut->phai;
    NutAVL* cayPhu = nutMoi->trai;

    nutMoi->trai = nut;
    nut->phai = cayPhu;

    nut->chieuCao = 1 + soLonHon(layChieuCao(nut->trai), layChieuCao(nut->phai));
    nutMoi->chieuCao = 1 + soLonHon(layChieuCao(nutMoi->trai), layChieuCao(nutMoi->phai));

    return nutMoi;
}

// Them sach vao cay. Neu ISBN da ton tai thi khong them nua.
NutAVL* CayAVL::themNut(NutAVL* nut, Sach sach, bool& themThanhCong) {
    if (nut == NULL) {
        NutAVL* nutMoi = new NutAVL;
        nutMoi->duLieu = sach;
        nutMoi->trai = NULL;
        nutMoi->phai = NULL;
        nutMoi->chieuCao = 1;
        themThanhCong = true;
        return nutMoi;
    }

    if (sach.isbn < nut->duLieu.isbn) {
        nut->trai = themNut(nut->trai, sach, themThanhCong);
    } else if (sach.isbn > nut->duLieu.isbn) {
        nut->phai = themNut(nut->phai, sach, themThanhCong);
    } else {
        // ISBN trung nhau.
        return nut;
    }

    // Cap nhat chieu cao sau khi them nut.
    nut->chieuCao = 1 + soLonHon(layChieuCao(nut->trai), layChieuCao(nut->phai));
    int canBang = tinhCanBang(nut);

    // Truong hop LL: lech trai va nut moi nam ben trai.
    if (canBang > 1 && sach.isbn < nut->trai->duLieu.isbn) {
        return quayPhai(nut);
    }

    // Truong hop RR: lech phai va nut moi nam ben phai.
    if (canBang < -1 && sach.isbn > nut->phai->duLieu.isbn) {
        return quayTrai(nut);
    }

    // Truong hop LR: lech trai nhung nut moi nam ben phai cua con trai.
    if (canBang > 1 && sach.isbn > nut->trai->duLieu.isbn) {
        nut->trai = quayTrai(nut->trai);
        return quayPhai(nut);
    }

    // Truong hop RL: lech phai nhung nut moi nam ben trai cua con phai.
    if (canBang < -1 && sach.isbn < nut->phai->duLieu.isbn) {
        nut->phai = quayPhai(nut->phai);
        return quayTrai(nut);
    }

    return nut;
}

// Tim sach theo ISBN bang cach di tu goc xuong nhanh trai/phai.
NutAVL* CayAVL::timNut(NutAVL* nut, string isbn) const {
    if (nut == NULL) return NULL;
    if (isbn == nut->duLieu.isbn) return nut;

    if (isbn < nut->duLieu.isbn) {
        return timNut(nut->trai, isbn);
    }
    return timNut(nut->phai, isbn);
}

// Tim nut co ISBN nho nhat trong mot cay con.
NutAVL* CayAVL::timNutNhoNhat(NutAVL* nut) {
    while (nut != NULL && nut->trai != NULL) {
        nut = nut->trai;
    }
    return nut;
}

// Xoa sach khoi cay va can bang lai neu can.
NutAVL* CayAVL::xoaNut(NutAVL* nut, string isbn, bool& xoaThanhCong) {
    if (nut == NULL) return NULL;

    if (isbn < nut->duLieu.isbn) {
        nut->trai = xoaNut(nut->trai, isbn, xoaThanhCong);
    } else if (isbn > nut->duLieu.isbn) {
        nut->phai = xoaNut(nut->phai, isbn, xoaThanhCong);
    } else {
        xoaThanhCong = true;

        // Truong hop nut khong co con trai.
        if (nut->trai == NULL) {
            NutAVL* nutCon = nut->phai;
            delete nut;
            return nutCon;
        }

        // Truong hop nut khong co con phai.
        if (nut->phai == NULL) {
            NutAVL* nutCon = nut->trai;
            delete nut;
            return nutCon;
        }

        // Truong hop co hai con: lay nut nho nhat ben cay con phai thay the.
        NutAVL* nutThayThe = timNutNhoNhat(nut->phai);
        nut->duLieu = nutThayThe->duLieu;
        bool daXoaNutThayThe = false;
        nut->phai = xoaNut(nut->phai, nutThayThe->duLieu.isbn, daXoaNutThayThe);
    }

    if (nut == NULL) return NULL;

    // Cap nhat chieu cao va kiem tra can bang sau khi xoa.
    nut->chieuCao = 1 + soLonHon(layChieuCao(nut->trai), layChieuCao(nut->phai));
    int canBang = tinhCanBang(nut);

    if (canBang > 1 && tinhCanBang(nut->trai) >= 0) {
        return quayPhai(nut);
    }
    if (canBang > 1 && tinhCanBang(nut->trai) < 0) {
        nut->trai = quayTrai(nut->trai);
        return quayPhai(nut);
    }
    if (canBang < -1 && tinhCanBang(nut->phai) <= 0) {
        return quayTrai(nut);
    }
    if (canBang < -1 && tinhCanBang(nut->phai) > 0) {
        nut->phai = quayPhai(nut->phai);
        return quayTrai(nut);
    }

    return nut;
}

// Duyet cay theo thu tu: trai - goc - phai.
void CayAVL::duyetInOrder(NutAVL* nut, vector<Sach>& danhSach) const {
    if (nut == NULL) return;
    duyetInOrder(nut->trai, danhSach);
    danhSach.push_back(nut->duLieu);
    duyetInOrder(nut->phai, danhSach);
}

// Giai phong cac nut theo thu tu hau tu: trai - phai - goc.
void CayAVL::giaiPhong(NutAVL* nut) {
    if (nut == NULL) return;
    giaiPhong(nut->trai);
    giaiPhong(nut->phai);
    delete nut;
}

// Kiem tra cay co can bang va chieu cao luu trong tung nut co dung khong.
bool CayAVL::kiemTraCanBang(NutAVL* nut, int& chieuCaoThucTe) const {
    if (nut == NULL) {
        chieuCaoThucTe = 0;
        return true;
    }

    int caoTrai = 0;
    int caoPhai = 0;

    if (!kiemTraCanBang(nut->trai, caoTrai)) return false;
    if (!kiemTraCanBang(nut->phai, caoPhai)) return false;

    chieuCaoThucTe = 1 + soLonHon(caoTrai, caoPhai);
    int lech = caoTrai - caoPhai;
    if (lech < -1 || lech > 1) return false;
    if (nut->chieuCao != chieuCaoThucTe) return false;

    return true;
}

// Chuc nang: Ham cong khai them sach theo ISBN va cap nhat goc sau khi can bang.
bool CayAVL::them(const Sach& sach) {
    bool themThanhCong = false;
    goc = themNut(goc, sach, themThanhCong);
    if (themThanhCong) soLuong++;
    return themThanhCong;
}

// Chuc nang: Cap nhat thong tin sach da ton tai ma khong thay doi ISBN.
bool CayAVL::capNhat(const Sach& sach) {
    NutAVL* nut = timNut(goc, sach.isbn);
    if (nut == NULL) return false;
    nut->duLieu = sach;
    return true;
}

// Chuc nang: Xoa sach theo ISBN va giu cay AVL can bang.
bool CayAVL::xoa(const string& isbn) {
    bool xoaThanhCong = false;
    goc = xoaNut(goc, isbn, xoaThanhCong);
    if (xoaThanhCong) soLuong--;
    return xoaThanhCong;
}

// Chuc nang: Tim sach theo ISBN va tra ve con tro den du lieu neu tim thay.
const Sach* CayAVL::timKiem(const string& isbn) const {
    NutAVL* nut = timNut(goc, isbn);
    if (nut == NULL) return NULL;
    return &nut->duLieu;
}

// Chuc nang: Lay toan bo sach theo ISBN tang dan bang duyet In-order.
void CayAVL::duyetTangDan(vector<Sach>& danhSach) const {
    danhSach.clear();
    duyetInOrder(goc, danhSach);
}

int CayAVL::kichThuoc() const {
    return soLuong;
}

bool CayAVL::rong() const {
    return goc == NULL;
}

// Chuc nang: Kiem tra cay co thoa dieu kien chenh lech chieu cao cua AVL hay khong.
bool CayAVL::cayCanBang() const {
    int chieuCaoThucTe = 0;
    return kiemTraCanBang(goc, chieuCaoThucTe);
}

void CayAVL::xoaTatCa() {
    giaiPhong(goc);
    goc = NULL;
    soLuong = 0;
}
