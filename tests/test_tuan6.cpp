#include "nghiepvu_muontra.h"
#include "cay_avl.h"
#include "bangbam_docgia.h"
#include "danh_sach_phieumuon.h"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    using namespace NghiepVuMuonTra;
    assert(ngayHopLe("2024-02-29"));
    assert(!ngayHopLe("2025-02-29"));
    assert(!ngayHopLe("2026/11/01"));
    assert(soSanhNgay("2026-11-09", "2026-11-08") > 0);
    assert(tinhSoNgayQuaHan("2026-11-05", "2026-11-08") == 3);
    assert(tinhSoNgayQuaHan("2026-11-05", "2026-11-05") == 0);
    assert(tinhSoNgayQuaHan("2024-02-28", "2024-03-01") == 2); // di qua ngay 29/02 nam nhuan
    assert(tinhSoNgayQuaHan("2025-02-28", "2025-03-01") == 1);

    CayAVL cay;
    Sach s1 = {"9780000000001", "Sach C++", "Tac gia A", "Lap trinh", 2024, 2, 2};
    Sach s2 = {"9780000000002", "Sach Java", "Tac gia B", "Lap trinh", 2023, 1, 1};
    Sach s3 = {"9780000000003", "Sach Toan", "Tac gia C", "Toan hoc", 2022, 1, 1};
    assert(cay.them(s1)); assert(cay.them(s2)); assert(cay.them(s3));

    BangBamDocGia bang;
    DocGia dg = {"079123456789", "Nguyen Van A", "a@example.com", "0900000000", "Thuong"};
    assert(bang.them(dg));

    DanhSachPhieuMuon ds;
    PhieuMuon p1 = {"PM001", dg.cmndCccd, s1.isbn, "2026-11-01", "2026-11-05", "", false, 0.0};
    std::string loi;
    PhieuMuon saiDocGia = {"PM_BAD_READER", "079999999999", s1.isbn, "2026-11-01", "2026-11-05", "", false, 0.0};
    assert(!lapPhieuMuon(saiDocGia, cay, bang, ds, loi));
    PhieuMuon saiSach = {"PM_BAD_BOOK", dg.cmndCccd, "ISBN_KHONG_CO", "2026-11-01", "2026-11-05", "", false, 0.0};
    assert(!lapPhieuMuon(saiSach, cay, bang, ds, loi));
    PhieuMuon saiNgay = {"PM_BAD_DATE", dg.cmndCccd, s1.isbn, "2026-11-05", "2026-11-04", "", false, 0.0};
    assert(!lapPhieuMuon(saiNgay, cay, bang, ds, loi));

    assert(lapPhieuMuon(p1, cay, bang, ds, loi));
    assert(cay.timKiem(s1.isbn)->soLuongCon == 1);
    assert(!lapPhieuMuon(p1, cay, bang, ds, loi)); // trung ma phieu

    PhieuMuon p2 = {"PM002", dg.cmndCccd, s1.isbn, "2026-11-01", "2026-11-05", "", false, 0.0};
    assert(lapPhieuMuon(p2, cay, bang, ds, loi));
    assert(cay.timKiem(s1.isbn)->soLuongCon == 0);
    PhieuMuon sachHet = {"PM_HET_SACH", dg.cmndCccd, s1.isbn, "2026-11-01", "2026-11-05", "", false, 0.0};
    assert(!lapPhieuMuon(sachHet, cay, bang, ds, loi));
    PhieuMuon p3 = {"PM003", dg.cmndCccd, s2.isbn, "2026-11-01", "2026-11-05", "", false, 0.0};
    assert(lapPhieuMuon(p3, cay, bang, ds, loi));
    PhieuMuon p4 = {"PM004", dg.cmndCccd, s3.isbn, "2026-11-01", "2026-11-05", "", false, 0.0};
    assert(!lapPhieuMuon(p4, cay, bang, ds, loi)); // vuot gioi han 3 phieu dang muon

    double tienPhat = 0.0;
    assert(traSach("PM001", "2026-11-08", cay, ds, tienPhat, loi));
    assert(tienPhat == 3.0 * TIEN_PHAT_MOI_NGAY);
    assert(cay.timKiem(s1.isbn)->soLuongCon == 1);
    assert(!traSach("PM001", "2026-11-08", cay, ds, tienPhat, loi)); // tra trung lan hai
    assert(!traSach("PM002", "2026-10-31", cay, ds, tienPhat, loi)); // ngay tra truoc ngay muon
    assert(!traSach("PM_KHONG_CO", "2026-11-08", cay, ds, tienPhat, loi));

    std::cout << "[PASS] Tuan 6: lap phieu, rang buoc ton kho/gioi han, tra sach, tinh phat va ngay thang.\n";
    return 0;
}
