#include "thongke.h"
#include "luutru.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

BaoCaoThongKe tongHopThongKe(const vector<PhieuMuon>& phieu,
                             const vector<Sach>& sach,
                             const vector<DocGia>& docGia) {
    BaoCaoThongKe baoCao;
    map<string, string> theLoaiTheoISBN;
    map<string, string> tenSachTheoISBN;
    map<string, string> tenDocGiaTheoCMND;

    for (vector<Sach>::const_iterator it = sach.begin(); it != sach.end(); ++it) {
        theLoaiTheoISBN[it->isbn] = it->theLoai;
        tenSachTheoISBN[it->isbn] = it->tenSach;
    }
    for (vector<DocGia>::const_iterator it = docGia.begin(); it != docGia.end(); ++it)
        tenDocGiaTheoCMND[it->cmndCccd] = it->hoTen;

    for (vector<PhieuMuon>::const_iterator it = phieu.begin(); it != phieu.end(); ++it) {
        if (it->ngayMuon.size() >= 7 && it->ngayMuon[4] == '-')
            ++baoCao.luotTheoThang[it->ngayMuon.substr(0, 7)];
        else
            ++baoCao.luotTheoThang["Khong ro thang"];

        map<string, string>::const_iterator theLoai = theLoaiTheoISBN.find(it->isbn);
        ++baoCao.luotTheoTheLoai[theLoai == theLoaiTheoISBN.end() ? "Khong ro the loai" : theLoai->second];
        ++baoCao.luotTheoDocGia[it->cmndCccd];
        ++baoCao.luotTheoISBN[it->isbn];
    }
    return baoCao;
}

namespace {
bool napDuLieuThongKe(vector<PhieuMuon>& phieu, vector<Sach>& sach,
                      vector<DocGia>& docGia, string& loi) {
    std::ifstream tepPhieu("data/phieumuon.dat", std::ios::binary);
    if (!tepPhieu.good()) {
        phieu.clear();
        if (!ghiDanhSachPhieuMuon(phieu, loi)) return false;
    } else if (!docDanhSachPhieuMuon(phieu, loi)) {
        return false;
    }
    if (!docDanhSachSach(sach, loi)) return false;
    if (!docDanhSachDocGia(docGia, loi)) return false;
    return true;
}

template <typename MapType>
vector< pair<string, int> > sapXepGiamDan(const MapType& duLieu) {
    vector< pair<string, int> > ketQua(duLieu.begin(), duLieu.end());
    sort(ketQua.begin(), ketQua.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    return ketQua;
}

string tenSach(const vector<Sach>& sach, const string& isbn) {
    for (vector<Sach>::const_iterator it = sach.begin(); it != sach.end(); ++it)
        if (it->isbn == isbn) return it->tenSach;
    return "Khong tim thay sach";
}

string tenDocGia(const vector<DocGia>& docGia, const string& cmnd) {
    for (vector<DocGia>::const_iterator it = docGia.begin(); it != docGia.end(); ++it)
        if (it->cmndCccd == cmnd) return it->hoTen;
    return "Khong tim thay doc gia";
}

void inBangThongKe(ostream& out, const BaoCaoThongKe& bc,
                   const vector<Sach>& sach, const vector<DocGia>& docGia) {
    out << "BAO CAO THONG KE QUAN LY THU VIEN\n";
    out << "================================\n\n";

    out << "1. LUOT MUON THEO THANG\n";
    for (map<string, int>::const_iterator it = bc.luotTheoThang.begin(); it != bc.luotTheoThang.end(); ++it)
        out << "- " << it->first << ": " << it->second << " luot\n";

    out << "\n2. LUOT MUON THEO THE LOAI\n";
    for (map<string, int>::const_iterator it = bc.luotTheoTheLoai.begin(); it != bc.luotTheoTheLoai.end(); ++it)
        out << "- " << it->first << ": " << it->second << " luot\n";

    out << "\n3. LUOT MUON THEO DOC GIA\n";
    for (map<string, int>::const_iterator it = bc.luotTheoDocGia.begin(); it != bc.luotTheoDocGia.end(); ++it)
        out << "- " << tenDocGia(docGia, it->first) << " (" << it->first << "): " << it->second << " luot\n";

    out << "\n4. TOP 10 SACH DUOC MUON NHIEU NHAT\n";
    const vector< pair<string, int> > topSach = sapXepGiamDan(bc.luotTheoISBN);
    for (size_t i = 0; i < topSach.size() && i < 10; ++i)
        out << i + 1 << ". " << tenSach(sach, topSach[i].first) << " (" << topSach[i].first << "): " << topSach[i].second << " luot\n";

    out << "\n5. TOP 10 DOC GIA MUON NHIEU NHAT\n";
    const vector< pair<string, int> > topDocGia = sapXepGiamDan(bc.luotTheoDocGia);
    for (size_t i = 0; i < topDocGia.size() && i < 10; ++i)
        out << i + 1 << ". " << tenDocGia(docGia, topDocGia[i].first) << " (" << topDocGia[i].first << "): " << topDocGia[i].second << " luot\n";
}
}

void menuThongKeBaoCao() {
    vector<PhieuMuon> phieu;
    vector<Sach> sach;
    vector<DocGia> docGia;
    string loi;
    if (!napDuLieuThongKe(phieu, sach, docGia, loi)) {
        cout << "Khong nap duoc du lieu thong ke: " << loi << "\n";
        cout << "Hay tao/lap phieu muon truoc khi thong ke.\n";
        return;
    }
    const BaoCaoThongKe bc = tongHopThongKe(phieu, sach, docGia);
    bool tiepTuc = true;
    while (tiepTuc) {
        cout << "\n========== THONG KE - BAO CAO (TUAN 7) ==========\n"
             << "Tong so phieu/luot muon: " << phieu.size() << "\n"
             << "1. Luot muon theo thang\n"
             << "2. Luot muon theo the loai\n"
             << "3. Luot muon theo doc gia\n"
             << "4. Top 10 sach duoc muon nhieu nhat\n"
             << "5. Top 10 doc gia muon nhieu nhat\n"
             << "6. Xuat toan bo bao cao ra data/baocao_thongke.txt\n"
             << "0. Quay lai\nChon: ";
        string chon;
        getline(cin, chon);
        if (chon == "1") {
            cout << "\nLUOT MUON THEO THANG\n";
            for (map<string, int>::const_iterator it = bc.luotTheoThang.begin(); it != bc.luotTheoThang.end(); ++it)
                cout << it->first << ": " << it->second << " luot\n";
        } else if (chon == "2") {
            cout << "\nLUOT MUON THEO THE LOAI\n";
            for (map<string, int>::const_iterator it = bc.luotTheoTheLoai.begin(); it != bc.luotTheoTheLoai.end(); ++it)
                cout << it->first << ": " << it->second << " luot\n";
        } else if (chon == "3") {
            cout << "\nLUOT MUON THEO DOC GIA\n";
            for (map<string, int>::const_iterator it = bc.luotTheoDocGia.begin(); it != bc.luotTheoDocGia.end(); ++it)
                cout << tenDocGia(docGia, it->first) << " (" << it->first << "): " << it->second << " luot\n";
        } else if (chon == "4") {
            cout << "\nTOP 10 SACH DUOC MUON NHIEU NHAT\n";
            const vector< pair<string, int> > top = sapXepGiamDan(bc.luotTheoISBN);
            for (size_t i = 0; i < top.size() && i < 10; ++i)
                cout << i + 1 << ". " << tenSach(sach, top[i].first) << " | ISBN " << top[i].first << " | " << top[i].second << " luot\n";
        } else if (chon == "5") {
            cout << "\nTOP 10 DOC GIA MUON NHIEU NHAT\n";
            const vector< pair<string, int> > top = sapXepGiamDan(bc.luotTheoDocGia);
            for (size_t i = 0; i < top.size() && i < 10; ++i)
                cout << i + 1 << ". " << tenDocGia(docGia, top[i].first) << " | CMND/CCCD " << top[i].first << " | " << top[i].second << " luot\n";
        } else if (chon == "6") {
            ofstream out("data/baocao_thongke.txt", ios::out | ios::trunc);
            if (!out) cout << "Khong tao duoc data/baocao_thongke.txt.\n";
            else {
                inBangThongKe(out, bc, sach, docGia);
                if (!out) cout << "Loi khi ghi bao cao thong ke.\n";
                else cout << "Da xuat bao cao: data/baocao_thongke.txt\n";
            }
        } else if (chon == "0") tiepTuc = false;
        else cout << "Lua chon khong hop le.\n";
    }
}
