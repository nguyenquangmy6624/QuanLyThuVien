#include "xuatcsv.h"
#include "luutru.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Chuc nang: Xu ly dau phay va dau ngoac kep de mot truong duoc ghi dung dinh dang CSV.
string chuanHoaTruongCSV(const string& giaTri) {
    bool canQuote = giaTri.find_first_of(",\"\r\n") != string::npos;
    if (!canQuote) return giaTri;
    string result = "\"";
    for (string::const_iterator it = giaTri.begin(); it != giaTri.end(); ++it) {
        if (*it == '"') result += "\"\"";
        else result += *it;
    }
    result += '"';
    return result;
}

namespace {
void ghiBOMUTF8(ofstream& out) {
    const unsigned char bom[] = {0xEF, 0xBB, 0xBF};
    out.write(reinterpret_cast<const char*>(bom), sizeof(bom));
}

bool moTepCSV(const string& path, ofstream& out, string& loi) {
    out.open(path.c_str(), ios::binary | ios::trunc);
    if (!out) { loi = "Khong tao duoc tep " + path + ". Hay kiem tra thu muc va quyen ghi."; return false; }
    ghiBOMUTF8(out); // Giup Excel tren Windows nhan dien UTF-8 va tieng Viet.
    loi.clear();
    return true;
}
}

// Chuc nang: Doc danh sach sach va xuat thanh tep CSV ma Excel co the doc duoc.
bool xuatSachCSV(const string& duongDan, string& loi) {
    vector<Sach> sach;
    if (!docDanhSachSach(sach, loi)) return false;
    ofstream out;
    if (!moTepCSV(duongDan, out, loi)) return false;
    out << "ISBN,TenSach,TacGia,TheLoai,NamXuatBan,SoLuongTong,SoLuongCon\r\n";
    for (vector<Sach>::const_iterator it = sach.begin(); it != sach.end(); ++it) {
        out << chuanHoaTruongCSV(it->isbn) << ',' << chuanHoaTruongCSV(it->tenSach) << ','
            << chuanHoaTruongCSV(it->tacGia) << ',' << chuanHoaTruongCSV(it->theLoai) << ','
            << it->namXuatBan << ',' << it->soLuongTong << ',' << it->soLuongCon << "\r\n";
    }
    if (!out) { loi = "Loi khi ghi tep CSV sach."; return false; }
    loi.clear(); return true;
}

// Chuc nang: Doc danh sach doc gia va xuat thanh tep CSV.
bool xuatDocGiaCSV(const string& duongDan, string& loi) {
    vector<DocGia> docGia;
    if (!docDanhSachDocGia(docGia, loi)) return false;
    ofstream out;
    if (!moTepCSV(duongDan, out, loi)) return false;
    out << "CMND_CCCD,HoTen,Email,SoDienThoai,LoaiThe\r\n";
    for (vector<DocGia>::const_iterator it = docGia.begin(); it != docGia.end(); ++it) {
        out << chuanHoaTruongCSV(it->cmndCccd) << ',' << chuanHoaTruongCSV(it->hoTen) << ','
            << chuanHoaTruongCSV(it->email) << ',' << chuanHoaTruongCSV(it->soDienThoai) << ','
            << chuanHoaTruongCSV(it->loaiThe) << "\r\n";
    }
    if (!out) { loi = "Loi khi ghi tep CSV doc gia."; return false; }
    loi.clear(); return true;
}

// Chuc nang: Hien thi menu cho phep xuat sach, doc gia hoac ca hai danh sach ra CSV.
void menuXuatCSV() {
    cout << "\n========== XUAT DU LIEU CSV ==========\n";
    cout << "1. Xuat danh muc sach -> data/xuat_sach.csv\n";
    cout << "2. Xuat danh sach doc gia -> data/xuat_docgia.csv\n";
    cout << "3. Xuat ca hai tep CSV\n";
    cout << "0. Quay lai\n";
    cout << "Chon: ";
    string choice;
    getline(cin, choice);
    string loi;
    bool ok = true;
    if (choice == "1" || choice == "3") {
        ok = xuatSachCSV("data/xuat_sach.csv", loi);
        if (ok) cout << "Da xuat: data/xuat_sach.csv\n";
        else cout << "Xuat sach that bai: " << loi << "\n";
    }
    if (ok && (choice == "2" || choice == "3")) {
        ok = xuatDocGiaCSV("data/xuat_docgia.csv", loi);
        if (ok) cout << "Da xuat: data/xuat_docgia.csv\n";
        else cout << "Xuat doc gia that bai: " << loi << "\n";
    }
    if (choice != "0" && choice != "1" && choice != "2" && choice != "3") {
        cout << "Lua chon khong hop le.\n";
    }
}
