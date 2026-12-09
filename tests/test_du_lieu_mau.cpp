#include "luutru.h"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    vector<Sach> sach;
    vector<DocGia> docGia;
    vector<PhieuMuon> phieu;
    vector<GiaoDich> giaoDich;
    string loi;

    if (!docDanhSachSach(sach, loi)) {
        cerr << "FAIL: khong doc duoc sach.dat: " << loi << "\n";
        return 1;
    }
    if (!docDanhSachDocGia(docGia, loi)) {
        cerr << "FAIL: khong doc duoc docgia.dat: " << loi << "\n";
        return 1;
    }
    if (!docDanhSachPhieuMuon(phieu, loi)) {
        cerr << "FAIL: khong doc duoc phieumuon.dat: " << loi << "\n";
        return 1;
    }
    if (!docLichSuGiaoDich(giaoDich, loi)) {
        cerr << "FAIL: khong doc duoc lichsugiaodich.dat: " << loi << "\n";
        return 1;
    }

    if (sach.size() < 50 || docGia.size() < 20 || phieu.size() < 30) {
        cerr << "FAIL: so luong ban ghi mau khong dat yeu cau.\n";
        return 1;
    }

    int dangMuon = 0;
    int daTra = 0;
    for (size_t i = 0; i < phieu.size(); ++i) {
        bool coSach = false;
        bool coDocGia = false;
        for (size_t j = 0; j < sach.size(); ++j)
            if (sach[j].isbn == phieu[i].isbn) coSach = true;
        for (size_t j = 0; j < docGia.size(); ++j)
            if (docGia[j].cmndCccd == phieu[i].cmndCccd) coDocGia = true;

        if (!coSach || !coDocGia) {
            cerr << "FAIL: phieu muon co ISBN hoac CMND/CCCD khong ton tai.\n";
            return 1;
        }
        if (phieu[i].daTra) ++daTra;
        else ++dangMuon;
    }

    // Kiem tra so luong con = so luong tong - so phieu dang muon cua tung ISBN.
    for (size_t i = 0; i < sach.size(); ++i) {
        int dangMuonTheoSach = 0;
        for (size_t j = 0; j < phieu.size(); ++j)
            if (!phieu[j].daTra && phieu[j].isbn == sach[i].isbn) ++dangMuonTheoSach;
        if (sach[i].soLuongCon != sach[i].soLuongTong - dangMuonTheoSach) {
            cerr << "FAIL: ton kho khong khop voi phieu dang muon, ISBN=" << sach[i].isbn << "\n";
            return 1;
        }
    }

    // Kiem tra moi doc gia khong vuot qua 3 phieu dang muon.
    for (size_t i = 0; i < docGia.size(); ++i) {
        int soPhieuDangMuon = 0;
        for (size_t j = 0; j < phieu.size(); ++j)
            if (!phieu[j].daTra && phieu[j].cmndCccd == docGia[i].cmndCccd) ++soPhieuDangMuon;
        if (soPhieuDangMuon > 3) {
            cerr << "FAIL: doc gia vuot gioi han phieu dang muon.\n";
            return 1;
        }
    }

    if (giaoDich.size() < phieu.size()) {
        cerr << "FAIL: lich su giao dich it hon so phieu muon.\n";
        return 1;
    }

    cout << "PASS: du lieu mau doc duoc va hop le.\n";
    cout << "Sach: " << sach.size()
         << " | Doc gia: " << docGia.size()
         << " | Phieu muon: " << phieu.size()
         << " (da tra: " << daTra << ", dang muon: " << dangMuon << ")"
         << " | Giao dich: " << giaoDich.size() << "\n";
    return 0;
}
