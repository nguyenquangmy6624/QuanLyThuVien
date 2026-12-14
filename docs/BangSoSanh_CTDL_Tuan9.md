# Bảng so sánh cấu trúc dữ liệu – Tuần 9

## 1. So sánh lý thuyết

| Cấu trúc | Chức năng trong project | Tìm kiếm | Thêm | Xóa | Ghi chú |
|---|---|---:|---:|---:|---|
| AVL | Quản lý sách theo ISBN | O(log n) | O(log n) | O(log n) | Cây nhị phân tìm kiếm tự cân bằng theo chiều cao |
| BST | In danh mục sách theo ISBN | Trung bình O(log n), xấu nhất O(n) | Trung bình O(log n), xấu nhất O(n) | Trung bình O(log n), xấu nhất O(n) | Có thể lệch nếu dữ liệu đầu vào có thứ tự |
| Hash Table (separate chaining) | Quản lý độc giả theo CMND/CCCD | Trung bình O(1), xấu nhất O(n) | Trung bình O(1), xấu nhất O(n) | Trung bình O(1), xấu nhất O(n) | Hiệu quả phụ thuộc hàm băm và hệ số tải |
| LinkedList | Danh sách phiếu mượn | O(n) | O(1) khi thêm đầu; thêm cuối tùy cách quản lý con trỏ | O(n) để tìm node cần xóa | Không truy cập ngẫu nhiên theo chỉ số |
| Dynamic Array | Lịch sử giao dịch | O(1) theo chỉ số; O(n) tìm theo nội dung | Cuối mảng trung bình O(1) | O(n) nếu xóa giữa/đầu | Có thể phải cấp phát và sao chép khi tăng dung lượng |
| Graph (danh sách kề) | Gợi ý sách cùng thể loại | BFS/DFS O(V + E) | Tùy thao tác xây dựng đồ thị | Tùy thao tác cập nhật đồ thị | V là số sách, E là số quan hệ cùng thể loại |
| Red-Black Tree | Cấu trúc mở rộng, tra cứu ISBN để đối chiếu AVL | O(log n) | O(log n) | O(log n) | Tự cân bằng bằng màu nút và phép quay |

## 2. Nhận xét

- AVL và Red-Black Tree đều bảo đảm chiều cao O(log n), phù hợp cho thao tác tìm kiếm theo khóa và cập nhật thường xuyên.
- Hash Table phù hợp tra cứu độc giả theo CMND/CCCD; trường hợp va chạm được xử lý bằng separate chaining.
- BST đơn giản nhưng có thể suy biến thành danh sách nếu thêm dữ liệu đã có thứ tự.
- LinkedList phù hợp khi cần thêm/xóa node linh hoạt; tìm kiếm vẫn phải duyệt tuần tự.
- Dynamic Array truy cập theo chỉ số nhanh và phù hợp lưu lịch sử cần duyệt tuần tự.
- Graph phù hợp biểu diễn quan hệ giữa sách cùng thể loại; BFS/DFS duyệt các đỉnh có liên quan.

## 3. Đo hiệu năng thực nghiệm

Chạy `tests/benchmark_tuan9.bat` hoặc `bash tests/benchmark_tuan9.sh`. Chương trình đo thời gian thêm và tìm kiếm trên cùng số lượng dữ liệu, sau đó ghi kết quả vào `data/ketqua_benchmark_tuan9.csv`.

Kết quả thời gian phụ thuộc máy tính, trình biên dịch, mức tối ưu và tải hệ thống. Vì vậy, cần ghi rõ số lượng dữ liệu và môi trường chạy; không xem một lần đo là kết luận tuyệt đối. Bảng độ phức tạp ở trên là phân tích lý thuyết, còn CSV là kết quả đo trên máy thực tế.

## 4. Biểu đồ benchmark mẫu

Hai biểu đồ dưới đây được tạo từ file CSV mẫu đo trong môi trường biên dịch hiện tại với 5.000 phần tử. Đây chỉ là số liệu tham khảo; khi chạy trên máy Windows của sinh viên, hãy thay bằng kết quả mới trong `data/ketqua_benchmark_tuan9.csv`.

![Thời gian thêm](bieudo_them_tuan9.png)

![Thời gian tìm kiếm](bieudo_timkiem_tuan9.png)
