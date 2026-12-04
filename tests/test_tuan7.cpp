#include "dothi_sach.h"
#include "thongke.h"

#include <cassert>
#include <iostream>
#include <vector>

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
    assert(bc.luotTheoThang.find("2026-11") != bc.luotTheoThang.end() && bc.luotTheoThang.find("2026-11")->second == 2);
    assert(bc.luotTheoThang.find("2026-12") != bc.luotTheoThang.end() && bc.luotTheoThang.find("2026-12")->second == 1);
    assert(bc.luotTheoTheLoai.find("Lap trinh") != bc.luotTheoTheLoai.end() && bc.luotTheoTheLoai.find("Lap trinh")->second == 2);
    assert(bc.luotTheoTheLoai.find("Toan hoc") != bc.luotTheoTheLoai.end() && bc.luotTheoTheLoai.find("Toan hoc")->second == 1);
    assert(bc.luotTheoDocGia.find("079000000001") != bc.luotTheoDocGia.end() && bc.luotTheoDocGia.find("079000000001")->second == 2);
    assert(bc.luotTheoISBN.find("9780000000001") != bc.luotTheoISBN.end() && bc.luotTheoISBN.find("9780000000001")->second == 1);

    std::cout << "[PASS] Tuan 7: do thi danh sach ke, BFS/DFS, thong ke thang/the loai/doc gia va du lieu Top 10.\n";
    return 0;
}
