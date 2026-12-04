#ifndef THONGKE_H
#define THONGKE_H

#include "cacstruct.h"
#include <map>
#include <string>
#include <vector>
#include <iosfwd>

struct BaoCaoThongKe {
    std::map<std::string, int> luotTheoThang;
    std::map<std::string, int> luotTheoTheLoai;
    std::map<std::string, int> luotTheoDocGia;
    std::map<std::string, int> luotTheoISBN;
};

// Moi ban ghi phieu muon duoc tinh la mot luot muon, ke ca phieu da tra.
BaoCaoThongKe tongHopThongKe(const std::vector<PhieuMuon>& phieu,
                             const std::vector<Sach>& sach,
                             const std::vector<DocGia>& docGia);

void menuThongKeBaoCao();

#endif
