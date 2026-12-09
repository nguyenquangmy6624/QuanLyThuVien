# Tuan 8 - Cau truc du lieu tu tim hieu: Cay Do-Den

## 1. Lua chon cau truc du lieu

Theo danh sach goi y trong de bai, nhom chon **Cay Do-Den (Red-Black Tree)**. Day la mot loai cay tim kiem nhi phan co gan mau Do/Den cho moi nut de giu chieu cao cay o muc O(log n).

Trong de bai, AVL van la cau truc du lieu bat buoc de quan ly sach theo ISBN. Vi vay, chuong trinh giu AVL lam chi muc chinh va bo sung Cay Do-Den nhu mot chi muc thu nghiem doc lap de demo va so sanh voi AVL. Cach lam nay giu duoc yeu cau AVL o muc cau truc bat buoc, dong thoi co phan CTDL moi de tu tim hieu.

## 2. Y tuong hoat dong

Moi nut luu mot sach va co cac thanh phan:

- `duLieu`: thong tin sach.
- `mauDo`: `true` la nut do, `false` la nut den.
- `trai`, `phai`: con tro den hai nut con.
- `cha`: con tro den nut cha.

Cay Do-Den co cac quy tac:

1. Moi nut chi co mot trong hai mau Do hoac Den.
2. Nut goc luon co mau Den.
3. Nut NULL duoc xem nhu nut Den.
4. Nut Do khong duoc co nut con Do.
5. Moi duong di tu mot nut den cac nut la NULL phai co cung so nut Den.

Khi them mot nut, nut moi duoc gan mau Do. Sau do chuong trinh kiem tra mau cua cha va chu, doi mau hoac quay trai/phai de khoi phuc cac quy tac. Khi xoa mot nut Den, chuong trinh sua mau va quay cay de khoi phuc so nut Den tren moi duong di.

## 3. Cac thao tac da cai dat

| Ham | Chuc nang |
|---|---|
| `them()` | Chen sach theo ISBN, tu can bang sau khi chen |
| `timKiem()` | Tim sach theo ISBN |
| `xoa()` | Xoa sach theo ISBN, can bang lai neu can |
| `duyetTangDan()` | Duyet In-order de lay sach theo ISBN tang dan |
| `kiemTraCay()` | Kiem tra goc den, mau nut, so nut den va thu tu ISBN |
| `xoaTatCa()` | Giai phong cac nut da cap phat |

Cay duoc tu cai dat bang `struct`, con tro va cac ham quay. Khong dung thu vien Red-Black Tree co san.

## 4. Do phuc tap

Goi `n` la so sach trong cay.

| Thao tac | Do phuc tap |
|---|---|
| Tim kiem | O(log n) trong truong hop xau nhat |
| Them | O(log n) trong truong hop xau nhat |
| Xoa | O(log n) trong truong hop xau nhat |
| Duyet In-order | O(n) |
| Bo nho | O(n) |

## 5. So sanh voi cay AVL da hoc

| Tieu chi | AVL | Red-Black Tree |
|---|---|---|
| Cach can bang | Dua vao chenh lech chieu cao hai nhanh | Dua vao mau Do/Den va so nut Den tren duong di |
| Tim kiem | O(log n) | O(log n) |
| Them | O(log n) | O(log n) |
| Xoa | O(log n) | O(log n) |
| Do can bang | Thuong chat hon | Thuong long hon AVL mot chut |
| Muc dich trong do an | Chi muc chinh quan ly sach | Chi muc thu nghiem va demo CTDL moi |

Ca hai deu dam bao chieu cao O(log n). AVL thuong co cay can bang chat hon, nen co the co loi the khi can tim kiem nhieu. Red-Black Tree cho phep can bang it chat hon va cac phep them/xoa co so lan quay bi gioi han.

## 6. Tich hop vao chuong trinh

Them muc menu chinh **12. Demo CTDL tu tim hieu: Cay Do-Den (Red-Black Tree)**.

Khi mo muc nay:

1. Doc danh sach sach hien tai tu `data/sach.dat`.
2. Chen cac sach vao Cay Do-Den va dong thoi tao mot Cay AVL tu cung danh sach de so sanh.
3. Cho phep xem sach theo ISBN tang dan, tim ISBN, chen/xoa sach demo trong cay Do-Den tam thoi va kiem tra cac quy tac mau.
4. Sach demo chi nam trong cay tam thoi, khong ghi de `data/sach.dat` va khong lam thay doi danh muc sach chinh.

## 7. Cach demo

1. Dang nhap bang tai khoan co quyen tim kiem.
2. Chon menu `12`.
3. Chon `1` de xem danh sach theo ISBN.
4. Chon `2` de tim mot ISBN dang co trong `data/sach.dat`.
5. Chon `3` de them mot sach demo; dung ISBN chua co trong danh sach.
6. Chon `5` de so sanh AVL va Red-Black Tree tren danh sach sach ban dau.
7. Chon `6` de kiem tra cac quy tac cua Cay Do-Den.
8. Chon `4` de xoa sach demo khoi cay tam thoi.
9. Chon `0` de quay lai menu chinh.

## 8. Kiem thu

Tep `tests/test_tuan8.cpp` kiem tra:

- Them nhieu ISBN theo thu tu tang dan.
- Tu can bang sau khi chen.
- Tu choi ISBN trung.
- Tim thay va khong tim thay ISBN.
- Duyet In-order tang dan.
- Xoa nut va kiem tra lai tinh chat mau sau moi lan xoa.
- Xoa het cay va kiem tra cay rong.

Chay tat ca kiem thu:

```powershell
.\tests\chaykiemthu.bat
```

## 9. Gioi han pham vi

Cay Do-Den la chi muc thu nghiem doc lap. Chuc nang them/xoa demo trong menu khong sua file sach goc. Quan ly sach chinh van su dung AVL theo yeu cau bat buoc cua de bai.
