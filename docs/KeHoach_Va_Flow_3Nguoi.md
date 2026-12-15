# Kế hoạch & Flow làm việc nhóm 3 người — Đề 07: Quản lý phòng và trạng thái sử dụng bằng BST

**Nguồn đề tài:** [CTDL_GT04..pdf](../CTDL_GT04..pdf) (Trang 7 — Đề 07)  
**Cấu trúc bắt buộc:** BST tự cài đặt với khóa là **số phòng** (`int`, nguyên dương); không dùng `std::map` hoặc `std::set` thay thế cây.

---

## 1. Flow làm việc của 3 người (Phân công & Phối hợp)

### Phân công vai trò
| Thành viên | Vai trò chính | Các chức năng & module phụ trách |
| :--- | :--- | :--- |
| **Người 1** | **Core BST & Data Model** | - Thiết kế `Room.h` (`struct Room`: số phòng $> 0$, loại phòng, sức chứa $> 0$, đơn giá $\ge 0$, trạng thái Trống / Đang sử dụng).<br>- Cài đặt lớp `RoomBST` (`RoomBST.h`, `RoomBST_Core.cpp`) bằng con trỏ `BinaryNode* root`.<br>- Chức năng 1: Thêm (chặn trùng số phòng), Sửa (giữ nguyên khóa, kiểm tra đơn giá $\ge 0$, sức chứa $> 0$), Xóa (đủ 4 ca: nút lá, 1 con, 2 con, nút gốc; chặn xóa phòng đang sử dụng).<br>- Chức năng 2: Tra cứu phòng theo số phòng.<br>- Bộ đếm số phép so sánh (`compareCount`) và hàm tính chiều cao `height()` của cây. |
| **Người 2** | **Truy vấn, Thống kê, File I/O & Cân bằng** | - Chức năng 4: Liệt kê phòng theo số tăng dần bằng duyệt **In-order**.<br>- Chức năng 5: Tìm các phòng trống có số thuộc đoạn `[L, R]` và đủ sức chứa yêu cầu (cắt tỉa nhánh BST).<br>- Chức năng 6: Thống kê số phòng theo loại, tỷ lệ đang sử dụng, các phòng có đơn giá thấp nhất.<br>- Chức năng 7: Lưu/nạp dữ liệu từ file; **xây dựng lại cây cân bằng** từ dãy In-order (Chia để trị).<br>- Đo chiều cao `h` và số phép so sánh trên cùng tập truy vấn **trước và sau** khi xây lại cây.<br>- Phần mở rộng (đã chọn): **Lưu nhật ký nhận/trả phòng** (`RoomLog`: ghi nhận lịch sử Check-in/Check-out theo thời gian, xem toàn bộ hoặc lọc theo số phòng, lưu/nạp file nhật ký). |
| **Người 3** | **Nghiệp vụ, Giao diện CLI, Kiểm thử & Báo cáo** | - Chức năng 3: Nghiệp vụ **Nhận phòng / Trả phòng** (cập nhật trạng thái; từ chối thao tác không phù hợp trạng thái hiện tại).<br>- Giao diện Menu CLI (`main.cpp`) & kiểm tra dữ liệu nhập.<br>- Bộ test tự động (`tests/test_bst.cpp`): cây rỗng, 1 nút, xóa lá/1 con/2 con/gốc, cấm xóa phòng đang dùng, nhập số phòng tăng dần gây lệch $O(n)$, đoạn `[L, R]` không có kết quả.<br>- Tổng hợp báo cáo kỹ thuật (`BaoCao_De07_BST.md`). |

### Quy trình phối hợp 4 giai đoạn
```text
[Giai đoạn 1: Chốt Header & Format] (Cả 3 người)
   ├── Thống nhất Room.h, RoomBST.h, định dạng file rooms.txt
   ▼
[Giai đoạn 2: Phát triển song song]
   ├── Người 1: Room.h + RoomBST_Core.cpp (insert, update, remove, find, height, makeEmpty)
   ├── Người 2: RoomBST_Query.cpp (inOrder, rangeSearch, stats, fileIO, rebuildBalanced) + Mở rộng
   └── Người 3: RoomManager.h/.cpp + main.cpp + Bộ dữ liệu & test_bst.cpp
   ▼
[Giai đoạn 3: Tích hợp & Đo kiểm]
   ├── Ghép code, chạy test_bst.cpp
   └── Đo chiều cao h & số phép so sánh trước/sau rebuild (trường hợp nhập tăng dần O(n))
   ▼
[Giai đoạn 4: Hoàn thiện tài liệu]
   └── Viết BaoCao_De07_BST.md & rà soát giải phóng bộ nhớ (makeEmpty)
```

---

## 2. Kiến thức sử dụng từ thư mục `!Lessons`

1. **`Chuong 00-Nhac_lai_C++.pdf` & `Chuong 00-Nhac_lai_Struct_Class.pdf`**
   - `struct`, `class`, tách `.h`/`.cpp`, con trỏ, cấp phát động `new`/`delete`, truyền tham chiếu con trỏ (`BinaryNode*& t`), `fstream`.
2. **`Chuong 1-Phan tich thuat toan.pdf`**
   - Phân tích độ phức tạp theo chiều cao $h$: $O(h)$, trung bình $O(\log n)$ và trường hợp suy biến $O(n)$ khi chèn số phòng tăng dần.
3. **`Chuong 2-Vector.pdf`**
   - Lưu dãy In-order để dựng lại cây cân bằng, lưu kết quả truy vấn `[L, R]` và danh sách phòng đơn giá thấp nhất.
4. **`Chuong 5-Cay và Cay nhi phan.pdf`**
   - Nút gốc, nút lá, chiều cao cây (`height`), duyệt In-order và Post-order (giải phóng cây trong `makeEmpty`).
5. **`Chuong 6-Cay nhi phan tim kiem.pdf`**
   - Cấu trúc `BinarySearchTree` (`BinaryNode`, `root`), `insert`, `contains`/search, `findMin`, `remove` (lá, 1 con, 2 con), và bài toán tìm các nút trong khoảng $[k_1; k_2]$.
6. **`Chuong 11-Cac ky thuat thiet ke thuat toan_v1.pdf`**
   - Kỹ thuật **Chia để trị** để dựng lại cây BST cân bằng từ mảng In-order đã sắp xếp trong $O(n)$.
7. **`Chuong 8-Bang bam.pdf` / `Chuong 3-Danh sach lien ket.pdf`** *(nếu chọn mở rộng chỉ mục loại phòng)*
   - Cài đặt chỉ mục phụ bằng bảng băm nối kết tự viết.

---

## 3. Cấu trúc thư mục & file dự kiến trong `11. Day 11 - BTL`

```text
Inclass/11. Day 11 - BTL/
├── CTDL_GT04..pdf
└── De07_QuanLyPhong_BST/
    ├── docs/
    │   ├── KeHoach_Va_Flow_3Nguoi.md   <-- Kế hoạch & flow (file này)
    │   └── BaoCao_De07_BST.md          <-- Báo cáo thuật toán & bảng đo thực nghiệm
    ├── src/                            <-- (Chờ confirm trước khi tạo)
    │   ├── Room.h
    │   ├── RoomBST.h
    │   ├── RoomBST_Core.cpp            <-- Người 1
    │   ├── RoomBST_Query.cpp           <-- Người 2
    │   ├── (Module mở rộng)            <-- Người 2
    │   ├── RoomManager.h / .cpp        <-- Người 3
    │   └── main.cpp                    <-- Người 3
    ├── data/
    │   ├── rooms.txt
    │   └── rooms_sorted.txt
    └── tests/
        └── test_bst.cpp
```
