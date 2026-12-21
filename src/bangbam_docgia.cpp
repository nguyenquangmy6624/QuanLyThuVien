#include "bangbam_docgia.h"

using namespace std;

BangBamDocGia::Nut::Nut(const DocGia& docGia) : duLieu(docGia), tiepTheo(NULL) {}

// Chuc nang: Khoi tao bang bam va tao cac bucket ban dau.
BangBamDocGia::BangBamDocGia(size_t sucChuaBanDau)
    : buckets_(NULL), sucChua_(sucChuaBanDau < 5 ? 5 : sucChuaBanDau), soLuong_(0) {
    buckets_ = new Nut*[sucChua_];
    for (size_t i = 0; i < sucChua_; ++i) buckets_[i] = NULL;
}

BangBamDocGia::~BangBamDocGia() { xoaTatCa(); delete[] buckets_; }

// Ham bam don gian: lan luot nhan 31 roi cong ma ASCII cua tung ky tu.
// Cuoi cung lay chia du cho so bucket de ra vi tri trong bang.
size_t BangBamDocGia::bam(const string& khoa) const {
    unsigned long long giaTri = 0;
    for (size_t i = 0; i < khoa.size(); i++) {
        giaTri = (giaTri * 31 + (unsigned char)khoa[i]) % sucChua_;
    }
    return (size_t)giaTri;
}

// Chuc nang: Tao lai bang bucket lon hon va dua cac node cu sang bucket moi.
void BangBamDocGia::doiSucChua(size_t sucChuaMoi) {
    Nut** bangMoi = new Nut*[sucChuaMoi];
    for (size_t i = 0; i < sucChuaMoi; ++i) bangMoi[i] = NULL;
    for (size_t i = 0; i < sucChua_; ++i) {
        Nut* hienTai = buckets_[i];
        while (hienTai != NULL) {
            Nut* tiep = hienTai->tiepTheo;
            unsigned long long giaTri = 0;
            const string& khoa = hienTai->duLieu.cmndCccd;
            for (size_t j = 0; j < khoa.size(); j++) {
                giaTri = (giaTri * 31 + (unsigned char)khoa[j]) % sucChuaMoi;
            }
            size_t viTri = (size_t)giaTri;
            hienTai->tiepTheo = bangMoi[viTri];
            bangMoi[viTri] = hienTai;
            hienTai = tiep;
        }
    }
    delete[] buckets_;
    buckets_ = bangMoi;
    sucChua_ = sucChuaMoi;
}

// Chuc nang: Mo rong bang khi he so tai dat nguong 75 phan tram.
void BangBamDocGia::moRongNeuCan() {
    if (soLuong_ * 4 >= sucChua_ * 3) doiSucChua(sucChua_ * 2 + 1);
}

// Chuc nang: Them doc gia vao bucket; tu choi ma rong hoac CMND/CCCD bi trung.
bool BangBamDocGia::them(const DocGia& docGia) {
    if (docGia.cmndCccd.empty() || timKiem(docGia.cmndCccd) != NULL) return false;
    moRongNeuCan();
    const size_t viTri = bam(docGia.cmndCccd);
    Nut* nutMoi = new Nut(docGia);
    nutMoi->tiepTheo = buckets_[viTri];
    buckets_[viTri] = nutMoi;
    ++soLuong_;
    return true;
}

// Chuc nang: Tim doc gia theo CMND/CCCD va thay thong tin bang du lieu moi.
bool BangBamDocGia::capNhat(const DocGia& docGia) {
    DocGia* timThay = timKiem(docGia.cmndCccd);
    if (timThay == NULL) return false;
    *timThay = docGia;
    return true;
}

// Chuc nang: Xoa node doc gia trong danh sach lien ket cua bucket tuong ung.
bool BangBamDocGia::xoa(const string& cmndCccd) {
    const size_t viTri = bam(cmndCccd);
    Nut* hienTai = buckets_[viTri];
    Nut* truoc = NULL;
    while (hienTai != NULL) {
        if (hienTai->duLieu.cmndCccd == cmndCccd) {
            if (truoc == NULL) buckets_[viTri] = hienTai->tiepTheo;
            else truoc->tiepTheo = hienTai->tiepTheo;
            delete hienTai;
            --soLuong_;
            return true;
        }
        truoc = hienTai;
        hienTai = hienTai->tiepTheo;
    }
    return false;
}

// Chuc nang: Tim doc gia theo CMND/CCCD trong bucket da bam.
DocGia* BangBamDocGia::timKiem(const string& cmndCccd) {
    const size_t viTri = bam(cmndCccd);
    for (Nut* nut = buckets_[viTri]; nut != NULL; nut = nut->tiepTheo)
        if (nut->duLieu.cmndCccd == cmndCccd) return &nut->duLieu;
    return NULL;
}

const DocGia* BangBamDocGia::timKiem(const string& cmndCccd) const {
    const size_t viTri = bam(cmndCccd);
    for (Nut* nut = buckets_[viTri]; nut != NULL; nut = nut->tiepTheo)
        if (nut->duLieu.cmndCccd == cmndCccd) return &nut->duLieu;
    return NULL;
}

// Chuc nang: Sao chep cac doc gia trong bang bam sang vector de luu tep hoac hien thi.
void BangBamDocGia::toVector(vector<DocGia>& ketQua) const {
    ketQua.clear();
    ketQua.reserve(soLuong_);
    for (size_t i = 0; i < sucChua_; ++i)
        for (Nut* nut = buckets_[i]; nut != NULL; nut = nut->tiepTheo) ketQua.push_back(nut->duLieu);
}

size_t BangBamDocGia::kichThuoc() const { return soLuong_; }
size_t BangBamDocGia::sucChua() const { return sucChua_; }

size_t BangBamDocGia::doDaiDayLonNhat() const {
    size_t lonNhat = 0;
    for (size_t i = 0; i < sucChua_; ++i) {
        size_t doDai = 0;
        for (Nut* nut = buckets_[i]; nut != NULL; nut = nut->tiepTheo) ++doDai;
        if (doDai > lonNhat) lonNhat = doDai;
    }
    return lonNhat;
}

// Chuc nang: Giai phong cac node trong moi bucket va dua so luong ve 0.
void BangBamDocGia::xoaTatCa() {
    for (size_t i = 0; i < sucChua_; ++i) {
        Nut* nut = buckets_[i];
        while (nut != NULL) {
            Nut* tiep = nut->tiepTheo;
            delete nut;
            nut = tiep;
        }
        buckets_[i] = NULL;
    }
    soLuong_ = 0;
}
