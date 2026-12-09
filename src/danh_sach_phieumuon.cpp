#include "danh_sach_phieumuon.h"

using namespace std;

// Tao mot nut moi chua thong tin phieu muon.
DanhSachPhieuMuon::Nut::Nut(const PhieuMuon& phieu) {
    duLieu = phieu;
    tiepTheo = NULL;
}

// Ban dau danh sach chua co nut nao.
DanhSachPhieuMuon::DanhSachPhieuMuon() {
    dau_ = NULL;
    cuoi_ = NULL;
    soLuong_ = 0;
}

DanhSachPhieuMuon::~DanhSachPhieuMuon() {
    xoaTatCa();
}

// Them vao cuoi danh sach. Co con tro cuoi nen thao tac nay O(1).
void DanhSachPhieuMuon::themCuoi(const PhieuMuon& phieu) {
    Nut* nutMoi = new Nut(phieu);

    if (dau_ == NULL) {
        // Danh sach dang rong: nut moi vua la dau vua la cuoi.
        dau_ = nutMoi;
        cuoi_ = nutMoi;
    } else {
        cuoi_->tiepTheo = nutMoi;
        cuoi_ = nutMoi;
    }

    soLuong_++;
}

// Tim ma phieu, noi nut truoc voi nut sau roi xoa nut can tim.
bool DanhSachPhieuMuon::xoa(const string& maPhieu) {
    Nut* hienTai = dau_;
    Nut* truoc = NULL;

    while (hienTai != NULL) {
        if (hienTai->duLieu.maPhieu == maPhieu) {
            if (truoc == NULL) {
                // Xoa nut dau danh sach.
                dau_ = hienTai->tiepTheo;
            } else {
                truoc->tiepTheo = hienTai->tiepTheo;
            }

            if (hienTai == cuoi_) {
                cuoi_ = truoc;
            }

            delete hienTai;
            soLuong_--;

            if (dau_ == NULL) cuoi_ = NULL;
            return true;
        }

        truoc = hienTai;
        hienTai = hienTai->tiepTheo;
    }

    return false;
}

// Tim phieu muon theo ma phieu.
PhieuMuon* DanhSachPhieuMuon::timKiem(const string& maPhieu) {
    Nut* hienTai = dau_;

    while (hienTai != NULL) {
        if (hienTai->duLieu.maPhieu == maPhieu) {
            return &hienTai->duLieu;
        }
        hienTai = hienTai->tiepTheo;
    }

    return NULL;
}

const PhieuMuon* DanhSachPhieuMuon::timKiem(const string& maPhieu) const {
    Nut* hienTai = dau_;

    while (hienTai != NULL) {
        if (hienTai->duLieu.maPhieu == maPhieu) {
            return &hienTai->duLieu;
        }
        hienTai = hienTai->tiepTheo;
    }

    return NULL;
}

// Nap danh sach tu vector tam doc tu file.
void DanhSachPhieuMuon::napTuVector(const vector<PhieuMuon>& danhSach) {
    xoaTatCa();

    for (int i = 0; i < (int)danhSach.size(); i++) {
        themCuoi(danhSach[i]);
    }
}

// Sao chep cac nut ra vector de ghi xuong file.
void DanhSachPhieuMuon::toVector(vector<PhieuMuon>& ketQua) const {
    ketQua.clear();
    Nut* hienTai = dau_;

    while (hienTai != NULL) {
        ketQua.push_back(hienTai->duLieu);
        hienTai = hienTai->tiepTheo;
    }
}

size_t DanhSachPhieuMuon::kichThuoc() const {
    return soLuong_;
}

bool DanhSachPhieuMuon::rong() const {
    return dau_ == NULL;
}

// Giai phong tung nut de tranh ro ri bo nho.
void DanhSachPhieuMuon::xoaTatCa() {
    Nut* hienTai = dau_;

    while (hienTai != NULL) {
        Nut* nutTiep = hienTai->tiepTheo;
        delete hienTai;
        hienTai = nutTiep;
    }

    dau_ = NULL;
    cuoi_ = NULL;
    soLuong_ = 0;
}
