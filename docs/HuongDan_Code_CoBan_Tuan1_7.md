# Huong dan doc code co ban - QuanLyThuVien (Tuan 1 den Tuan 7)

Tai lieu nay giai thich du an theo cach hoc cua sinh vien CNTT nam 2-3. Code uu tien `struct`, con tro, ham rieng, `if/else`, `for`, `while` va cac CTDL tu cai dat. Muc tieu la co the doc, chay thu va tu giai thich khi giao vien hoi.

## 1. Tuan 1 - Hieu yeu cau va tao du an

### Thu muc

```text
QuanLyThuVien/
|-- include/   # File .h: khai bao struct, class va ham
|-- src/       # File .cpp: cai dat cac ham
|-- data/      # File .dat, file log .txt va file CSV tao ra
|-- docs/      # SRS, Design, so do va huong dan
|-- tests/     # Cac chuong trinh kiem thu
|-- build.bat
|-- Makefile
`-- README.md
```

### Tai lieu

- `docs/SRS.pdf`: mo ta he thong can lam gi.
- `docs/Design.pdf`: mo ta chuong trinh duoc chia module the nao va su dung CTDL gi.
- `README.md`: huong dan chay va checklist tien do.

### Rang buoc phai nho

- Dung C++11 tro len, giao dien Console.
- Khong dung MySQL, SQLite, SQL Server hoac bat ky CSDL nao.
- Du lieu chinh luu vao file nhi phan `.dat`; nhat ky va bao cao luu vao `.txt`.
- Dung Git/GitHub va commit theo tung tuan.

## 2. Tuan 2 - Struct va thiet ke module

File `include/cacstruct.h` khai bao bon kieu du lieu chinh:

```cpp
struct Sach {
    string isbn;
    string tenSach;
    string tacGia;
    string theLoai;
    int namXuatBan;
    int soLuongTong;
    int soLuongCon;
};
```

- `Sach`: thong tin mot dau sach; ISBN la khoa de tim kiem.
- `DocGia`: thong tin doc gia; CMND/CCCD la khoa de tim kiem.
- `PhieuMuon`: luu ma phieu, doc gia, sach, ngay muon/tra va tien phat.
- `GiaoDich`: luu mot su kien nhu muon sach hoac tra sach.

Cac file `.h` chi khai bao. Cac ham duoc cai dat trong file `.cpp` tuong ung.

## 3. Tuan 3 - AVL va BST quan ly sach

### AVL

File can xem:

- `include/cay_avl.h`
- `src/cay_avl.cpp`
- `src/quanly_sach.cpp`
- `tests/test_tuan3.cpp`

Moi `NutAVL` chua mot `Sach`, con tro `trai`, `phai` va `chieuCao`.

Them sach:

1. Neu nut hien tai la `NULL`, tao nut moi.
2. So sanh ISBN: nho hon thi di trai, lon hon thi di phai.
3. Neu ISBN trung thi khong them.
4. Khi quay lui, cap nhat chieu cao.
5. Tinh he so can bang: `caoTrai - caoPhai`.
6. Neu lech qua 1, chon mot trong bon truong hop LL, RR, LR, RL.

Bon phep can bang:

- LL: quay phai nut dang lech.
- RR: quay trai nut dang lech.
- LR: quay trai con trai, sau do quay phai nut dang lech.
- RL: quay phai con phai, sau do quay trai nut dang lech.

Tim sach: bat dau tu goc, so sanh ISBN va di sang nhanh trai/phai cho den khi tim thay hoac gap `NULL`.

Xoa sach co ba truong hop:

1. Nut la: xoa nut do.
2. Nut co mot con: noi nut cha voi nut con, sau do xoa nut cu.
3. Nut co hai con: lay nut nho nhat ben cay con phai thay the, sau do xoa nut thay the.

Do phuc tap cua AVL: them/tim/xoa `O(log n)`; duyet toan bo `O(n)`.

### BST

File can xem: `include/cay_bst.h`, `src/cay_bst.cpp`.

BST so sanh ISBN theo quy tac:

- Nho hon nut hien tai -> nhanh trai.
- Lon hon nut hien tai -> nhanh phai.

Duyet In-order: `Trai -> Goc -> Phai`. Ket qua la danh sach ISBN tang dan.

Trong do an, danh sach sach da duoc lay tu AVL. BST duoc tao de minh hoa CTDL va in danh muc. Ham chen theo trung vi lay phan tu giua lam goc de tranh tao cay lech hoan toan.

## 4. Tuan 4 - Hash Table quan ly doc gia

File can xem:

- `include/bangbam_docgia.h`
- `src/bangbam_docgia.cpp`
- `src/quanly_docgia.cpp`
- `tests/test_tuan4.cpp`

Hash Table co mang bucket. Moi bucket la dau cua mot danh sach lien ket don.

Ham bam duoc viet de hoc, theo cach:

```cpp
giaTri = (giaTri * 31 + maASCII) % sucChua;
```

Chuoi CMND/CCCD duoc duyet tung ky tu. Moi ky tu lam thay doi gia tri bam. Lay chia du cho so bucket de tim vi tri luu.

Separate chaining nghia la neu hai khoa bam vao cung bucket thi nut moi duoc noi vao danh sach cua bucket do.

- Them: tinh bucket, kiem tra khoa trung, tao nut moi va noi vao dau danh sach.
- Tim: tinh bucket, duyet danh sach trong bucket.
- Xoa: tim nut, noi nut truoc voi nut sau, sau do `delete` nut.
- Sua: tim doc gia va cap nhat thong tin.
- Mo rong: khi he so tai dat 0.75, tao mang bucket moi va bam lai cac nut.

Do phuc tap: trung binh `O(1)` neu khoa phan bo kha deu; xau nhat `O(n)` neu nhieu khoa vao cung bucket.

## 5. Tuan 5 - LinkedList, Dynamic Array va File I/O

### LinkedList phieu muon

File can xem: `include/danh_sach_phieumuon.h`, `src/danh_sach_phieumuon.cpp`.

Moi nut co:

- Du lieu `PhieuMuon`.
- Con tro `tiepTheo` tro den nut sau.

Danh sach co `dau_` va `cuoi_`:

- Them cuoi: gan `cuoi_->tiepTheo` den nut moi, cap nhat `cuoi_`. Do phuc tap `O(1)`.
- Tim: duyet tu dau den cuoi. Do phuc tap `O(n)`.
- Xoa: tim nut, noi nut truoc voi nut sau, xoa nut. Do phuc tap `O(n)`.

### Dynamic Array lich su giao dich

File can xem: `include/mang_dong.h`, `src/mang_dong.cpp`.

Lop `MangDong` duoc viet rieng cho `GiaoDich`, khong dung template tong quat de de hoc.

Cac bien chinh:

- `duLieu`: con tro den mang `GiaoDich` tren heap.
- `soPhanTu`: so giao dich dang co.
- `sucChua`: so o mang co the chua.

Khi them:

1. Neu `soPhanTu < sucChua`, ghi giao dich vao o cuoi.
2. Neu mang day, tao mang moi co suc chua gap doi.
3. Dung vong `for` chep tung giao dich cu sang mang moi.
4. `delete[]` mang cu.
5. Tro con tro den mang moi va them giao dich.

Truy cap theo chi so `O(1)`. Them cuoi trung binh `O(1)`. Xoa tai vi tri bat ky `O(n)` do phai dich cac phan tu phia sau.

### File I/O

File can xem: `include/luutru.h`, `src/luutru.cpp`.

- `sach.dat`: danh sach sach.
- `docgia.dat`: danh sach doc gia.
- `phieumuon.dat`: danh sach phieu muon.
- `lichsugiaodich.dat`: lich su giao dich.
- `taikhoan.dat`: tai khoan dang nhap.
- `nhatky/hoatdong.txt`: nhat ky thao tac.

Luu y: khong the ghi thang mot `struct` co `string` bang `write((char*)&struct, sizeof(struct))`, vi `string` co bo nho quan ly rieng. Chuong trinh ghi do dai chuoi truoc, sau do ghi cac ky tu cua chuoi. Khi doc thi doc do dai, cap phat chuoi va doc noi dung.

## 6. Tuan 6 - Muon sach, tra sach va tinh phat

File can xem:

- `include/nghiepvu_muontra.h`, `src/nghiepvu_muontra.cpp`
- `src/menu_muontra.cpp`
- `tests/test_tuan6.cpp`

Khi lap phieu muon, chuong trinh kiem tra lan luot:

1. Ma phieu, CMND/CCCD va ISBN khong duoc rong.
2. Ma phieu khong duoc trung.
3. Ngay muon va ngay hen tra phai hop le, dung dang `YYYY-MM-DD`.
4. Doc gia phai co trong Hash Table.
5. Sach phai co trong AVL va con so luong trong kho.
6. Doc gia khong duoc vuot gioi han phieu dang muon.

Neu hop le: tru mot cuon sach, them phieu vao LinkedList, tao giao dich trong Dynamic Array va ghi file `.dat`.

Khi tra sach: tim phieu, kiem tra chua tra, kiem tra ngay tra, tinh so ngay tre, tinh tien phat, danh dau da tra va cong lai ton kho.

Gia tri dang dung de demo (do de bai chua dua ra muc cu the): toi da 3 phieu dang muon moi doc gia va 5.000 VND/ngay qua han. Can thay doi neu giang vien quy dinh muc khac.

## 7. Tuan 7 - Graph, BFS/DFS va thong ke

File can xem:

- `include/dothi_sach.h`, `src/dothi_sach.cpp`
- `include/thongke.h`, `src/thongke.cpp`
- `src/goiysach.cpp`
- `tests/test_tuan7.cpp`

### Do thi

- Moi sach la mot dinh.
- Hai sach cung the loai co mot canh noi voi nhau.
- Danh sach ke luu cac dinh ke cua moi sach.

### BFS

BFS dung hang doi. Trong code, `vector` duoc dung lam hang doi: `dauHang` chi vi tri phan tu tiep theo can xu ly. Lay mot dinh ra, dua cac dinh ke chua tham vao cuoi hang doi.

### DFS

DFS dung ngan xep. Trong code, `vector` duoc dung nhu ngan xep: lay phan tu cuoi bang `back()` roi xoa bang `pop_back()`. Sau do dua cac dinh ke chua tham vao ngan xep.

Ca BFS va DFS deu co mang/ vector `daTham` de khong di lai mot dinh nhieu lan.

### Thong ke

Thong ke duoc viet bang vector `DongThongKe` va vong lap:

- Tim khoa da co chua.
- Neu co thi tang so luot.
- Neu chua co thi them mot dong moi.

Top 10 duoc sap xep giam dan bang sap xep doi cho don gian (hai vong `for` va doi cho). Cach nay de giai thich, phu hop bo du lieu nho cua do an; do phuc tap sap xep `O(u^2)` voi `u` la so nhom khac nhau.

## 8. Dang nhap, phan quyen va CSV (tinh nang diem cong)

- `src/xacthuc.cpp`: dang nhap, doi mat khau va luu tai khoan.
- `src/phanquyen.cpp`: quy dinh Admin, Thu thu va Doc gia duoc vao chuc nang nao.
- `src/xuatcsv.cpp`: xuat sach/doc gia ra CSV.

Ham bam mat khau FNV-1a hien tai chi la vi du hoc tap, khong phai giai phap bao mat cho he thong that.

## 9. Cach bien dich va kiem thu

Tren Windows, mo Terminal tai thu muc goc:

```powershell
.\build.bat
.\tests\chaykiemthu.bat
```

Tren Linux, WSL hoac Git Bash:

```bash
make
bash tests/chaykiemthu.sh
```

Neu sua code, chay lai bo test truoc khi commit len GitHub.

## 10. Cach trinh bay voi giao vien

- Sach duoc quan ly bang AVL theo ISBN; BST duyet in-order de in danh muc tang dan.
- Doc gia duoc quan ly bang Hash Table theo CMND/CCCD; separate chaining xu ly va cham.
- Phieu muon dung LinkedList; lich su giao dich dung Dynamic Array tu cai dat bang `new[]` va `delete[]`.
- File `.dat` giu du lieu sau khi tat chuong trinh; file `.txt` ghi nhat ky/bao cao.
- Tuan 6 ket noi AVL, Hash Table, LinkedList va Dynamic Array vao quy trinh muon-tra.
- Tuan 7 dung Graph danh sach ke, BFS/DFS de goi y sach cung the loai va thong ke Top 10.

## 11. Phan chua lam trong pham vi Tuan 1-7

- CTDL tu tim hieu cua Tuan 8 chua duoc chot loai cay. De bai/dinh chinh hien tai chua xac dinh ro ten loai cay cu the; can xac nhan voi giang vien truoc khi cai dat.
- Benchmark hieu nang co bieu do, user manual day du, bao cao, video va slide thuoc cac tuan tiep theo.
