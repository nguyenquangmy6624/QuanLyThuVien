#include "menu_muontra.h"
#include "nghiepvu_muontra.h"
#include "luutru.h"
#include "mang_dong.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace {
// Ham phu: Lay thoi diem hien tai de ghi vao lich su giao dich.
string layThoiGianHienTai() {
    const time_t hienTai = time(NULL);
    const tm* local = localtime(&hienTai);
    if (local == NULL) return "khong-ro-thoi-gian";
    ostringstream out;
    out << local->tm_year + 1900 << '-'
        << setw(2) << setfill('0') << local->tm_mon + 1 << '-'
        << setw(2) << setfill('0') << local->tm_mday << ' '
        << setw(2) << setfill('0') << local->tm_hour << ':'
        << setw(2) << setfill('0') << local->tm_min << ':'
        << setw(2) << setfill('0') << local->tm_sec;
    return out.str();
}

// Ham phu: Tao ma giao dich tu ma phieu va loai giao dich.
string taoMaGiaoDich(const string& maPhieu, const string& loai) {
    static unsigned long boDem = 0;
    ostringstream out;
    out << "GD-" << loai << '-' << maPhieu << '-' << ++boDem;
    return out.str();
}

// Chuc nang: Nap sach tu file vao AVL de kiem tra ISBN va cap nhat ton kho.
bool napCaySach(CayAVL& cay, string& loi) {
    vector<Sach> sach;
    if (!docDanhSachSach(sach, loi)) return false;
    for (vector<Sach>::const_iterator it = sach.begin(); it != sach.end(); ++it) {
        if (!cay.them(*it)) { loi = "ISBN trung lap trong data/sach.dat: " + it->isbn; return false; }
    }
    return true;
}

// Chuc nang: Nap doc gia tu file vao Hash Table de kiem tra CMND/CCCD.
bool napBangDocGia(BangBamDocGia& bang, string& loi) {
    vector<DocGia> docGia;
    if (!docDanhSachDocGia(docGia, loi)) return false;
    for (vector<DocGia>::const_iterator it = docGia.begin(); it != docGia.end(); ++it) {
        if (!bang.them(*it)) { loi = "CMND/CCCD trung lap trong data/docgia.dat: " + it->cmndCccd; return false; }
    }
    return true;
}

// Chuc nang: Nap danh sach phieu vao LinkedList va lich su vao Dynamic Array.
bool napPhieuVaLichSu(DanhSachPhieuMuon& danhSach, MangDong& lichSu, string& loi) {
    vector<PhieuMuon> phieu;
    ifstream tepPhieu("data/phieumuon.dat", ios::binary);
    if (!tepPhieu.good()) {
        if (!ghiDanhSachPhieuMuon(phieu, loi)) return false;
    } else if (!docDanhSachPhieuMuon(phieu, loi)) {
        return false;
    }
    danhSach.napTuVector(phieu);

    vector<GiaoDich> giaoDich;
    ifstream tepLichSu("data/lichsugiaodich.dat", ios::binary);
    if (!tepLichSu.good()) {
        if (!ghiLichSuGiaoDich(giaoDich, loi)) return false;
    } else if (!docLichSuGiaoDich(giaoDich, loi)) {
        return false;
    }
    for (vector<GiaoDich>::const_iterator it = giaoDich.begin(); it != giaoDich.end(); ++it)
        lichSu.themCuoi(*it);
    loi.clear();
    return true;
}

bool luuToanBo(const CayAVL& caySach, const DanhSachPhieuMuon& danhSach,
               const MangDong& lichSu, string& loi) {
    vector<Sach> sach;
    vector<PhieuMuon> phieu;
    vector<GiaoDich> giaoDich;
    caySach.duyetTangDan(sach);
    danhSach.toVector(phieu);
    for (int i = 0; i < lichSu.kichThuoc(); ++i) giaoDich.push_back(lichSu[i]);

    if (!ghiDanhSachSach(sach, loi)) return false;
    if (!ghiDanhSachPhieuMuon(phieu, loi)) return false;
    if (!ghiLichSuGiaoDich(giaoDich, loi)) return false;
    return true;
}

void ghiGiaoDich(MangDong& lichSu, const string& loai,
                 const string& maPhieu, const string& ghiChu) {
    GiaoDich gd;
    gd.maGiaoDich = taoMaGiaoDich(maPhieu, loai);
    gd.loaiGiaoDich = loai;
    gd.doiTuong = maPhieu;
    gd.thoiGian = layThoiGianHienTai();
    gd.ghiChu = ghiChu;
    lichSu.themCuoi(gd);
}

void inPhieu(const PhieuMuon& p) {
    cout << "Ma phieu: " << p.maPhieu << " | CMND/CCCD: " << p.cmndCccd
         << " | ISBN: " << p.isbn << "\n"
         << "Ngay muon: " << p.ngayMuon << " | Hen tra: " << p.ngayHenTra
         << " | Ngay tra: " << (p.ngayTra.empty() ? "Chua tra" : p.ngayTra)
         << " | Trang thai: " << (p.daTra ? "Da tra" : "Dang muon")
         << " | Tien phat: " << fixed << setprecision(0) << p.tienPhat << " VND\n";
}

// Chuc nang: Duyet va hien thi tat ca phieu muon hien co.
void hienThiDanhSach(const DanhSachPhieuMuon& danhSach) {
    vector<PhieuMuon> phieu;
    danhSach.toVector(phieu);
    cout << "\nDANH SACH PHIEU MUON\n";
    if (phieu.empty()) { cout << "Chua co phieu muon nao.\n"; return; }
    for (vector<PhieuMuon>::const_iterator it = phieu.begin(); it != phieu.end(); ++it) {
        inPhieu(*it);
        cout << string(72, '-') << "\n";
    }
    cout << "Tong so phieu: " << phieu.size() << "\n";
}
}

// Chuc nang: Dieu khien cac chuc nang lap phieu, tra sach, xem phieu va luu lich su.
void menuMuonTra() {
    CayAVL caySach;
    BangBamDocGia bangDocGia;
    DanhSachPhieuMuon danhSachPhieu;
    MangDong lichSu;
    string loi;

    if (!napCaySach(caySach, loi)) { cout << "Loi nap sach: " << loi << "\n"; return; }
    if (!napBangDocGia(bangDocGia, loi)) { cout << "Loi nap doc gia: " << loi << "\n"; return; }
    if (!napPhieuVaLichSu(danhSachPhieu, lichSu, loi)) { cout << "Loi nap phieu/lich su: " << loi << "\n"; return; }

    bool tiepTuc = true;
    while (tiepTuc) {
        cout << "\n========== MUON - TRA SACH (TUAN 6) ==========\n"
             << "1. Lap phieu muon sach\n"
             << "2. Tra sach va tinh tien phat\n"
             << "3. Xem danh sach phieu muon\n"
             << "4. Tim phieu theo ma phieu\n"
             << "5. Xem lich su giao dich\n"
             << "0. Quay lai\nChon: ";
        string chon;
        getline(cin, chon);

        if (chon == "1") {
            PhieuMuon p;
            cout << "Ma phieu: "; getline(cin, p.maPhieu);
            cout << "CMND/CCCD doc gia: "; getline(cin, p.cmndCccd);
            cout << "ISBN sach: "; getline(cin, p.isbn);
            cout << "Ngay muon (YYYY-MM-DD): "; getline(cin, p.ngayMuon);
            cout << "Ngay hen tra (YYYY-MM-DD): "; getline(cin, p.ngayHenTra);
            p.ngayTra.clear(); p.daTra = false; p.tienPhat = 0.0;

            if (!NghiepVuMuonTra::lapPhieuMuon(p, caySach, bangDocGia, danhSachPhieu, loi)) {
                cout << "Khong lap duoc phieu: " << loi << "\n";
                continue;
            }
            ghiGiaoDich(lichSu, "MUON_SACH", p.maPhieu, "Lap phieu muon ISBN=" + p.isbn + " cho doc gia=" + p.cmndCccd);
            if (!luuToanBo(caySach, danhSachPhieu, lichSu, loi))
                cout << "Canh bao: thao tac da cap nhat trong phien nhung luu file that bai: " << loi << "\n";
            else {
                string loiLog;
                ghiNhatKy("MUON_SACH maPhieu=" + p.maPhieu + " ISBN=" + p.isbn + " docGia=" + p.cmndCccd, loiLog);
                cout << "Lap phieu muon thanh cong. Da tru 1 cuon sach kho va luu file.\n";
            }
        } else if (chon == "2") {
            string maPhieu, ngayTra;
            cout << "Ma phieu can tra: "; getline(cin, maPhieu);
            cout << "Ngay tra (YYYY-MM-DD): "; getline(cin, ngayTra);
            double tienPhat = 0.0;
            if (!NghiepVuMuonTra::traSach(maPhieu, ngayTra, caySach, danhSachPhieu, tienPhat, loi)) {
                cout << "Tra sach that bai: " << loi << "\n";
                continue;
            }
            ghiGiaoDich(lichSu, "TRA_SACH", maPhieu, "Ngay tra=" + ngayTra + "; tien phat=" + to_string(static_cast<long long>(tienPhat)) + " VND");
            if (!luuToanBo(caySach, danhSachPhieu, lichSu, loi))
                cout << "Canh bao: thao tac da cap nhat trong phien nhung luu file that bai: " << loi << "\n";
            else {
                string loiLog;
                ghiNhatKy("TRA_SACH maPhieu=" + maPhieu + " ngayTra=" + ngayTra, loiLog);
                cout << "Tra sach thanh cong. So ngay qua han: "
                     << NghiepVuMuonTra::tinhSoNgayQuaHan(
                            danhSachPhieu.timKiem(maPhieu)->ngayHenTra, ngayTra)
                     << ". Tien phat: " << fixed << setprecision(0) << tienPhat << " VND.\n";
                cout << "Da cong lai 1 cuon vao kho va luu file.\n";
            }
        } else if (chon == "3") {
            hienThiDanhSach(danhSachPhieu);
        } else if (chon == "4") {
            string ma;
            cout << "Nhap ma phieu: "; getline(cin, ma);
            const PhieuMuon* p = danhSachPhieu.timKiem(ma);
            if (p == NULL) cout << "Khong tim thay phieu.\n";
            else inPhieu(*p);
        } else if (chon == "5") {
            if (lichSu.rong()) cout << "Chua co giao dich.\n";
            for (int i = 0; i < lichSu.kichThuoc(); ++i) {
                const GiaoDich& gd = lichSu[i];
                cout << i + 1 << ". " << gd.maGiaoDich << " | " << gd.loaiGiaoDich
                     << " | " << gd.doiTuong << " | " << gd.thoiGian
                     << " | " << gd.ghiChu << "\n";
            }
        } else if (chon == "0") {
            tiepTuc = false;
        } else {
            cout << "Lua chon khong hop le.\n";
        }
    }
}
