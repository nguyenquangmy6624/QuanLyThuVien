# DESIGN - THIẾT KẾ HỆ THỐNG QUẢN LÝ THƯ VIỆN

**Ngôn ngữ:** C++11 trở lên  
**Giao diện:** Console menu  
**Môi trường:** Visual Studio Code và g++  
**Lưu trữ:** File nhị phân `.dat`, file văn bản `.txt`; không sử dụng cơ sở dữ liệu.

## 1. Mục đích thiết kế

Tài liệu mô tả cách chia chương trình thành các module, dữ liệu chính, cách sử dụng cấu trúc dữ liệu và luồng xử lý của hệ thống. Thiết kế ưu tiên cách cài đặt phù hợp với sinh viên CNTT năm 2-3: dùng `struct`, con trỏ, hàm riêng, vòng lặp và câu lệnh `if/else`. Các cấu trúc dữ liệu mà đề bài yêu cầu vẫn được tự cài đặt, không thay bằng container có sẵn.

## 2. Cấu trúc thư mục

```text
QuanLyThuVien/
|-- include/       # Khai bao struct, lop va ham (.h)
|-- src/           # Cai dat cac ham (.cpp)
|-- data/          # File .dat, log .txt, CSV va sao luu
|-- docs/          # SRS, Design, so do va huong dan
|-- tests/         # Chuong trinh kiem thu
|-- .vscode/       # Cau hinh build va test cho VS Code
|-- Makefile
|-- build.bat
`-- README.md
```

## 3. Sơ đồ module

Sơ đồ dưới đây thể hiện các module chính và mối liên hệ giữa menu, nghiệp vụ, cấu trúc dữ liệu và lưu trữ.

![Sơ đồ module hệ thống](sodolop.png)

## 4. Các module và file chính

| Module | File chính | Nhiệm vụ |
|---|---|---|
| Chương trình và menu | `src/main.cpp`, `src/menu.cpp` | Khởi động, đăng nhập và điều khiển menu |
| Đăng nhập | `src/xacthuc.cpp` | Đọc tài khoản, đăng nhập, đổi mật khẩu |
| Phân quyền | `src/phanquyen.cpp` | Kiểm tra quyền Admin, Thủ thư, Độc giả |
| Quản lý sách | `src/quanly_sach.cpp` | Thêm, sửa, xóa, tìm sách qua AVL; liệt kê qua BST |
| AVL | `src/cay_avl.cpp` | Lưu sách theo khóa ISBN và tự cân bằng |
| BST | `src/cay_bst.cpp` | Duyệt In-order để in sách tăng dần theo ISBN |
| Quản lý độc giả | `src/quanly_docgia.cpp` | Thêm, sửa, xóa, tìm độc giả qua Hash Table |
| Hash Table | `src/bangbam_docgia.cpp` | Băm CMND/CCCD, xử lý va chạm bằng separate chaining |
| Phiếu mượn | `src/danh_sach_phieumuon.cpp` | Danh sách liên kết đơn quản lý phiếu |
| Mảng động | `src/mang_dong.cpp` | Lưu lịch sử giao dịch bằng `new[]` và `delete[]` |
| Nghiệp vụ mượn-trả | `src/nghiepvu_muontra.cpp`, `src/menu_muontra.cpp` | Kiểm tra điều kiện mượn, trả sách và tính phạt |
| Đồ thị sách | `src/dothi_sach.cpp`, `src/goiysach.cpp` | Gợi ý sách cùng thể loại bằng BFS/DFS |
| Thống kê | `src/thongke.cpp` | Đếm lượt mượn, Top 10 và xuất TXT |
| Lưu trữ | `src/luutru.cpp` | Đọc/ghi file nhị phân và ghi nhật ký |
| CSV | `src/xuatcsv.cpp` | Xuất dữ liệu sách và độc giả ra CSV |

## 5. Các kiểu dữ liệu chính

Các kiểu dữ liệu được khai báo trong `include/cacstruct.h`.

| Struct | Một số trường dữ liệu | Mục đích |
|---|---|---|
| `Sach` | ISBN, tên sách, tác giả, thể loại, năm xuất bản, số lượng tổng/còn | Lưu thông tin sách |
| `DocGia` | CMND/CCCD, họ tên, email, số điện thoại, loại thẻ | Lưu thông tin độc giả |
| `PhieuMuon` | Mã phiếu, CMND/CCCD, ISBN, ngày mượn, ngày hẹn trả, ngày trả, trạng thái, tiền phạt | Lưu một lần mượn sách |
| `GiaoDich` | Mã giao dịch, loại giao dịch, đối tượng, thời gian, ghi chú | Lưu lịch sử thao tác |

## 6. Cấu trúc dữ liệu, lý do chọn và độ phức tạp

| Cấu trúc dữ liệu | Áp dụng | Lý do | Độ phức tạp chính |
|---|---|---|---|
| Cây AVL | Quản lý sách theo ISBN | Cây tự cân bằng, tìm kiếm ổn định | Thêm/tìm/xóa `O(log n)`, duyệt `O(n)` |
| Cây BST | In danh mục sách theo ISBN | In-order cho kết quả tăng dần | Duyệt `O(n)`; thêm/tìm `O(h)` |
| Hash Table - separate chaining | Quản lý độc giả theo CMND/CCCD | Tìm theo khóa định danh nhanh | Trung bình `O(1)`, xấu nhất `O(n)` |
| Danh sách liên kết đơn | Danh sách phiếu mượn | Thêm cuối linh hoạt, không cần mảng cố định | Thêm cuối `O(1)`, tìm/xóa `O(n)` |
| Dynamic Array | Lịch sử giao dịch | Tăng sức chứa khi đầy, truy cập theo chỉ số nhanh | Truy cập `O(1)`, thêm cuối trung bình khấu hao `O(1)` |
| Đồ thị danh sách kề | Gợi ý sách cùng thể loại | Lưu liên kết giữa các sách và duyệt BFS/DFS | BFS/DFS `O(V + E)` |
| File I/O | Lưu dữ liệu | Đáp ứng yêu cầu không dùng CSDL | Đọc/ghi tuần tự `O(n)` bản ghi |

Trong đó: `n` là số phần tử; `h` là chiều cao BST; `V` là số đỉnh và `E` là số cạnh của đồ thị.

**Lưu ý về BST:** chương trình lấy danh sách sách và tạo BST để minh họa thao tác duyệt In-order. AVL vẫn là cấu trúc chính quản lý sách theo ISBN.

## 7. Tuần 3 - Quản lý sách bằng AVL và BST

### 7.1. Cây AVL

- Mỗi nút `NutAVL` chứa một `Sach`, con trỏ trái, con trỏ phải và chiều cao.
- Khi thêm, so sánh ISBN: nhỏ hơn đi trái, lớn hơn đi phải; ISBN trùng thì từ chối.
- Sau khi thêm hoặc xóa, cập nhật chiều cao và tính hệ số cân bằng:

  `heSoCanBang = chieuCao(cayTrai) - chieuCao(cayPhai)`.

- Nếu cây lệch, xử lý bốn trường hợp: LL (quay phải), RR (quay trái), LR (quay trái con trái rồi quay phải nút gốc), RL (quay phải con phải rồi quay trái nút gốc).
- Sửa sách: tìm nút theo ISBN và cập nhật các trường còn lại, không thay khóa ISBN.
- Xóa sách: xử lý nút lá, nút có một con hoặc nút có hai con; sau đó cân bằng lại cây.

File cần xem: `include/cay_avl.h`, `src/cay_avl.cpp`, `src/quanly_sach.cpp`.

### 7.2. Cây BST

- Mỗi nút chứa thông tin một sách và hai con trỏ trái/phải.
- ISBN nhỏ hơn nút hiện tại đi sang trái; ISBN lớn hơn đi sang phải.
- Duyệt In-order theo thứ tự **Trái -> Gốc -> Phải** để in ISBN tăng dần.
- Khi tạo cây từ danh sách đã sắp xếp, chương trình chèn phần tử giữa trước để tránh tạo cây lệch hoàn toàn.

File cần xem: `include/cay_bst.h`, `src/cay_bst.cpp`.

## 8. Tuần 4 - Quản lý độc giả bằng Hash Table

- CMND/CCCD là khóa dùng để tính vị trí bucket.
- Hàm băm dùng phép nhân 31 và cộng mã ký tự tiếp theo, sau mỗi bước lấy phần dư theo số bucket. Đây là công thức đơn giản để học cách băm chuỗi.
- Mỗi bucket trỏ đến đầu một danh sách liên kết đơn. Nếu nhiều độc giả có cùng bucket, các nút được nối tiếp nhau trong danh sách đó. Đây là cách xử lý va chạm **separate chaining**.
- Chương trình hỗ trợ thêm, tìm, cập nhật, xóa và liệt kê độc giả.
- Khi hệ số tải đạt ngưỡng 0,75, bảng tăng số bucket và băm lại các nút.

File cần xem: `include/bangbam_docgia.h`, `src/bangbam_docgia.cpp`, `src/quanly_docgia.cpp`.

## 9. Tuần 5 - LinkedList, Dynamic Array và File I/O

### 9.1. Danh sách liên kết đơn

- Mỗi nút chứa một `PhieuMuon` và con trỏ `tiepTheo`.
- Danh sách có con trỏ đầu và cuối.
- Thêm cuối: nối nút mới vào sau nút cuối, sau đó cập nhật con trỏ cuối.
- Tìm và xóa: duyệt từ đầu danh sách đến khi gặp mã phiếu.

File cần xem: `include/danh_sach_phieumuon.h`, `src/danh_sach_phieumuon.cpp`.

### 9.2. Dynamic Array

- Lớp `MangDong` được viết riêng để lưu `GiaoDich`, không dùng template tổng quát.
- `duLieu` trỏ tới vùng nhớ chứa các giao dịch; `soPhanTu` là số phần tử đang có; `sucChua` là số phần tử tối đa hiện tại.
- Khi thêm mà mảng đã đầy, tạo mảng mới có sức chứa gấp đôi, dùng vòng `for` chép từng phần tử, giải phóng mảng cũ bằng `delete[]`, rồi chuyển con trỏ sang mảng mới.
- Truy cập theo chỉ số `O(1)`; thêm cuối trung bình khấu hao `O(1)`; xóa một phần tử ở giữa `O(n)` do phải dịch các phần tử sau nó.

File cần xem: `include/mang_dong.h`, `src/mang_dong.cpp`.

### 9.3. File I/O

| File | Nội dung |
|---|---|
| `data/sach.dat` | Danh sách sách |
| `data/docgia.dat` | Danh sách độc giả |
| `data/taikhoan.dat` | Tài khoản đăng nhập |
| `data/phieumuon.dat` | Danh sách phiếu mượn |
| `data/lichsugiaodich.dat` | Lịch sử giao dịch |
| `data/nhatky/hoatdong.txt` | Nhật ký thao tác |

Không ghi trực tiếp một `struct` có `std::string` bằng `write((char*)&struct, sizeof(struct))`, vì `string` quản lý vùng nhớ riêng. Chương trình ghi độ dài chuỗi trước, sau đó ghi nội dung chuỗi; khi đọc thì lấy độ dài và đọc lại nội dung.

Trong module lưu trữ có thể dùng `vector` làm vùng đệm để chuyển dữ liệu đọc/ghi. Việc này không thay thế các cấu trúc dữ liệu chính mà đề bài yêu cầu tự cài đặt.

## 10. Tuần 6 - Mượn sách, trả sách và tính phạt

### 10.1. Lập phiếu mượn

1. Nhập mã phiếu, CMND/CCCD, ISBN, ngày mượn và ngày hẹn trả.
2. Kiểm tra trường bắt buộc và mã phiếu không trùng.
3. Kiểm tra ngày đúng định dạng `YYYY-MM-DD`, ngày hợp lệ và năm nhuận.
4. Tìm độc giả trong Hash Table và tìm sách trong AVL.
5. Từ chối nếu độc giả/sách không tồn tại, sách hết hoặc vượt giới hạn phiếu đang mượn.
6. Nếu hợp lệ, trừ một cuốn khỏi số lượng còn, thêm phiếu vào LinkedList, thêm giao dịch vào Dynamic Array và lưu file.

### 10.2. Trả sách và tính phạt

1. Tìm phiếu theo mã; từ chối nếu không tồn tại hoặc đã trả.
2. Kiểm tra ngày trả không trước ngày mượn.
3. Tính số ngày trễ so với ngày hẹn trả.
4. Tiền phạt = số ngày trễ x mức phạt mỗi ngày.
5. Đánh dấu phiếu đã trả, ghi ngày trả và tiền phạt; cộng lại một cuốn vào kho.
6. Ghi giao dịch trả sách, cập nhật các file `.dat` và ghi log `.txt`.

### 10.3. Giả định cần xác nhận

Do đề bài chưa quy định mức phạt và số phiếu tối đa, bản demo tạm dùng tối đa **3 phiếu đang mượn/độc giả** và mức phạt **5.000 VND/ngày quá hạn**. Đây là giả định triển khai, không phải quy định bắt buộc của giảng viên. Có thể chỉnh tại `include/nghiepvu_muontra.h`.

## 11. Tuần 7 - Đồ thị, BFS/DFS và thống kê

### 11.1. Đồ thị sách

- Mỗi sách là một đỉnh.
- Hai sách cùng thể loại có một cạnh vô hướng nối với nhau.
- Đồ thị dùng danh sách kề để lưu các đỉnh liên quan.
- Khi người dùng nhập ISBN, chương trình bắt đầu duyệt từ đỉnh của sách đó và gợi ý các sách cùng thể loại.

### 11.2. BFS và DFS

- BFS duyệt theo chiều rộng. Chương trình dùng một `vector` làm hàng đợi: biến `dauHang` cho biết phần tử tiếp theo cần xử lý; phần tử mới được thêm ở cuối.
- DFS duyệt theo chiều sâu. Chương trình dùng một `vector` làm ngăn xếp: lấy phần tử cuối bằng `back()` và bỏ ra bằng `pop_back()`.
- Cả hai cách đều có mảng đánh dấu `daTham` để không duyệt lặp một đỉnh.
- Độ phức tạp BFS/DFS trên danh sách kề là `O(V + E)`.

### 11.3. Thống kê và Top 10

- Mỗi phiếu mượn được tính là một lượt mượn.
- Thống kê theo tháng dựa trên `ngayMuon`; theo thể loại dựa trên ISBN; theo độc giả dựa trên CMND/CCCD.
- Chương trình gom số lượt bằng một danh sách `vector<DongThongKe>` và các vòng lặp tìm khóa đã có.
- Top 10 được sắp xếp giảm dần bằng hai vòng `for` và thao tác đổi chỗ. Cách này dễ đọc, dễ giải thích; độ phức tạp sắp xếp là `O(u^2)`, với `u` là số nhóm thống kê khác nhau.
- Báo cáo được ghi vào `data/baocao_thongke.txt`.

Sơ đồ luồng nghiệp vụ:

![Sơ đồ Tuần 6 và Tuần 7](sodotuan6_7.png)

## 12. Đăng nhập, phân quyền và xuất CSV

- Tài khoản có ba vai trò: Admin, Thủ thư và Độc giả.
- `src/xacthuc.cpp` xử lý đăng nhập và đổi mật khẩu; `src/phanquyen.cpp` kiểm tra quyền truy cập.
- `src/xuatcsv.cpp` xuất danh sách sách và độc giả ra CSV.
- Cơ chế băm mật khẩu FNV-1a hiện tại chỉ phục vụ minh họa trong đồ án, không phải giải pháp bảo mật cho hệ thống thực tế.

## 13. Kiểm thử

| File test | Nội dung kiểm thử |
|---|---|
| `tests/test_tinh_nang.cpp` | Phân quyền và xuất CSV |
| `tests/test_tuan3.cpp` | AVL, bốn trường hợp quay, thêm/tìm/sửa/xóa và BST In-order |
| `tests/test_tuan4.cpp` | Hash Table, va chạm, separate chaining, mở rộng bảng, CRUD |
| `tests/test_tuan5.cpp` | LinkedList, Dynamic Array và đọc/ghi file nhị phân |
| `tests/test_tuan6.cpp` | Ngày tháng, mượn/trả, tồn kho, giới hạn và tiền phạt |
| `tests/test_tuan7.cpp` | Đồ thị, BFS/DFS, thống kê và Top 10 |
| `tests/test_tuan8.cpp` | Cây Đỏ-Đen: thêm, tìm, xóa, In-order và kiểm tra tính chất màu |
| `tests/test_tuan9.cpp` | Đối chiếu kết quả AVL/Red-Black, mở rộng Hash Table và phân quyền |
| `tests/test_sao_luu.cpp` | Kiểm tra sao lưu các file dữ liệu theo ngày |

Chạy toàn bộ test trên Windows bằng `tests\\chaykiemthu.bat`; trên Linux/WSL/Git Bash bằng `bash tests/chaykiemthu.sh`.

## 14. Tiến độ và phần còn lại

- Tuần 8: đã cài đặt Cây Đỏ-Đen từ đầu; AVL vẫn là cây quản lý sách chính, Cây Đỏ-Đen là cấu trúc tự tìm hiểu bổ sung để thao tác và so sánh.
- Tuần 9: đã có unit test mở rộng, bảng so sánh CTDL, benchmark và User Manual. Cần chạy benchmark lại trên máy Windows dùng để bảo vệ để lấy số liệu thực nghiệm cuối cùng.
- Tuần 10: đang hoàn thiện báo cáo đồ án, video demo, slide bảo vệ và hồ sơ nộp.
- Sao lưu dữ liệu theo ngày đã được triển khai trong `src/luutru.cpp` và có kiểm thử riêng.

## 15. Phong cách code

- Ưu tiên cách viết dễ đọc ở mức sinh viên CNTT năm 2-3: `struct`, con trỏ, hàm riêng, `if/else`, `for`, `while`.
- Tên biến/hàm rõ nghĩa; có chú thích `//` ngay trước các hàm xử lý chính để giải thích mục đích và luồng nghiệp vụ khi đọc code.
- Có thể dùng `using namespace std;` trong file `.cpp` để code gọn; không đặt lệnh này trong file `.h`.
- Hạn chế template tổng quát, lambda và kỹ thuật nâng cao nếu không cần thiết.
- Không đơn giản hóa bằng cách thay các CTDL bắt buộc bằng `vector`, `map`, `unordered_map` hoặc thư viện có sẵn.


## Bo sung Tuan 8 - Cay Do-Den (Red-Black Tree)

Du an bo sung Cay Do-Den tu cai dat tu dau de lam chi muc thu nghiem cho sach theo ISBN. AVL van la chi muc chinh theo yeu cau bat buoc; Cay Do-Den duoc nap tu cung danh sach sach va co muc menu rieng de thao tac va so sanh. Xem chi tiet tai [ThietKe_Tuan8.md](ThietKe_Tuan8.md) va [HuongDanSuDung.md](HuongDanSuDung.md).
