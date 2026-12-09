# Du lieu mau QuanLyThuVien

Bo du lieu mau phuc vu demo va kiem thu. Tat ca thong tin doc gia la du lieu gia lap, khong phai thong tin ca nhan that.

## So luong
- 50 dau sach trong `sach.dat`.
- 20 doc gia trong `docgia.dat`.
- 30 phieu muon trong `phieumuon.dat`: 20 phieu da tra va 10 phieu dang muon.
- 50 ban ghi lich su trong `lichsugiaodich.dat`: 30 luot muon va 20 luot tra.

## Du lieu de demo
- 2 phieu dang muon da qua han tai ngay 2026-12-09 de co the demo tra sach va tinh tien phat.
- 8 phieu dang muon chua den han.
- 20 phieu da tra co du lieu tien phat 0 hoac > 0.
- So luong con cua sach da duoc tru tuong ung voi 10 phieu dang muon.

## File CSV de xem nhanh
- `mau_sach.csv`
- `mau_docgia.csv`
- `mau_phieumuon.csv`

## Luu y
- Cac file `.dat` duoc tao dung dinh dang doc/ghi trong `src/luutru.cpp` (magic, version 1, count va cac truong theo thu tu).
- Khi mo chuong trinh lan dau, `data/taikhoan.dat` se duoc tao rieng voi tai khoan demo neu chua ton tai.
- Hay sao luu thu muc `data/` truoc khi ghi de neu ban dang co du lieu rieng.
- Sau khi demo, co the tiep tuc dung cac file `.dat`; moi thao tac muon/tra se cap nhat phieu va lich su.
