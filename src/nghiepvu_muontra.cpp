#include "nghiepvu_muontra.h"

#include <cstdlib>
#include <sstream>

namespace {
bool tachNgay(const std::string& ngay, int& nam, int& thang, int& ngayTrongThang) {
    if (ngay.size() != 10 || ngay[4] != '-' || ngay[7] != '-') return false;
    for (std::size_t i = 0; i < ngay.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (ngay[i] < '0' || ngay[i] > '9') return false;
    }
    nam = std::atoi(ngay.substr(0, 4).c_str());
    thang = std::atoi(ngay.substr(5, 2).c_str());
    ngayTrongThang = std::atoi(ngay.substr(8, 2).c_str());
    if (nam < 1 || thang < 1 || thang > 12) return false;
    static const int SO_NGAY[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int toiDa = SO_NGAY[thang - 1];
    const bool namNhuan = (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
    if (thang == 2 && namNhuan) toiDa = 29;
    return ngayTrongThang >= 1 && ngayTrongThang <= toiDa;
}

// Chuyen ngay duong lich thanh so ngay tu mot moc co dinh (khong phu thuoc timezone).
long long ngayThuTu(int nam, unsigned thang, unsigned ngay) {
    nam -= thang <= 2;
    const int era = (nam >= 0 ? nam : nam - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(nam - era * 400);
    const unsigned doy = (153 * (thang + (thang > 2 ? -3 : 9)) + 2) / 5 + ngay - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return static_cast<long long>(era) * 146097 + static_cast<long long>(doe);
}
}

namespace NghiepVuMuonTra {

bool ngayHopLe(const std::string& ngayISO) {
    int nam = 0, thang = 0, ngay = 0;
    return tachNgay(ngayISO, nam, thang, ngay);
}

int soSanhNgay(const std::string& ngayA, const std::string& ngayB) {
    int namA = 0, thangA = 0, ngayATrongThang = 0;
    int namB = 0, thangB = 0, ngayBTrongThang = 0;
    if (!tachNgay(ngayA, namA, thangA, ngayATrongThang) ||
        !tachNgay(ngayB, namB, thangB, ngayBTrongThang)) return 0;
    const long long a = ngayThuTu(namA, static_cast<unsigned>(thangA), static_cast<unsigned>(ngayATrongThang));
    const long long b = ngayThuTu(namB, static_cast<unsigned>(thangB), static_cast<unsigned>(ngayBTrongThang));
    return a < b ? -1 : (a > b ? 1 : 0);
}

int tinhSoNgayQuaHan(const std::string& ngayHenTra, const std::string& ngayTra) {
    if (!ngayHopLe(ngayHenTra) || !ngayHopLe(ngayTra) || soSanhNgay(ngayTra, ngayHenTra) <= 0) return 0;
    int namA = 0, thangA = 0, ngayA = 0, namB = 0, thangB = 0, ngayB = 0;
    tachNgay(ngayHenTra, namA, thangA, ngayA);
    tachNgay(ngayTra, namB, thangB, ngayB);
    return static_cast<int>(ngayThuTu(namB, static_cast<unsigned>(thangB), static_cast<unsigned>(ngayB)) -
                            ngayThuTu(namA, static_cast<unsigned>(thangA), static_cast<unsigned>(ngayA)));
}

bool lapPhieuMuon(const PhieuMuon& thongTin,
                  CayAVL& caySach,
                  const BangBamDocGia& bangDocGia,
                  DanhSachPhieuMuon& danhSachPhieu,
                  std::string& loi) {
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
    std::vector<PhieuMuon> cacPhieu;
    danhSachPhieu.toVector(cacPhieu);
    for (std::vector<PhieuMuon>::const_iterator it = cacPhieu.begin(); it != cacPhieu.end(); ++it) {
        if (it->cmndCccd == thongTin.cmndCccd && !it->daTra) ++soPhieuDangMuon;
    }
    if (soPhieuDangMuon >= SO_PHIEU_DANG_MUON_TOI_DA) {
        loi = "Doc gia da dat gioi han " + std::to_string(SO_PHIEU_DANG_MUON_TOI_DA) + " phieu dang muon.";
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

bool traSach(const std::string& maPhieu,
             const std::string& ngayTra,
             CayAVL& caySach,
             DanhSachPhieuMuon& danhSachPhieu,
             double& tienPhat,
             std::string& loi) {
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
