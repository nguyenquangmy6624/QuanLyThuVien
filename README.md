# QuanLyThuVien — Đồ án C++ quản lý thư viện

**Sinh viên thực hiện:** Nguyễn Quang Mỹ  
**Giảng viên hướng dẫn:** Lương An Vinh

Ứng dụng quản lý thư viện viết bằng **C++11 trở lên**, giao diện console menu. Dự án được thực hiện theo checklist 10 tuần dưới sự hướng dẫn của giảng viên.

## 1. Mục tiêu và ràng buộc

- Vận dụng cấu trúc dữ liệu và giải thuật vào bài toán quản lý thư viện.
- Tự cài đặt các cấu trúc dữ liệu theo yêu cầu, không thay thế bằng thư viện có sẵn.
- Lưu dữ liệu bằng **file nhị phân `.dat`** và file văn bản `.txt` (log/báo cáo).
- **Không sử dụng cơ sở dữ liệu** như MySQL, SQL Server, SQLite hoặc các CSDL khác.
- Chia chương trình thành nhiều file `.h` và `.cpp`; kiểm tra dữ liệu nhập và xử lý lỗi file.
- Quản lý mã nguồn bằng Git/GitHub, commit thường xuyên theo tuần.

## 2. Cấu trúc thư mục

```text
QuanLyThuVien/
├── include/       # Header files (.h)
├── src/           # Source files (.cpp)
├── data/          # File .dat, log .txt, CSV và sao lưu
│   ├── nhatky/
│   └── saoluu/
├── docs/          # SRS, Design, sơ đồ và tài liệu thiết kế
├── tests/         # Unit tests và test cases
├── .vscode/       # Cấu hình VS Code
├── Makefile
├── build.bat
├── .gitignore
└── README.md
```

## 3. Công cụ và cách chạy

- Ngôn ngữ: C++11 trở lên.
- IDE: Visual Studio Code.
- Trình biên dịch: `g++`.
- Quản lý mã nguồn: Git và GitHub.
- Giao diện: Console menu.

### Biên dịch và chạy trên Windows

1. Mở thư mục `QuanLyThuVien` bằng VS Code.
2. Chọn **Terminal → New Terminal**.
3. Kiểm tra trình biên dịch:

   ```powershell
   g++ --version
   ```

4. Biên dịch và chạy:

   ```powershell
   .\build.bat
   ```

5. Chạy toàn bộ unit test cho các tuần đã triển khai:

   ```powershell
   .\tests\chaykiemthu.bat
   ```

   Hoặc trên Linux/macOS/Git Bash:

   ```bash
   bash tests/chaykiemthu.sh
   ```

6. Chạy benchmark Tuần 9 trên Windows:

   ```powershell
   .\tests\benchmark_tuan9.bat 10000
   ```

   Trên Linux/Git Bash: `bash tests/benchmark_tuan9.sh 10000`. Kết quả được ghi vào `data/ketqua_benchmark_tuan9.csv`.

## 4. Phong cách code
- Code được viết theo mức sinh viên CNTT năm 2–3: `struct`, con trỏ, hàm, vòng lặp và `if/else`.
- Có chú thích tiếng Việt không dấu ở các đoạn thuật toán quan trọng.
- Hạn chế template tổng quát và lambda. Dynamic Array là lớp riêng lưu `GiaoDich`, giúp dễ theo dõi cách cấp phát `new[]`, sao chép và `delete[]`.
- Dùng `using namespace std;` trong một số file `.cpp` để code ngắn hơn; không dùng trong file `.h`.

## 5. Dữ liệu mẫu kèm theo

Dự án đã có sẵn bộ dữ liệu mẫu để phục vụ việc chạy thử và kiểm thử:

- `data/sach.dat`: 50 đầu sách.
- `data/docgia.dat`: 20 độc giả (toàn bộ thông tin đều là dữ liệu giả lập).
- `data/phieumuon.dat`: 30 phiếu mượn, gồm 20 phiếu đã trả và 10 phiếu đang mượn.
- `data/lichsugiaodich.dat`: 50 bản ghi giao dịch (30 lượt mượn và 20 lượt trả).

Trong 10 phiếu đang mượn, có 9 phiếu đã quá hạn và 1 phiếu có ngày hẹn trả 22/12/2026 (tính đến ngày 21/12/2026). Dữ liệu này dùng để minh họa chức năng trả sách và tính tiền phạt. Số lượng sách còn trong kho đã được trừ tương ứng với các phiếu đang mượn.

**Lưu ý:** Các tệp `.dat` mẫu được đưa lên GitHub để máy khác khi tải dự án cũng có dữ liệu minh họa. Tệp `data/taikhoan.dat` không được đưa lên Git; chương trình sẽ tự tạo tài khoản mẫu trong lần chạy đầu tiên nếu tệp này chưa tồn tại. Hãy sao lưu thư mục `data/` nếu bạn đã có dữ liệu riêng trước khi thay thế.

## 6. Chức năng mở rộng

- Đăng nhập và đổi mật khẩu.
- Phân quyền theo vai trò **Admin / Thủ thư / Độc giả**.
- Xuất danh sách sách và độc giả ra CSV UTF-8.
- Quản lý sách bằng cây AVL (thêm, sửa, xóa, tìm ISBN); dùng BST duyệt in-order để in danh mục tăng dần.
- Quản lý độc giả bằng Hash Table tự cài đặt với separate chaining; hàm băm dùng công thức nhân 31 đơn giản.
- Có LinkedList tự cài đặt quản lý danh sách phiếu mượn, Dynamic Array tự cài đặt lưu lịch sử giao dịch.
- Nghiệp vụ mượn/trả: kiểm tra độc giả, ISBN, tồn kho, giới hạn số phiếu đang mượn; cập nhật tồn kho và tính phạt quá hạn.
- Đồ thị danh sách kề liên kết các sách cùng thể loại, hỗ trợ gợi ý bằng BFS/DFS.
- Cây Đỏ-Đen (Red-Black Tree) tự cài đặt từ đầu, dùng làm cấu trúc bổ sung để thao tác và so sánh với AVL.
- Thống kê lượt mượn theo tháng/thể loại/độc giả, Top 10 sách và độc giả; xuất báo cáo TXT.
- Đọc/ghi file nhị phân `.dat` cho sách, độc giả, phiếu mượn và lịch sử giao dịch; ghi log `.txt`.
- Sao lưu các file dữ liệu quan trọng theo ngày vào `data/saoluu/` bằng menu 6 (chỉ Admin được sử dụng).
- Unit test tự động cho đăng nhập/quyền và CSV, AVL/BST, Hash Table, LinkedList, Dynamic Array, File I/O, nghiệp vụ mượn/trả, tính phạt, Graph BFS/DFS và tổng hợp thống kê.

> Tài khoản demo được tự tạo khi chưa có `data/taikhoan.dat`: `admin / Admin123!`, `thuthu / ThuThu123!`, `docgia / DocGia123!`. Tệp tài khoản không được đóng gói để mỗi máy tự tạo tài khoản ban đầu. Hãy đổi mật khẩu sau lần đăng nhập đầu tiên. Cơ chế băm mật khẩu hiện tại chỉ nhằm minh họa đồ án, không dùng cho hệ thống thực tế.

## 7. Các mục menu đã triển khai

| Lựa chọn | Chức năng | Trạng thái |
|---|---|---|
| 1 | Quản lý sách: thêm, sửa, xóa, tìm ISBN bằng AVL; in danh mục bằng BST | Đã triển khai |
| 2 | Quản lý độc giả: thêm, sửa, xóa, tìm CMND/CCCD bằng Hash Table | Đã triển khai |
| 5 | Tìm sách theo ISBN | Đã triển khai |
| 6 | Sao lưu dữ liệu theo ngày (Admin) | Đã triển khai, lưu trong `data/saoluu/` |
| 7 | Xuất danh sách sách/độc giả ra CSV | Đã triển khai và có kiểm thử |
| 3 | Mượn/trả sách, tính phạt, cập nhật tồn kho và lịch sử giao dịch | Đã triển khai ở menu 3 |
| 4 | Thống kê theo tháng/thể loại/độc giả, Top 10 và xuất TXT | Đã triển khai ở menu 4 |
| 11 | Gợi ý sách cùng thể loại bằng Graph BFS/DFS | Đã triển khai |
| 12 | Cây Đỏ-Đen: thêm, tìm, xóa, duyệt và kiểm tra tính chất màu | Đã triển khai Tuần 8 |

Mục 3 là quy trình mượn/trả nghiệp vụ của Tuần 6; mục 4 là thống kê/báo cáo Tuần 7; mục 11 là gợi ý sách bằng Graph BFS/DFS; mục 12 là phần thao tác với Cây Đỏ-Đen của Tuần 8. Các CTDL Tuần 5 (LinkedList, Dynamic Array và File I/O) vẫn được giữ và sử dụng trong nghiệp vụ mượn-trả/lịch sử giao dịch, đồng thời được kiểm thử riêng bằng `tests/test_tuan5.cpp`; chỉ bỏ menu minh họa riêng của Tuần 5 để tránh trùng chức năng. Sao lưu theo ngày được thực hiện từ menu 6; các bản sao được đặt tên theo ngày trong `data/saoluu/`.

## 8. Cấu trúc dữ liệu theo đề bài

| Cấu trúc dữ liệu | Phạm vi áp dụng |
|---|---|
| Cây AVL | Quản lý sách theo ISBN |
| Cây BST | In danh mục sách theo ISBN bằng duyệt in-order |
| Hash Table (separate chaining) | Quản lý độc giả theo CMND/CCCD |
| Danh sách liên kết đơn | Quản lý phiếu mượn |
| Mảng động | Lưu lịch sử giao dịch |
| Đồ thị danh sách kề | Gợi ý sách cùng thể loại bằng BFS/DFS |
| Cây Đỏ-Đen (Red-Black Tree) | CTDL tự tìm hiểu Tuần 8; thêm/tìm/xóa/duyệt, so sánh với AVL |
| File I/O | Lưu dữ liệu bằng `.dat`, log và báo cáo bằng `.txt` |

## 9. Checklist tiến độ theo tuần

Đánh dấu `[x]` khi nội dung đã hoàn thành và được kiểm tra; để `[ ]` nếu chưa hoàn thành.

| Tuần | Checklist | Sản phẩm / ghi chú |
|---|---|---|
| **Tuần 1** | [x] Repo Git/GitHub · [x] SRS.pdf · [x] Cấu trúc thư mục | Repo GitHub, `docs/SRS.pdf`, cấu trúc dự án |
| **Tuần 2** | [x] Design.pdf · [x] Sơ đồ lớp / sơ đồ module · [x] Định nghĩa struct | `docs/Design.pdf`, `docs/sodolop.png`, `include/cacstruct.h` |
| **Tuần 3** | [x] AVL · [x] BST · [x] Test quản lý sách | `include/cay_avl.h`, `src/cay_avl.cpp`, `include/cay_bst.h`, `src/cay_bst.cpp`, `tests/test_tuan3.cpp` |
| **Tuần 4** | [x] Hash Table · [x] Test quản lý độc giả | `include/bangbam_docgia.h`, `src/bangbam_docgia.cpp`, `tests/test_tuan4.cpp`; separate chaining và tự mở rộng bảng |
| **Tuần 5** | [x] LinkedList · [x] Dynamic Array · [x] File I/O | `include/danh_sach_phieumuon.h`, `include/mang_dong.h`, `src/mang_dong.cpp`, file `.dat` cho phiếu mượn/lịch sử và `tests/test_tuan5.cpp` |
| **Tuần 6** | [x] Mượn sách · [x] Trả sách · [x] Tính phạt | `src/menu_muontra.cpp`, `src/nghiepvu_muontra.cpp`, `tests/test_tuan6.cpp` |
| **Tuần 7** | [x] Graph · [x] BFS/DFS · [x] Thống kê Top 10 | `src/dothi_sach.cpp`, `src/thongke.cpp`, `src/goiysach.cpp`, `tests/test_tuan7.cpp` |
| **Tuần 8** | [x] CTDL mới tự tìm hiểu: Cây Đỏ-Đen · [x] Tích hợp menu · [x] Kiểm tra | `include/cay_do_den.h`, `src/cay_do_den.cpp`, `src/menu_tuan8.cpp`, `tests/test_tuan8.cpp`, `docs/ThietKe_Tuan8.md` |
| **Tuần 9** | [x] Unit test mở rộng · [x] Bảng so sánh · [x] User manual | `tests/test_tuan9.cpp`, `tests/benchmark_tuan9.cpp`, `docs/BangSoSanh_CTDL_Tuan9.md`, `docs/HuongDanSuDung.md` |
| **Tuần 10** | [ ] Báo cáo · [ ] Video · [ ] Slide · [ ] Nộp và ký | Hoàn thiện hồ sơ và sản phẩm nộp cuối kỳ |

## 10. Tài liệu và kiểm thử Tuần 9

- `tests/test_tuan9.cpp`: kiểm thử mở rộng, đối chiếu kết quả AVL/Red-Black, kiểm tra Hash Table và phân quyền.
- `tests/test_sao_luu.cpp`: kiểm tra sao lưu các file dữ liệu theo ngày.
- `tests/chaykiemthu.bat` / `tests/chaykiemthu.sh`: chạy toàn bộ bộ kiểm thử từ đăng nhập/CSV đến Tuần 9 và sao lưu theo ngày.
- `tests/benchmark_tuan9.cpp`: đo thời gian thêm và tìm kiếm của AVL, Red-Black Tree và Hash Table.
- `tests/benchmark_tuan9.bat` / `tests/benchmark_tuan9.sh`: chạy benchmark; kết quả xuất ra `data/ketqua_benchmark_tuan9.csv`.
- `docs/BangSoSanh_CTDL_Tuan9.md`: bảng so sánh độ phức tạp và nhận xét.
- `docs/HuongDanSuDung.md`: hướng dẫn biên dịch, chạy, đăng nhập, chức năng, dữ liệu, kiểm thử và benchmark.

**Lưu ý:** thời gian benchmark thay đổi theo máy, compiler và tải hệ thống. Hãy chạy benchmark trên máy dùng để demo và sử dụng kết quả CSV của máy đó trong báo cáo cuối cùng.

## 11. Mục tiêu điểm cộng

| Yêu cầu điểm cộng | Tiến độ |
|---|---|
| Đăng nhập và phân quyền | Đã triển khai, có kiểm thử |
| Xuất báo cáo CSV | Đã triển khai, có kiểm thử |
| Đo hiệu năng chi tiết | Đã có benchmark AVL/Red-Black/Hash Table; chạy trên máy demo để lấy số liệu riêng |
| Code sạch và unit test tự động | Đã có bộ test tự động đến Tuần 9; cần chạy lại trên máy nộp bài |

## 12. Tài liệu dự án

- [`docs/SRS.pdf`](docs/SRS.pdf): Đặc tả yêu cầu phần mềm.
- [`docs/Design.pdf`](docs/Design.pdf): Tài liệu thiết kế tổng thể.
- [`docs/sodolop.png`](docs/sodolop.png): Sơ đồ lớp/module.
- [`docs/ThietKe_Tuan8.md`](docs/ThietKe_Tuan8.md): Thiết kế và nguyên lý Cây Đỏ-Đen.
- [`docs/BangSoSanh_CTDL_Tuan9.md`](docs/BangSoSanh_CTDL_Tuan9.md): Bảng so sánh CTDL và ghi chú benchmark.
- [`docs/HuongDanSuDung.md`](docs/HuongDanSuDung.md): Hướng dẫn cài đặt, đăng nhập, chạy chức năng và kiểm thử.

Các ghi chú thiết kế theo từng tuần, sơ đồ xuất trùng định dạng và tài liệu demo riêng đã được gộp hoặc loại bỏ để tránh lặp nội dung. Checklist tiến độ chính được giữ tại README này.
