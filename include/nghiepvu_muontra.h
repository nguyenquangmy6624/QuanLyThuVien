#ifndef NGHIEPVU_MUONTRA_H
#define NGHIEPVU_MUONTRA_H

#include "cay_avl.h"
#include "bangbam_docgia.h"
#include "danh_sach_phieumuon.h"
#include <string>

namespace NghiepVuMuonTra {

// Quy tac nghiep vu mac dinh do nhom quy uoc vi de bai chua chi dinh cu the.
const int SO_PHIEU_DANG_MUON_TOI_DA = 3;
const double TIEN_PHAT_MOI_NGAY = 5000.0; // VND/ngay qua han

bool ngayHopLe(const std::string& ngayISO);
int soSanhNgay(const std::string& ngayA, const std::string& ngayB);
int tinhSoNgayQuaHan(const std::string& ngayHenTra, const std::string& ngayTra);

// Tao phieu muon va tru mot cuon sach con trong AVL.
bool lapPhieuMuon(const PhieuMuon& thongTin,
                  CayAVL& caySach,
                  const BangBamDocGia& bangDocGia,
                  DanhSachPhieuMuon& danhSachPhieu,
                  std::string& loi);

// Tra sach, cap nhat ton kho, trang thai phieu va tien phat.
bool traSach(const std::string& maPhieu,
             const std::string& ngayTra,
             CayAVL& caySach,
             DanhSachPhieuMuon& danhSachPhieu,
             double& tienPhat,
             std::string& loi);

} // namespace NghiepVuMuonTra

#endif
