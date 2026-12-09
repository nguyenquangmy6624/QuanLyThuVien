#include "menu.h"

#include <iostream>
#include <limits>

using namespace std;

int showMainMenu(VaiTro vaiTro) {
    int choice = -1;
    cout << "\n============================================\n";
    cout << "       CHUONG TRINH QUAN LY THU VIEN\n";
    cout << "Tai khoan: " << tenVaiTro(vaiTro) << "\n";
    cout << "============================================\n";
    if (coQuyen(vaiTro, ChucNang::QuanLySach)) cout << "1. Quan ly sach\n";
    if (coQuyen(vaiTro, ChucNang::QuanLyDocGia)) cout << "2. Quan ly doc gia\n";
    if (coQuyen(vaiTro, ChucNang::MuonTra)) cout << "3. Muon - tra sach\n";
    if (coQuyen(vaiTro, ChucNang::ThongKe)) cout << "4. Thong ke - bao cao\n";
    if (coQuyen(vaiTro, ChucNang::TimKiem)) cout << "5. Tim kiem sach\n";
    if (coQuyen(vaiTro, ChucNang::LuuTru)) cout << "6. Luu tru va sao luu du lieu\n";
    if (coQuyen(vaiTro, ChucNang::XuatCSV)) cout << "7. Xuat CSV\n";
    cout << "8. Doi mat khau\n";
    cout << "9. Dang xuat\n";
    if (coQuyen(vaiTro, ChucNang::DemoTuan5)) cout << "10. Demo CTDL Tuan 5 (LinkedList / Dynamic Array / File I/O)\n";
    if (coQuyen(vaiTro, ChucNang::TimKiem)) cout << "11. Goi y sach cung the loai (Graph BFS/DFS)\n";
    if (coQuyen(vaiTro, ChucNang::TimKiem)) cout << "12. Demo CTDL tu tim hieu: Cay Do-Den (Red-Black Tree)\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "--------------------------------------------\n";
    cout << "Nhap lua chon: ";

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}
