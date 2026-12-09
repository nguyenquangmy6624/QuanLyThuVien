#ifndef THONGKE_H
#define THONGKE_H

#include "cacstruct.h"
#include <string>
#include <vector>

// Moi dong thong ke gom mot khoa (thang, the loai, CMND hoac ISBN)
// va so luot muon tuong ung.
struct DongThongKe {
    std::string khoa;
    int soLuot;
};

struct BaoCaoThongKe {
    std::vector<DongThongKe> luotTheoThang;
    std::vector<DongThongKe> luotTheoTheLoai;
    std::vector<DongThongKe> luotTheoDocGia;
    std::vector<DongThongKe> luotTheoISBN;
};

// Moi phieu muon duoc tinh la mot luot, ke ca phieu da tra.
BaoCaoThongKe tongHopThongKe(const std::vector<PhieuMuon>& phieu,
                             const std::vector<Sach>& sach,
                             const std::vector<DocGia>& docGia);

void menuThongKeBaoCao();

#endif
