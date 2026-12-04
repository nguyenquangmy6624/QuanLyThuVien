# Design - Thiet ke he thong QuanLyThuVien

**Pham vi:** kien truc module, menu/luong chinh, struct du lieu va mapping CTDL theo checklist 10 tuan.

## 1. Nguyen tac thiet ke
- C++11 tro len; console menu; chia header trong `include/` va cai dat trong `src/`.
- Khong su dung co so du lieu. File `.dat` luu du lieu chinh; `.txt` luu log/bao cao; CSV dung cho xuat bao cao.
- Kiem tra du lieu va quyen tai cac diem xu ly, khong chi an muc menu.
- Cac CTDL bat buoc duoc tu cai dat; khong dung container san de thay the CTDL ma bai yeu cau.

## 2. Kien truc module hien tai
| Module | Tep chinh | Trach nhiem |
|---|---|---|
| Dieu phoi va menu | `src/main.cpp`, `src/menu.cpp` | Khoi dong, dang nhap, dieu phoi menu theo vai tro |
| Dang nhap va phan quyen | `src/xacthuc.cpp`, `src/phanquyen.cpp` | Xac thuc tai khoan, doi mat khau, kiem tra quyen |
| Luu tru | `src/luutru.cpp` | Doc/ghi file nhi phan sach, doc gia, phieu muon, giao dich; ghi log TXT |
| Xuat CSV | `src/xuatcsv.cpp` | Xuat danh muc sach va doc gia |
| Quan ly sach | `src/quanly_sach.cpp` | CRUD sach thong qua cay AVL; in danh muc bang BST |
| Cay AVL | `src/cay_avl.cpp` | Chi muc sach theo ISBN, tu can bang sau them/xoa |
| Cay BST | `src/cay_bst.cpp` | Duyet in-order danh muc ISBN tang dan |
| Quan ly doc gia | `src/quanly_docgia.cpp` | CRUD doc gia thong qua Hash Table |
| Hash Table | `src/bangbam_docgia.cpp` | Separate chaining, tu mo rong khi load factor dat nguong |
| Phieu muon | `src/danh_sach_phieumuon.cpp`, `src/menu_muontra.cpp` | Danh sach lien ket don va quy trinh muon/tra |
| Nghiep vu muon-tra | `src/nghiepvu_muontra.cpp` | Kiem tra rang buoc, ngay thang, ton kho va tien phat |
| Do thi sach | `src/dothi_sach.cpp`, `src/goiysach.cpp` | Danh sach ke, goi y sach cung the loai bang BFS/DFS |
| Thong ke | `src/thongke.cpp` | Tong hop theo thang/the loai/doc gia, Top 10, xuat TXT |
| Lich su giao dich | `include/mang_dong.h` | Mang dong tu cai dat, tang suc chua khi can |
| Demo Tuan 5 | `src/menu_tuan5.cpp` | Minh hoa LinkedList, Dynamic Array va luu/nap file |

## 3. Struct du lieu
- `Sach`: ISBN, ten sach, tac gia, the loai, nam xuat ban, so luong tong, so luong con.
- `DocGia`: CMND/CCCD, ho ten, email, so dien thoai, loai the.
- `PhieuMuon`: ma phieu, CMND/CCCD, ISBN, ngay muon, ngay hen tra, ngay tra, trang thai da tra, tien phat.
- `GiaoDich`: ma giao dich, loai giao dich, doi tuong, thoi gian va ghi chu.

## 4. Map CTDL, ly do chon va do phuc tap
| CTDL | Ap dung | Ly do | Do phuc tap muc tieu |
|---|---|---|---|
| AVL | Quan ly sach theo ISBN | Tim kiem on dinh, cay tu can bang | Them/tim/xoa O(log n), duyet O(n) |
| BST | In danh muc sach theo ISBN | In-order cho thu tu tang dan | Them/tim O(h), duyet O(n) |
| Hash Table separate chaining | Quan ly doc gia theo CMND/CCCD | Tra cuu theo khoa dinh danh | Trung binh O(1), xau nhat O(n) |
| LinkedList don | Danh sach phieu muon | Them cuoi O(1), kich thuoc linh hoat | Them cuoi O(1), tim/xoa O(n) |
| Dynamic Array | Lich su giao dich | Truy cap theo chi so nhanh | Truy cap O(1), them cuoi amortized O(1), xoa giua O(n) |
| File I/O | Luu tru sach/doc gia/phieu/giao dich | Dap ung yeu cau khong dung CSDL | Phu thuoc so byte/ban ghi, doc ghi tuan tu O(n) |
| Do thi danh sach ke + BFS/DFS | Goi y sach cung the loai | Bieu dien lien ket sach cung the loai | Duyet O(V+E); xay dung do thi hien tai O(n^2 + E) |
| CTDL cay tu tim hieu | Phan nang cao | Theo yeu cau muc CTDL tu tim hieu | Can chot loai cay cu the voi giang vien truoc khi code |

`n` la so sach/doc gia/ban ghi; `h` la chieu cao BST; `V` va `E` lan luot la so dinh va so canh cua do thi.

## 5. Tuan 3 - Quan ly sach
- Cay AVL duoc dung lam chi muc chinh cho ISBN. Them sach tu choi ISBN trung; sua tim nut theo ISBN va cap nhat noi dung; xoa ho tro nut la, mot con va hai con.
- Sau khi them/xoa, AVL cap nhat chieu cao va xu ly bon truong hop quay LL, RR, LR, RL.
- BST duoc tao tu danh sach sach de duyet in-order va in danh muc tang dan theo ISBN.
- Cac thao tac thay doi sach duoc ghi lai vao `data/nhatky/hoatdong.txt` va luu lai `data/sach.dat`.

## 6. Tuan 4 - Quan ly doc gia
- Hash Table dung mang bucket va danh sach nut lien ket trong tung bucket (separate chaining).
- Ham bam FNV-1a duoc dung cho khoa CMND/CCCD; bang bam tu mo rong khi load factor dat 0.75.
- Ho tro them, tim, sua, xoa va liet ke doc gia. Du lieu duoc luu lai vao `data/docgia.dat`; thao tac duoc ghi log TXT.

## 7. Tuan 5 - LinkedList, Dynamic Array va File I/O
- `DanhSachPhieuMuon` tu cai dat nut lien ket don, co con tro dau/cuoi; them cuoi O(1), tim/xoa O(n).
- `MangDong<T>` tu cai dat bang `new[]`/`delete[]`; tang suc chua gap doi, truy cap O(1), them cuoi amortized O(1).
- `data/phieumuon.dat` luu phieu muon; `data/lichsugiaodich.dat` luu giao dich. File co ma nhan dang, version, so luong ban ghi; chuoi duoc ghi theo do dai truoc, khong ghi truc tiep struct co `std::string`.
- Lop luu tru dung vector trung gian de chuyen du lieu vao/ra file; xu ly nghiep vu va thao tac CTDL van su dung cac CTDL tu cai dat noi tren.
- Menu muc 10 la demo CTDL Tuan 5; chua phai quy trinh muon-tra hoan chinh. Quy tac muon sach, cap nhat so luong, tra sach va tinh phat duoc trien khai trong Tuan 6.

## 8. Luu tru va bao mat
- `data/sach.dat`, `data/docgia.dat`, `data/taikhoan.dat`, `data/phieumuon.dat`, `data/lichsugiaodich.dat`: file nhi phan.
- `data/nhatky/hoatdong.txt`: nhat ky thao tac.
- `data/saoluu/`: thu muc danh cho backup se hoan thien trong phan luu tru.
- Tai khoan demo su dung ham bam FNV-1a de minh hoa; day khong phai giai phap bao mat mat khau cho he thong thuc te.

## 9. Unit test va kiem thu
- `tests/test_tuan3.cpp`: bon truong hop quay AVL, them/tim/sua/xoa, kiem tra can bang va BST in-order.
- `tests/test_tuan4.cpp`: separate chaining, va cham bucket, tu mo rong, khoa trung, tim/sua/xoa.
- `tests/test_tuan5.cpp`: LinkedList, Dynamic Array va doc/ghi file nhi phan round-trip.
- `tests/test_tuan6.cpp`: rang buoc muon-tra, ton kho, gioi han muon, ngay thang va tien phat.
- `tests/test_tuan7.cpp`: do thi, BFS/DFS va tong hop thong ke.
- Chay tat ca test bang `tests/chaykiemthu.bat` tren Windows hoac `bash tests/chaykiemthu.sh` tren Linux/macOS/Git Bash.

## 10. Tuan 6 - Muon, tra sach va tinh phat
- Menu 3 dung `DanhSachPhieuMuon` (LinkedList) de quan ly phieu; khi khoi dong menu, du lieu duoc doc tu `data/phieumuon.dat`.
- Lap phieu kiem tra ma phieu khong trung, doc gia ton tai trong Hash Table, sach ton tai trong AVL, con sach trong kho, ngay ISO hop le va gioi han so phieu dang muon.
- Moi doc gia duoc phep co toi da 3 phieu dang muon. Day la gia dinh nghiep vu de demo do de bai chua dua ra con so cu the.
- Tra sach cap nhat trang thai phieu, ngay tra, cong lai ton kho; tien phat = so ngay qua han x 5.000 VND/ngay. Muc phat 5.000 VND/ngay la gia dinh co the thay doi theo quy dinh cua giang vien/thu vien.
- Ngay duoc nhap theo YYYY-MM-DD; kiem tra ngay thang va nam nhuan bang ham tu cai dat, khong phu thuoc timezone.
- Moi lan muon/tra tu dong them `GiaoDich` vao Dynamic Array va luu lai `data/lichsugiaodich.dat`; phieu luu tai `data/phieumuon.dat`, ton kho sach ghi lai `data/sach.dat`, thao tac ghi log TXT.
- Khong cho xoa sach neu con phieu muon chua tra; khi sua tong so luong, giu nguyen so luong dang duoc muon va tinh lai so luong con.

## 11. Tuan 7 - Do thi, BFS/DFS va thong ke
- Moi sach la mot dinh cua do thi; hai dinh co canh vo huong neu hai sach co cung the loai. Do thi duoc bieu dien bang danh sach ke.
- BFS su dung hang doi; DFS su dung ngan xep. Ca hai bo qua sach goc va tra ve cac sach cung the loai co the di den tu dinh bat dau.
- Do thi duoc xay dung lai tu danh sach sach moi lan vao menu goi y; xay dung O(n^2 + E), duyet BFS/DFS O(V+E).
- Moi phieu muon la mot luot muon, khong phu thuoc da tra hay chua. Bao cao dem theo thang tu `ngayMuon`, theo the loai qua ISBN, theo doc gia qua CMND/CCCD.
- Top 10 sach va doc gia duoc sap xep giam dan theo so luot muon; neu bang so luot thi sap xep theo khoa tang dan de ket qua on dinh.
- Bao cao van ban duoc xuat ra `data/baocao_thongke.txt`.

## 12. Unit test va kiem thu cap nhat
- `tests/test_tuan6.cpp`: ngay thang/nam nhuan, ngay qua han, lap phieu, ISBN/doc gia, ton kho, gioi han phieu dang muon, tra sach, tien phat va tra trung lan hai.
- `tests/test_tuan7.cpp`: so dinh/canh do thi, BFS/DFS loc theo the loai va tong hop thong ke thang/the loai/doc gia/ISBN.
- Chay toan bo bang `tests/chaykiemthu.bat` tren Windows hoac `bash tests/chaykiemthu.sh` tren Linux/macOS/Git Bash.

## 13. Phan chua trien khai
CTDL tu tim hieu can duoc xac nhan loai cay cu the voi giang vien; benchmark hieu nang co bieu do, bao cao/video/slide va user manual day du van la cac phan tiep theo.

## 14. Tuan 6 va Tuan 7 - Mo ta trien khai
Chi tiet quy trinh muon-tra, gia dinh muc phat/gioi han muon, do thi danh sach ke, BFS/DFS, thong ke va cac tep test duoc trinh bay trong `docs/ThietKe_Tuan6_7.md`. So do luong nghiep vu: `docs/sodotuan6_7.png`.
