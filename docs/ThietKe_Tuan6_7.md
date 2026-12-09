# Thiet ke chi tiet - Tuan 6 va Tuan 7

Tai lieu nay mo ta cac chuc nang moi duoc tich hop vao `QuanLyThuVien` theo checklist cua giang vien.

## 1. Tuan 6 - Muon sach, tra sach va tinh tien phat

### 1.1. Cau truc du lieu su dung

- `CayAVL`: tra cuu sach theo ISBN va cap nhat so luong con.
- `BangBamDocGia`: xac nhan doc gia theo CMND/CCCD.
- `DanhSachPhieuMuon`: luu cac phieu muon bang danh sach lien ket don.
- `MangDong`: mang dong tu cai dat, luu cac su kien MUON_SACH va TRA_SACH. Lop nay chi luu `GiaoDich` de code de hoc.
- File `.dat`: luu sach, doc gia, phieu muon va lich su giao dich.
- File `.txt`: ghi nhat ky thao tac.

### 1.2. Quy trinh lap phieu muon

1. Nguoi dung nhap ma phieu, CMND/CCCD, ISBN, ngay muon va ngay hen tra.
2. Kiem tra cac truong bat buoc va ma phieu khong trung.
3. Kiem tra ngay theo dinh dang `YYYY-MM-DD`, bao gom ngay thang va nam nhuan.
4. Tim doc gia trong Hash Table va tim sach trong AVL.
5. Tu choi neu sach khong ton tai/het sach.
6. Dem phieu chua tra cua doc gia; gioi han demo la 3 phieu dang muon.
7. Tru mot cuon trong `soLuongCon`, them phieu vao LinkedList.
8. Them giao dich vao Dynamic Array va ghi cac file `.dat`; ghi log `.txt`.

### 1.3. Quy trinh tra sach

1. Nhap ma phieu va ngay tra.
2. Tim phieu trong LinkedList; tu choi neu khong ton tai hoac da tra.
3. Kiem tra ngay tra hop le va khong truoc ngay muon.
4. Tinh so ngay qua han: neu `ngayTra <= ngayHenTra` thi bang 0; neu muon tra sau han thi lay so ngay chenh lech lich.
5. Tien phat = so ngay qua han x 5.000 VND/ngay.
6. Danh dau phieu da tra, ghi ngay tra va tien phat; cong lai mot cuon sach vao kho.
7. Them giao dich TRA_SACH vao Dynamic Array va cap nhat file `.dat`, log `.txt`.

### 1.4. Gia dinh nghiep vu can xac nhan

De bai chi yeu cau kiem tra qua han va tinh tien phat, chua quy dinh muc phat hoac so phieu toi da. Ban demo hien tai tam thoi dung:

- Toi da 3 phieu dang muon cho moi doc gia.
- Tien phat 5.000 VND cho moi ngay qua han.
- Ngay muon va ngay hen tra do nguoi dung nhap theo `YYYY-MM-DD`.

Day la gia dinh de trien khai, khong phai quy dinh bat buoc tu de bai. Neu giang vien dua ra muc khac, sua hai hang so trong `include/nghiepvu_muontra.h`.

### 1.5. Rang buoc bao toan du lieu

- Khong lap phieu neu doc gia/sach khong ton tai, sach het, ma phieu trung, ngay khong hop le hoac vuot gioi han muon.
- Khong tra phieu da tra; khong chap nhan ngay tra truoc ngay muon.
- Khong cho xoa sach neu con phieu dang muon co ISBN do.
- Khong cho xoa doc gia neu con phieu chua tra.
- Khi sua tong so luong sach, so sach dang duoc muon duoc giu nguyen va so luong con duoc tinh lai.

## 2. Tuan 7 - Do thi, BFS/DFS va thong ke

### 2.1. Mo hinh do thi sach

- Moi sach la mot dinh, dinh luu ISBN va thong tin sach.
- Hai dinh co mot canh vo huong neu hai sach co cung the loai.
- Do thi su dung danh sach ke: `vector<vector<size_t>>`, moi vector con luu cac dinh ke cua mot sach.
- Do thi duoc dung de goi y cac dau sach cung the loai voi ISBN nguoi dung chon.

### 2.2. BFS va DFS

**BFS (Breadth-First Search):** su dung hang doi, tham cac dinh theo tung lop ke tu sach goc.

**DFS (Depth-First Search):** su dung ngan xep, di sau theo nhanh truoc khi quay lui.

Ca hai thuat toan danh dau dinh da tham, khong lap lai va khong dua sach goc vao danh sach goi y.

### 2.3. Thong ke va Top 10

Moi ban ghi phieu muon duoc tinh la mot luot muon, ke ca phieu da tra. Bao cao gom:

- Luot muon theo thang: lay `YYYY-MM` tu `ngayMuon`.
- Luot muon theo the loai: tra the loai tu ISBN trong danh sach sach.
- Luot muon theo doc gia: gom theo CMND/CCCD.
- Top 10 sach: dem phieu theo ISBN, sap xep giam dan theo luot muon.
- Top 10 doc gia: dem phieu theo CMND/CCCD, sap xep giam dan theo luot muon.
- Xuat bao cao van ban vao `data/baocao_thongke.txt`.

Neu hai muc co cung so luot muon, khoa ISBN/CMND tang dan duoc dung lam tieu chi phu de ket qua on dinh.

## 3. Menu va tep lien quan

| Menu chinh | Chuc nang |
|---|---|
| 3 | Muon - tra sach (Tuan 6) |
| 4 | Thong ke - bao cao (Tuan 7) |
| 11 | Goi y sach cung the loai bang Graph BFS/DFS (Tuan 7) |

| Tep | Vai tro |
|---|---|
| `include/nghiepvu_muontra.h`, `src/nghiepvu_muontra.cpp` | Kiem tra ngay, lap phieu, tra sach, tinh phat |
| `include/menu_muontra.h`, `src/menu_muontra.cpp` | Giao dien menu nghiep vu muon-tra, doc/ghi va tao giao dich |
| `include/dothi_sach.h`, `src/dothi_sach.cpp` | Do thi danh sach ke va BFS/DFS |
| `include/goiysach.h`, `src/goiysach.cpp` | Giao dien goi y sach |
| `include/thongke.h`, `src/thongke.cpp` | Tong hop, hien thi va xuat bao cao thong ke |
| `tests/test_tuan6.cpp` | Kiem thu muon-tra, ton kho, gioi han va tinh phat |
| `tests/test_tuan7.cpp` | Kiem thu do thi, BFS/DFS va tong hop thong ke |

## 4. Do phuc tap

| Thao tac | Do phuc tap |
|---|---|
| Tim sach bang AVL | O(log n) |
| Tim doc gia bang Hash Table | Trung binh O(1), xau nhat O(n) |
| Dem phieu dang muon cua mot doc gia | O(p), p la so phieu |
| Them phieu vao cuoi LinkedList | O(1) |
| Tim ma phieu trong LinkedList | O(p) |
| Them giao dich vao Dynamic Array | O(1) trung binh |
| Xay dung do thi cung the loai theo cap sach | O(n^2 + E) trong cach cai dat hien tai |
| BFS/DFS tren do thi | O(V + E) |
| Tong hop thong ke | O(p*u + u^2) voi cach dem bang vector va sap xep doi cho don gian |

Trong do `n` la so sach; `p` la so phieu; `V` la so dinh; `E` la so canh; `u` la so khoa/nhom phan biet.

## 5. Chay kiem thu

Tren Windows, mo PowerShell tai thu muc du an va chay:

```powershell
.\tests\chaykiemthu.bat
```

Tren Linux/WSL/Git Bash:

```bash
bash tests/chaykiemthu.sh
```

Bo test moi gom cac truong hop ngay hop le/khong hop le, nam nhuan, tinh ngay qua han, muon khi ton kho du/het, doc gia vuot han muc, tra sach, tra trung, BFS/DFS va tong hop thong ke.
