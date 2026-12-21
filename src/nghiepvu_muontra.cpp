#include "nghiepvu_muontra.h"

#include <cstdlib>
#include <vector>

using namespace std;

namespace {
// Tach chuoi YYYY-MM-DD thanh nam, thang, ngay va kiem tra ngay hop le.
bool tachNgay(const string& ngay, int& nam, int& thang, int& ngayTrongThang) {
    if (ngay.size() != 10 || ngay[4] != '-' || ngay[7] != '-') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (ngay[i] < '0' || ngay[i] > '9') return false;
    }

    nam = atoi(ngay.substr(0, 4).c_str());
    thang = atoi(ngay.substr(5, 2).c_str());
    ngayTrongThang = atoi(ngay.substr(8, 2).c_str());

    if (nam < 1 || thang < 1 || thang > 12) return false;

    int soNgayTrongThang[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool namNhuan = (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
    if (namNhuan) soNgayTrongThang[1] = 29;

    if (ngayTrongThang < 1 || ngayTrongThang > soNgayTrongThang[thang - 1]) return false;
    return true;
}

// Doi ngay thanh tong so ngay tinh tu ngay 01/01/0001.
// Cach tinh: so ngay cua cac nam truoc + so ngay cua cac thang truoc + ngay hien tai.
long long ngayThanhSo(int nam, int thang, int ngay) {
    long long soNamTruoc = nam - 1;
    long long tong = soNamTruoc * 365;

    // Cong them ngay cua cac nam nhuan truoc do.
    tong += soNamTruoc / 4 - soNamTruoc / 100 + soNamTruoc / 400;

    int soNgayTrongThang[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool namNhuan = (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
    if (namNhuan) soNgayTrongThang[1] = 29;

    for (int i = 0; i < thang - 1; i++) {
        tong += soNgayTrongThang[i];
    }

    tong += ngay;
    return tong;
}
}

namespace NghiepVuMuonTra {

// Chuc nang: Kiem tra ngay theo dinh dang YYYY-MM-DD, bao gom so ngay cua thang va nam nhuan.
bool ngayHopLe(const string& ngayISO) {
    int nam = 0, thang = 0, ngay = 0;
    return tachNgay(ngayISO, nam, thang, ngay);
}

// Chuc nang: So sanh hai ngay de biet ngay nao truoc, sau hoac bang nhau.
int soSanhNgay(const string& ngayA, const string& ngayB) {
    int namA = 0, thangA = 0, ngayATrongThang = 0;
    int namB = 0, thangB = 0, ngayBTrongThang = 0;

    if (!tachNgay(ngayA, namA, thangA, ngayATrongThang)) return 0;
    if (!tachNgay(ngayB, namB, thangB, ngayBTrongThang)) return 0;

    long long a = ngayThanhSo(namA, thangA, ngayATrongThang);
    long long b = ngayThanhSo(namB, thangB, ngayBTrongThang);

    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

// Chuc nang: Tinh so ngay tre giua ngay hen tra va ngay tra thuc te.
int tinhSoNgayQuaHan(const string& ngayHenTra, const string& ngayTra) {
    if (!ngayHopLe(ngayHenTra) || !ngayHopLe(ngayTra)) return 0;
    if (soSanhNgay(ngayTra, ngayHenTra) <= 0) return 0;

    int namHen, thangHen, ngayHen;
    int namTra, thangTra, ngayTraTrongThang;
    tachNgay(ngayHenTra, namHen, thangHen, ngayHen);
    tachNgay(ngayTra, namTra, thangTra, ngayTraTrongThang);

    return (int)(ngayThanhSo(namTra, thangTra, ngayTraTrongThang) -
                 ngayThanhSo(namHen, thangHen, ngayHen));
}

// Chuc nang: Kiem tra ma phieu, doc gia, sach, ngay va ton kho; neu hop le thi tru mot sach va them phieu.
bool lapPhieuMuon(const PhieuMuon& thongTin,
                  CayAVL& caySach,
                  const BangBamDocGia& bangDocGia,
                  DanhSachPhieuMuon& danhSachPhieu,
                  string& loi) {
    if (thongTin.maPhieu.empty() || thongTin.cmndCccd.empty() || thongTin.isbn.empty()) {
        loi = "Ma phieu, CMND/CCCD va ISBN khong duoc de trong."; return false;
    }
    if (danhSachPhieu.timKiem(thongTin.maPhieu) != NULL) {
        loi = "Ma phieu muon da ton tai."; return false;
    }
    if (!ngayHopLe(thongTin.ngayMuon) || !ngayHopLe(thongTin.ngayHenTra)) {
        loi = "Ngay muon/ngay hen tra phai dung dinh dang YYYY-MM-DD va la ngay hop le."; return false;
    }
    if (soSanhNgay(thongTin.ngayHenTra, thongTin.ngayMuon) < 0) {
        loi = "Ngay hen tra khong duoc truoc ngay muon."; return false;
    }
    if (bangDocGia.timKiem(thongTin.cmndCccd) == NULL) {
        loi = "Khong ton tai doc gia co CMND/CCCD nay."; return false;
    }
    const Sach* sachTimThay = caySach.timKiem(thongTin.isbn);
    if (sachTimThay == NULL) {
        loi = "Khong tim thay sach theo ISBN."; return false;
    }
    if (sachTimThay->soLuongCon <= 0) {
        loi = "Sach da duoc muon het, khong con cuon de cho muon."; return false;
    }

    int soPhieuDangMuon = 0;
    vector<PhieuMuon> cacPhieu;
    danhSachPhieu.toVector(cacPhieu);
    for (vector<PhieuMuon>::const_iterator it = cacPhieu.begin(); it != cacPhieu.end(); ++it) {
        if (it->cmndCccd == thongTin.cmndCccd && !it->daTra) ++soPhieuDangMuon;
    }
    if (soPhieuDangMuon >= SO_PHIEU_DANG_MUON_TOI_DA) {
        loi = "Doc gia da dat gioi han " + to_string(SO_PHIEU_DANG_MUON_TOI_DA) + " phieu dang muon.";
        return false;
    }

    Sach sachCapNhat = *sachTimThay;
    --sachCapNhat.soLuongCon;
    if (!caySach.capNhat(sachCapNhat)) {
        loi = "Khong cap nhat duoc so luong sach trong cay AVL."; return false;
    }

    PhieuMuon phieu = thongTin;
    phieu.ngayTra.clear();
    phieu.daTra = false;
    phieu.tienPhat = 0.0;
    danhSachPhieu.themCuoi(phieu);
    loi.clear();
    return true;
}

// Chuc nang: Tim phieu dang muon, tinh tien phat, danh dau da tra va cong lai ton kho.
bool traSach(const string& maPhieu,
             const string& ngayTra,
             CayAVL& caySach,
             DanhSachPhieuMuon& danhSachPhieu,
             double& tienPhat,
             string& loi) {
    tienPhat = 0.0;
    if (!ngayHopLe(ngayTra)) {
        loi = "Ngay tra phai dung dinh dang YYYY-MM-DD va la ngay hop le."; return false;
    }
    PhieuMuon* phieu = danhSachPhieu.timKiem(maPhieu);
    if (phieu == NULL) { loi = "Khong tim thay ma phieu muon."; return false; }
    if (phieu->daTra) { loi = "Phieu muon nay da duoc tra truoc do."; return false; }
    if (soSanhNgay(ngayTra, phieu->ngayMuon) < 0) {
        loi = "Ngay tra khong duoc truoc ngay muon."; return false;
    }
    const Sach* sachTimThay = caySach.timKiem(phieu->isbn);
    if (sachTimThay == NULL) { loi = "Khong tim thay sach cua phieu muon trong cay AVL."; return false; }
    if (sachTimThay->soLuongCon >= sachTimThay->soLuongTong) {
        loi = "So luong con da bang so luong tong; tu choi cap nhat de tranh sai lech kho."; return false;
    }

    const int ngayTre = tinhSoNgayQuaHan(phieu->ngayHenTra, ngayTra);
    tienPhat = static_cast<double>(ngayTre) * TIEN_PHAT_MOI_NGAY;

    Sach sachCapNhat = *sachTimThay;
    ++sachCapNhat.soLuongCon;
    if (!caySach.capNhat(sachCapNhat)) {
        loi = "Khong cap nhat duoc so luong sach trong cay AVL."; return false;
    }

    phieu->ngayTra = ngayTra;
    phieu->daTra = true;
    phieu->tienPhat = tienPhat;
    loi.clear();
    return true;
}

} // namespace NghiepVuMuonTra
