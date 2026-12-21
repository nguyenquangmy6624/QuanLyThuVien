#include "thongke.h"
#include "luutru.h"

#include <fstream>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

// Tim vi tri cua mot khoa trong danh sach thong ke.
int timViTriThongKe(const vector<DongThongKe>& danhSach, const string& khoa) {
    for (int i = 0; i < (int)danhSach.size(); i++) {
        if (danhSach[i].khoa == khoa) return i;
    }
    return -1;
}

// Neu khoa da co thi tang so luot, neu chua co thi them dong moi.
void tangLuot(vector<DongThongKe>& danhSach, const string& khoa) {
    int viTri = timViTriThongKe(danhSach, khoa);

    if (viTri == -1) {
        DongThongKe dong;
        dong.khoa = khoa;
        dong.soLuot = 1;
        danhSach.push_back(dong);
    } else {
        danhSach[viTri].soLuot++;
    }
}

// Ham phu: Tim the loai cua sach theo ISBN de gom nhom thong ke.
string timTheLoai(const vector<Sach>& sach, const string& isbn) {
    for (int i = 0; i < (int)sach.size(); i++) {
        if (sach[i].isbn == isbn) return sach[i].theLoai;
    }
    return "Khong ro the loai";
}

// Ham phu: Tim ten sach theo ISBN de hien thi bao cao de doc.
string timTenSach(const vector<Sach>& sach, const string& isbn) {
    for (int i = 0; i < (int)sach.size(); i++) {
        if (sach[i].isbn == isbn) return sach[i].tenSach;
    }
    return "Khong tim thay sach";
}

// Ham phu: Tim ten doc gia theo CMND/CCCD de hien thi Top 10.
string timTenDocGia(const vector<DocGia>& docGia, const string& cmnd) {
    for (int i = 0; i < (int)docGia.size(); i++) {
        if (docGia[i].cmndCccd == cmnd) return docGia[i].hoTen;
    }
    return "Khong tim thay doc gia";
}

// Sap xep so luot giam dan bang sap xep noi bot.
// Cach nay de hoc va phu hop voi danh sach thong ke nho cua do an.
void sapXepGiamDan(vector<DongThongKe>& danhSach) {
    for (int i = 0; i < (int)danhSach.size() - 1; i++) {
        for (int j = i + 1; j < (int)danhSach.size(); j++) {
            if (danhSach[j].soLuot > danhSach[i].soLuot) {
                DongThongKe tam = danhSach[i];
                danhSach[i] = danhSach[j];
                danhSach[j] = tam;
            }
        }
    }
}

// Chuc nang: Tong hop luot muon theo thang, the loai, doc gia va ISBN tu danh sach phieu.
BaoCaoThongKe tongHopThongKe(const vector<PhieuMuon>& phieu,
                             const vector<Sach>& sach,
                             const vector<DocGia>& docGia) {
    BaoCaoThongKe baoCao;
    (void)docGia; // Thong ke chi can CMND/CCCD; ten doc gia duoc tra cuu khi in bao cao.

    for (int i = 0; i < (int)phieu.size(); i++) {
        string thang = "Khong ro thang";
        if (phieu[i].ngayMuon.size() >= 7 && phieu[i].ngayMuon[4] == '-') {
            thang = phieu[i].ngayMuon.substr(0, 7);
        }

        string theLoai = timTheLoai(sach, phieu[i].isbn);

        tangLuot(baoCao.luotTheoThang, thang);
        tangLuot(baoCao.luotTheoTheLoai, theLoai);
        tangLuot(baoCao.luotTheoDocGia, phieu[i].cmndCccd);
        tangLuot(baoCao.luotTheoISBN, phieu[i].isbn);
    }

    return baoCao;
}

bool napDuLieuThongKe(vector<PhieuMuon>& phieu, vector<Sach>& sach,
                      vector<DocGia>& docGia, string& loi) {
    ifstream tepPhieu("data/phieumuon.dat", ios::binary);

    if (!tepPhieu.good()) {
        phieu.clear();
        if (!ghiDanhSachPhieuMuon(phieu, loi)) return false;
    } else {
        if (!docDanhSachPhieuMuon(phieu, loi)) return false;
    }

    if (!docDanhSachSach(sach, loi)) return false;
    if (!docDanhSachDocGia(docGia, loi)) return false;
    return true;
}

// Ham phu: In cac dong thong ke da duoc tong hop.
void inDanhSachThongKe(const vector<DongThongKe>& danhSach) {
    if (danhSach.empty()) {
        cout << "Chua co du lieu thong ke.\n";
        return;
    }
    for (int i = 0; i < (int)danhSach.size(); i++) {
        cout << danhSach[i].khoa << ": " << danhSach[i].soLuot << " luot\n";
    }
}

// Ham phu: Hien thi toi da 10 sach co luot muon cao nhat.
void inTopSach(const vector<DongThongKe>& danhSach, const vector<Sach>& sach) {
    vector<DongThongKe> tam = danhSach;
    sapXepGiamDan(tam);

    cout << "\nTOP 10 SACH DUOC MUON NHIEU NHAT\n";
    for (int i = 0; i < (int)tam.size() && i < 10; i++) {
        cout << i + 1 << ". " << timTenSach(sach, tam[i].khoa)
             << " | ISBN: " << tam[i].khoa
             << " | " << tam[i].soLuot << " luot\n";
    }
}

// Ham phu: Hien thi toi da 10 doc gia co luot muon cao nhat.
void inTopDocGia(const vector<DongThongKe>& danhSach, const vector<DocGia>& docGia) {
    vector<DongThongKe> tam = danhSach;
    sapXepGiamDan(tam);

    cout << "\nTOP 10 DOC GIA MUON NHIEU NHAT\n";
    for (int i = 0; i < (int)tam.size() && i < 10; i++) {
        cout << i + 1 << ". " << timTenDocGia(docGia, tam[i].khoa)
             << " | CMND/CCCD: " << tam[i].khoa
             << " | " << tam[i].soLuot << " luot\n";
    }
}

void xuatBaoCao(const BaoCaoThongKe& bc, const vector<Sach>& sach,
                const vector<DocGia>& docGia) {
    ofstream tep("data/baocao_thongke.txt");
    if (!tep) {
        cout << "Khong tao duoc file bao cao.\n";
        return;
    }

    tep << "BAO CAO THONG KE THU VIEN\n";
    tep << "=========================\n\n";
    tep << "LUOT MUON THEO THANG\n";
    for (int i = 0; i < (int)bc.luotTheoThang.size(); i++)
        tep << bc.luotTheoThang[i].khoa << ": " << bc.luotTheoThang[i].soLuot << " luot\n";

    tep << "\nLUOT MUON THEO THE LOAI\n";
    for (int i = 0; i < (int)bc.luotTheoTheLoai.size(); i++)
        tep << bc.luotTheoTheLoai[i].khoa << ": " << bc.luotTheoTheLoai[i].soLuot << " luot\n";

    tep << "\nLUOT MUON THEO DOC GIA\n";
    for (int i = 0; i < (int)bc.luotTheoDocGia.size(); i++)
        tep << timTenDocGia(docGia, bc.luotTheoDocGia[i].khoa) << " ("
            << bc.luotTheoDocGia[i].khoa << "): " << bc.luotTheoDocGia[i].soLuot << " luot\n";

    vector<DongThongKe> topSach = bc.luotTheoISBN;
    sapXepGiamDan(topSach);
    tep << "\nTOP 10 SACH DUOC MUON NHIEU NHAT\n";
    for (int i = 0; i < (int)topSach.size() && i < 10; i++)
        tep << i + 1 << ". " << timTenSach(sach, topSach[i].khoa)
            << " (" << topSach[i].khoa << "): " << topSach[i].soLuot << " luot\n";

    vector<DongThongKe> topDocGia = bc.luotTheoDocGia;
    sapXepGiamDan(topDocGia);
    tep << "\nTOP 10 DOC GIA MUON NHIEU NHAT\n";
    for (int i = 0; i < (int)topDocGia.size() && i < 10; i++)
        tep << i + 1 << ". " << timTenDocGia(docGia, topDocGia[i].khoa)
            << " (" << topDocGia[i].khoa << "): " << topDocGia[i].soLuot << " luot\n";

    cout << "Da xuat bao cao: data/baocao_thongke.txt\n";
}

// Chuc nang: Hien thi cac bao cao, Top 10 va xuat ket qua thong ke ra tep TXT.
void menuThongKeBaoCao() {
    vector<PhieuMuon> phieu;
    vector<Sach> sach;
    vector<DocGia> docGia;
    string loi;

    if (!napDuLieuThongKe(phieu, sach, docGia, loi)) {
        cout << "Khong nap duoc du lieu thong ke: " << loi << "\n";
        return;
    }

    BaoCaoThongKe baoCao = tongHopThongKe(phieu, sach, docGia);
    bool tiepTuc = true;

    while (tiepTuc) {
        cout << "\n========== THONG KE - BAO CAO (TUAN 7) ==========\n";
        cout << "Tong so phieu/luot muon: " << phieu.size() << "\n";
        cout << "1. Luot muon theo thang\n";
        cout << "2. Luot muon theo the loai\n";
        cout << "3. Luot muon theo doc gia\n";
        cout << "4. Top 10 sach duoc muon nhieu nhat\n";
        cout << "5. Top 10 doc gia muon nhieu nhat\n";
        cout << "6. Xuat bao cao ra file TXT\n";
        cout << "0. Quay lai\nChon: ";

        string chon;
        getline(cin, chon);

        if (chon == "1") {
            cout << "\nLUOT MUON THEO THANG\n";
            inDanhSachThongKe(baoCao.luotTheoThang);
        } else if (chon == "2") {
            cout << "\nLUOT MUON THEO THE LOAI\n";
            inDanhSachThongKe(baoCao.luotTheoTheLoai);
        } else if (chon == "3") {
            cout << "\nLUOT MUON THEO DOC GIA\n";
            for (int i = 0; i < (int)baoCao.luotTheoDocGia.size(); i++) {
                cout << timTenDocGia(docGia, baoCao.luotTheoDocGia[i].khoa)
                     << " (" << baoCao.luotTheoDocGia[i].khoa << "): "
                     << baoCao.luotTheoDocGia[i].soLuot << " luot\n";
            }
        } else if (chon == "4") {
            inTopSach(baoCao.luotTheoISBN, sach);
        } else if (chon == "5") {
            inTopDocGia(baoCao.luotTheoDocGia, docGia);
        } else if (chon == "6") {
            xuatBaoCao(baoCao, sach, docGia);
        } else if (chon == "0") {
            tiepTuc = false;
        } else {
            cout << "Lua chon khong hop le.\n";
        }
    }
}
