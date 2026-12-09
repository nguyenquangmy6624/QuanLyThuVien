#include "dothi_sach.h"
#include "thongke.h"

#include <cassert>
#include <iostream>
#include <vector>

int timSoLuot(const std::vector<DongThongKe>& danhSach, const std::string& khoa) {
    for (int i = 0; i < (int)danhSach.size(); i++) {
        if (danhSach[i].khoa == khoa) return danhSach[i].soLuot;
    }
    return -1;
}

int main() {
    std::vector<Sach> sach;
    sach.push_back(Sach{"9780000000001", "C++ Co ban", "A", "Lap trinh", 2024, 4, 4});
    sach.push_back(Sach{"9780000000002", "C++ Nang cao", "B", "Lap trinh", 2023, 2, 2});
    sach.push_back(Sach{"9780000000003", "Java", "C", "Lap trinh", 2022, 3, 3});
    sach.push_back(Sach{"9780000000004", "Dai so", "D", "Toan hoc", 2021, 5, 5});

    DoThiSach doThi;
    doThi.xayDung(sach);
    assert(doThi.soDinh() == 4);
    assert(doThi.soCanh() == 3); // ba sach Lap trinh tao thanh tam giac

    std::vector<Sach> goiY;
    assert(doThi.goiYBFS("9780000000001", goiY));
    assert(goiY.size() == 2);
    for (std::size_t i = 0; i < goiY.size(); ++i) assert(goiY[i].theLoai == "Lap trinh");
    assert(doThi.goiYDFS("9780000000002", goiY));
    assert(goiY.size() == 2);
    assert(!doThi.goiYBFS("ISBN_KHONG_CO", goiY));

    std::vector<DocGia> docGia;
    docGia.push_back(DocGia{"079000000001", "Nguyen Van A", "a@example.com", "0900000001", "Thuong"});
    docGia.push_back(DocGia{"079000000002", "Tran Thi B", "b@example.com", "0900000002", "VIP"});

    std::vector<PhieuMuon> phieu;
    phieu.push_back(PhieuMuon{"PM001", "079000000001", "9780000000001", "2026-11-01", "2026-11-10", "", false, 0.0});
    phieu.push_back(PhieuMuon{"PM002", "079000000001", "9780000000002", "2026-11-02", "2026-11-11", "2026-11-09", true, 0.0});
    phieu.push_back(PhieuMuon{"PM003", "079000000002", "9780000000004", "2026-12-01", "2026-12-10", "", false, 0.0});

    const BaoCaoThongKe bc = tongHopThongKe(phieu, sach, docGia);
    assert(timSoLuot(bc.luotTheoThang, "2026-11") == 2);
    assert(timSoLuot(bc.luotTheoThang, "2026-12") == 1);
    assert(timSoLuot(bc.luotTheoTheLoai, "Lap trinh") == 2);
    assert(timSoLuot(bc.luotTheoTheLoai, "Toan hoc") == 1);
    assert(timSoLuot(bc.luotTheoDocGia, "079000000001") == 2);
    assert(timSoLuot(bc.luotTheoISBN, "9780000000001") == 1);

    std::cout << "[PASS] Tuan 7: do thi danh sach ke, BFS/DFS, thong ke thang/the loai/doc gia va du lieu Top 10.\n";
    return 0;
}
