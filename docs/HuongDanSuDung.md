# HƯỚNG DẪN SỬ DỤNG – QUẢN LÝ THƯ VIỆN

## 1. Giới thiệu

Chương trình quản lý thư viện viết bằng C++11, chạy trên cửa sổ Terminal/Console của Windows. Dữ liệu được lưu bằng file nhị phân `.dat` và file văn bản `.txt`; chương trình không sử dụng cơ sở dữ liệu.

## 2. Yêu cầu môi trường

- Windows 10/11.
- Visual Studio Code.
- MinGW-w64/G++ đã cài và có trong PATH.
- Mở đúng thư mục gốc `QuanLyThuVien` trong VS Code.

Kiểm tra trình biên dịch:

```powershell
g++ --version
```

## 3. Biên dịch và chạy

Mở **Terminal → New Terminal** tại thư mục project, chạy:

```powershell
.\build.bat
```

Nếu biên dịch thành công, chương trình được chạy tại `build/QuanLyThuVien.exe` theo cấu hình build.bat.

Nếu gặp `Permission denied` khi liên kết file EXE:
1. Thoát chương trình đang chạy và đóng cửa sổ Terminal đang giữ tiến trình.
2. Mở Task Manager, kiểm tra và kết thúc tiến trình `QuanLyThuVien.exe` nếu còn chạy.
3. Chạy lại `.\build.bat` (gõ chính xác `.\build.bat`).
4. Nếu vẫn lỗi, xóa riêng file `build/QuanLyThuVien.exe` sau khi chắc chắn chương trình đã đóng, rồi biên dịch lại.

## 4. Đăng nhập và phân quyền

Chương trình có các vai trò được khai báo trong module phân quyền:

- **Admin:** có toàn quyền theo kiểm tra quyền của chương trình.
- **Thủ thư:** thực hiện nghiệp vụ thư viện, thống kê và xuất CSV; không có quyền thao tác lưu trữ trực tiếp.
- **Độc giả:** chỉ được tra cứu sách.

Nếu chạy lần đầu và chưa có `data/taikhoan.dat`, chương trình tự tạo tài khoản demo: `admin / Admin123!`, `thuthu / ThuThu123!`, `docgia / DocGia123!`. Hãy đổi mật khẩu sau khi đăng nhập lần đầu. File tài khoản không được đưa lên Git.

## 5. Các nhóm chức năng chính

1. **Quản lý sách:** thêm, sửa, xóa, tìm theo ISBN, in danh mục theo ISBN và tìm theo tiền tố tên.
2. **Quản lý độc giả:** thêm, sửa, xóa, tìm theo CMND/CCCD và thống kê loại thẻ.
3. **Mượn – trả sách:** lập phiếu mượn, kiểm tra độc giả/sách/ngày/số lượng, trả sách và tính phạt quá hạn.
4. **Thống kê – báo cáo:** thống kê theo tháng, thể loại, độc giả; xem Top 10 sách/độc giả và xuất báo cáo.
5. **Gợi ý sách:** tìm sách cùng thể loại bằng BFS/DFS và chức năng liên quan được tích hợp trong menu.
6. **Lưu trữ và sao lưu:** Admin chọn menu 6 để sao lưu các file `.dat` theo ngày vào `data/saoluu/`.
7. **Cây Đỏ-Đen:** mở mục 12 để thêm, tìm, xóa, duyệt cây, kiểm tra tính chất cân bằng và so sánh với AVL.
8. **Xuất CSV:** xuất dữ liệu được phép theo vai trò đăng nhập.

Tên và số thứ tự menu có thể thay đổi theo phiên bản; hãy đọc lựa chọn hiển thị trực tiếp trên Console.

## 6. Dữ liệu và sao lưu

- File `.dat` nằm trong thư mục `data/` là dữ liệu lưu trữ của chương trình.
- Log và báo cáo văn bản được ghi trong các thư mục/tệp tương ứng dưới `data/`.
- Admin chọn menu `6. Luu tru va sao luu du lieu` để sao lưu. File được tạo trong `data/saoluu/` với hậu tố ngày, ví dụ `sach_20261214.dat`.
- Bản sao lưu gồm sách, độc giả, phiếu mượn, lịch sử giao dịch và file tài khoản nếu file tài khoản tồn tại.
- Trước khi thử nghiệm thêm/xóa hàng loạt, hãy sao chép thư mục `data/` sang nơi khác.

Không xóa hoặc sửa trực tiếp file `.dat` khi chương trình đang chạy.

## 7. Chạy kiểm thử tự động

Tại Terminal PowerShell:

```powershell
.\tests\chaykiemthu.bat
```

Khi tất cả kiểm thử thành công, cuối màn hình hiển thị `TAT CA KIEM THU TU TINH NANG DEN TUAN 9 DA DAT.` (nếu tất cả 10 nhóm kiểm thử đều thành công).. Bộ test cũng kiểm tra sao lưu dữ liệu theo ngày. Nếu một test thất bại, ghi lại tên test và thông báo lỗi trước khi sửa mã nguồn.

## 8. Đo hiệu năng và bảng so sánh

Chạy benchmark:

```powershell
.\tests\benchmark_tuan9.bat
```

Có thể truyền số lượng bản ghi, ví dụ:

```powershell
.\build\benchmark_tuan9.exe 20000
```

Kết quả được lưu ở `data/ketqua_benchmark_tuan9.csv`. Mở CSV bằng Excel hoặc LibreOffice để xem. Bảng phân tích lý thuyết nằm ở `docs/BangSoSanh_CTDL_Tuan9.md`.

## 9. Lưu ý khi demo

- Dùng dữ liệu mẫu có sẵn; không chạy thao tác xóa trên dữ liệu thật khi demo.
- Kiểm tra chương trình đã đóng trước khi biên dịch lại để tránh lỗi file EXE đang bị khóa.
- Nên chạy bộ kiểm thử trước buổi trình bày.
- Thời gian benchmark có thể khác nhau giữa các máy; báo cáo cả cấu hình máy và số lượng dữ liệu đã đo.
