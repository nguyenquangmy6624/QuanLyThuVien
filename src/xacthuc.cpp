#include "xacthuc.h"

#include <algorithm>
#include <cstdint>
#include <fstream>
#ifdef _WIN32
#include <conio.h>
#endif
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

namespace {
const char* FILE_TAI_KHOAN = "data/taikhoan.dat";
const uint32_t PHIEN_BAN_FILE = 1;
const char MA_FILE[8] = {'Q','L','T','V','U','S','R','1'};

struct BanGhiTaiKhoan {
    string tenDangNhap;
    uint64_t hashMatKhau;
    VaiTro vaiTro;
};

// Chuc nang: Nhap mat khau va an ky tu khi go tren terminal neu moi truong ho tro.
string nhapMatKhauAn() {
    string password;
#ifdef _WIN32
    while (true) {
        int ch = _getch();
        if (ch == '\r' || ch == '\n') break;
        if (ch == 0 || ch == 224) { (void)_getch(); continue; }
        if (ch == 8) {
            if (!password.empty()) {
                password.erase(password.size() - 1);
                cout << "\b \b";
            }
            continue;
        }
        if (ch >= 32 && ch <= 255) {
            password += static_cast<char>(ch);
            cout << '*';
        }
    }
    cout << '\n';
#else
    getline(cin, password);
#endif
    return password;
}

bool ghiChuoi(ostream& out, const string& value) {
    if (value.size() > 1024) return false;
    uint32_t length = static_cast<uint32_t>(value.size());
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out.write(value.data(), static_cast<streamsize>(length));
    return static_cast<bool>(out);
}

bool docChuoi(istream& in, string& value) {
    uint32_t length = 0;
    in.read(reinterpret_cast<char*>(&length), sizeof(length));
    if (!in || length > 1024) return false;
    value.assign(length, '\0');
    if (length > 0) in.read(&value[0], static_cast<streamsize>(length));
    return static_cast<bool>(in);
}

// FNV-1a chi dung cho demo hoc tap; khong phai ham bam mat khau an toan cho san pham that.
uint64_t bamMatKhau(const string& username, const string& password) {
    const string input = "QLTV_DEMO_V1:" + username + ":" + password;
    uint64_t hash = 14695981039346656037ULL;
    for (string::const_iterator it = input.begin(); it != input.end(); ++it) {
        hash ^= static_cast<unsigned char>(*it);
        hash *= 1099511628211ULL;
    }
    return hash;
}

// Ham phu: Ghi danh sach tai khoan vao file nhi phan.
bool ghiDanhSachTaiKhoan(const vector<BanGhiTaiKhoan>& list) {
    ofstream out(FILE_TAI_KHOAN, ios::binary | ios::trunc);
    if (!out) return false;
    out.write(MA_FILE, sizeof(MA_FILE));
    out.write(reinterpret_cast<const char*>(&PHIEN_BAN_FILE), sizeof(PHIEN_BAN_FILE));
    uint32_t count = static_cast<uint32_t>(list.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (vector<BanGhiTaiKhoan>::const_iterator it = list.begin(); it != list.end(); ++it) {
        uint64_t hash = it->hashMatKhau;
        uint8_t role = static_cast<uint8_t>(it->vaiTro);
        if (!ghiChuoi(out, it->tenDangNhap)) return false;
        out.write(reinterpret_cast<const char*>(&hash), sizeof(hash));
        out.write(reinterpret_cast<const char*>(&role), sizeof(role));
        if (!out) return false;
    }
    return true;
}

// Ham phu: Doc danh sach tai khoan tu file nhi phan.
bool docDanhSachTaiKhoan(vector<BanGhiTaiKhoan>& list) {
    ifstream in(FILE_TAI_KHOAN, ios::binary);
    if (!in) return false;
    char magic[8] = {};
    uint32_t version = 0;
    uint32_t count = 0;
    in.read(magic, sizeof(magic));
    in.read(reinterpret_cast<char*>(&version), sizeof(version));
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in || !equal(magic, magic + 8, MA_FILE) || version != PHIEN_BAN_FILE || count > 10000) return false;

    vector<BanGhiTaiKhoan> loaded;
    for (uint32_t i = 0; i < count; ++i) {
        BanGhiTaiKhoan item;
        uint8_t role = 0;
        if (!docChuoi(in, item.tenDangNhap)) return false;
        in.read(reinterpret_cast<char*>(&item.hashMatKhau), sizeof(item.hashMatKhau));
        in.read(reinterpret_cast<char*>(&role), sizeof(role));
        if (!in || role < 1 || role > 3) return false;
        item.vaiTro = static_cast<VaiTro>(role);
        loaded.push_back(item);
    }
    list.swap(loaded);
    return true;
}
}

// Chuc nang: Tao 3 tai khoan mau khi chua co tep tai khoan; neu da co thi doc tep hien tai.
bool khoiTaoTaiKhoanNeuChuaCo(bool& daTaoMoi) {
    daTaoMoi = false;
    ifstream exists(FILE_TAI_KHOAN, ios::binary);
    if (exists.good()) {
        vector<BanGhiTaiKhoan> existing;
        return docDanhSachTaiKhoan(existing);
    }

    vector<BanGhiTaiKhoan> defaults;
    BanGhiTaiKhoan admin; admin.tenDangNhap = "admin"; admin.hashMatKhau = bamMatKhau("admin", "Admin123!"); admin.vaiTro = VaiTro::Admin;
    BanGhiTaiKhoan thuThu; thuThu.tenDangNhap = "thuthu"; thuThu.hashMatKhau = bamMatKhau("thuthu", "ThuThu123!"); thuThu.vaiTro = VaiTro::ThuThu;
    BanGhiTaiKhoan docGia; docGia.tenDangNhap = "docgia"; docGia.hashMatKhau = bamMatKhau("docgia", "DocGia123!"); docGia.vaiTro = VaiTro::DocGia;
    defaults.push_back(admin); defaults.push_back(thuThu); defaults.push_back(docGia);
    if (!ghiDanhSachTaiKhoan(defaults)) return false;
    daTaoMoi = true;
    return true;
}

// Chuc nang: Kiem tra ten dang nhap va mat khau, gioi han 3 lan thu va tra ve vai tro.
bool dangNhap(TaiKhoanDangNhap& taiKhoanHienTai) {
    vector<BanGhiTaiKhoan> accounts;
    if (!docDanhSachTaiKhoan(accounts)) {
        cerr << "Loi: khong doc duoc data/taikhoan.dat. File co the hong hoac sai phien ban.\n";
        return false;
    }

    for (int lan = 1; lan <= 3; ++lan) {
        string username, password;
        cout << "\n========== DANG NHAP HE THONG ==========\n";
        cout << "Ten dang nhap: ";
        getline(cin, username);
        cout << "Mat khau: ";
        password = nhapMatKhauAn();

        for (vector<BanGhiTaiKhoan>::const_iterator it = accounts.begin(); it != accounts.end(); ++it) {
            if (it->tenDangNhap == username && it->hashMatKhau == bamMatKhau(username, password)) {
                taiKhoanHienTai.tenDangNhap = it->tenDangNhap;
                taiKhoanHienTai.vaiTro = it->vaiTro;
                cout << "Dang nhap thanh cong. Xin chao " << username << " (" << tenVaiTro(it->vaiTro) << ").\n";
                return true;
            }
        }
        cout << "Sai ten dang nhap hoac mat khau. Con " << (3 - lan) << " lan thu.\n";
    }
    cout << "Da vuot qua 3 lan dang nhap. Chuong trinh se dung.\n";
    return false;
}

// Chuc nang: Kiem tra mat khau cu, xac nhan mat khau moi va ghi lai tep tai khoan.
bool doiMatKhauTaiKhoan(const TaiKhoanDangNhap& taiKhoanHienTai) {
    vector<BanGhiTaiKhoan> accounts;
    if (!docDanhSachTaiKhoan(accounts)) {
        cout << "Khong doc duoc tep tai khoan.\n";
        return false;
    }

    string oldPassword, newPassword, confirmPassword;
    cout << "Nhap mat khau hien tai: "; oldPassword = nhapMatKhauAn();
    vector<BanGhiTaiKhoan>::iterator found = accounts.end();
    for (vector<BanGhiTaiKhoan>::iterator it = accounts.begin(); it != accounts.end(); ++it) {
        if (it->tenDangNhap == taiKhoanHienTai.tenDangNhap) { found = it; break; }
    }
    if (found == accounts.end() || found->hashMatKhau != bamMatKhau(taiKhoanHienTai.tenDangNhap, oldPassword)) {
        cout << "Mat khau hien tai khong dung.\n";
        return false;
    }
    cout << "Nhap mat khau moi (toi thieu 8 ky tu): "; newPassword = nhapMatKhauAn();
    if (newPassword.size() < 8) {
        cout << "Mat khau moi phai co it nhat 8 ky tu.\n";
        return false;
    }
    cout << "Nhap lai mat khau moi: "; confirmPassword = nhapMatKhauAn();
    if (newPassword != confirmPassword) {
        cout << "Xac nhan mat khau khong khop.\n";
        return false;
    }
    found->hashMatKhau = bamMatKhau(taiKhoanHienTai.tenDangNhap, newPassword);
    if (!ghiDanhSachTaiKhoan(accounts)) {
        cout << "Khong luu duoc mat khau moi.\n";
        return false;
    }
    cout << "Doi mat khau thanh cong.\n";
    return true;
}
