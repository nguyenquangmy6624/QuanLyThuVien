#include "menu.h"
#include "xacthuc.h"
#include "luutru.h"
#include "xuatcsv.h"
#include "quanly_sach.h"
#include "quanly_docgia.h"
#include "menu_muontra.h"
#include "thongke.h"
#include "goiysach.h"
#include "menu_tuan8.h"

#include <iostream>
#include <string>

using namespace std;

namespace {
// Chuc nang: Kiem tra quyen truoc khi cho phep tai khoan mo chuc nang.
bool kiemTraQuyenTruocKhiThucThi(VaiTro vaiTro, ChucNang chucNang) {
    if (!coQuyen(vaiTro, chucNang)) {
        cout << "Tu choi truy cap: vai tro " << tenVaiTro(vaiTro) << " khong co quyen cho chuc nang nay.\n";
        return false;
    }
    return true;
}
}

// Chuc nang: Diem bat dau: nap du lieu, tao tai khoan mac dinh va dieu khien menu chinh.
int main() {
    bool daTaoTaiKhoanMoi = false;
    string loiDuLieu;
    bool daTaoDuLieuMau = false;
    if (!khoiTaoDuLieuMauNeuChuaCo(daTaoDuLieuMau, loiDuLieu)) {
        cerr << "Khong khoi tao duoc du lieu sach/doc gia: " << loiDuLieu << "\n";
        return 1;
    }
    if (daTaoDuLieuMau) {
        cout << "Da tao du lieu sach/doc gia mau trong data/*.dat.\n";
    }

    if (!khoiTaoTaiKhoanNeuChuaCo(daTaoTaiKhoanMoi)) {
        cerr << "Khong khoi tao/doc duoc tai khoan trong data/taikhoan.dat.\n";
        return 1;
    }
    if (daTaoTaiKhoanMoi) {
        cout << "Da tao tai khoan demo lan dau (hay doi mat khau sau khi dang nhap):\n"
                  << "  admin / Admin123! (Admin)\n"
                  << "  thuthu / ThuThu123! (Thu thu)\n"
                  << "  docgia / DocGia123! (Doc gia)\n";
    }

    bool dangChay = true;
    while (dangChay) {
        TaiKhoanDangNhap taiKhoan;
        if (!dangNhap(taiKhoan)) return 0;
        bool dangTrongPhien = true;

        while (dangChay && dangTrongPhien) {
            const int luaChon = showMainMenu(taiKhoan.vaiTro);
            switch (luaChon) {
                case 1:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::QuanLySach)) menuQuanLySach();
                    break;
                case 2:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::QuanLyDocGia)) menuQuanLyDocGia();
                    break;
                case 3:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::MuonTra)) menuMuonTra();
                    break;
                case 4:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::ThongKe)) menuThongKeBaoCao();
                    break;
                case 5:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::TimKiem)) menuTimKiemSach();
                    break;
                case 6:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::LuuTru)) {
                        string loiSaoLuu;
                        if (saoLuuDuLieuTheoNgay(loiSaoLuu)) cout << loiSaoLuu << "\n";
                        else cout << "Sao luu that bai: " << loiSaoLuu << "\n";
                    }
                    break;
                case 7:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::XuatCSV)) menuXuatCSV();
                    break;
                case 8:
                    doiMatKhauTaiKhoan(taiKhoan);
                    break;
                case 11:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::TimKiem)) menuGoiYSach();
                    break;
                case 12:
                    if (kiemTraQuyenTruocKhiThucThi(taiKhoan.vaiTro, ChucNang::TimKiem)) menuCayDoDen();
                    break;
                case 9:
                    dangTrongPhien = false;
                    cout << "Da dang xuat.\n";
                    break;
                case 0:
                    dangChay = false;
                    cout << "Da thoat chuong trinh.\n";
                    break;
                default:
                    cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                    break;
            }
        }
    }
    return 0;
}
