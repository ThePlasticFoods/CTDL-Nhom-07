# Báo cáo Bài tập lớn — Đề 07: Quản lý phòng và trạng thái sử dụng bằng BST

## 1. Kiến trúc & Phân công 3 thành viên

Dự án đặt tại `Inclass/11. Day 11 - BTL/CTDL-Nhom-07/`, tổ chức theo mô hình tách biệt giao diện (`.h`) và cài đặt (`.cpp`):

* **Nguyễn Việt Cường — A52347 (`Room.h`, `RoomBST.h`, `RoomBST_Core.cpp`):**
  * Cấu trúc `Room` (khóa `roomNumber > 0`, `roomType`, `capacity > 0`, `price >= 0`, `isOccupied`).
  * Cây `RoomBST` tự cài đặt bằng con trỏ `BinaryNode* root` (không dùng `std::map`/`std::set`).
  * Các thao tác lõi: `insert` (chặn trùng khóa), `update` (giữ nguyên khóa), `remove` (đủ 4 trường hợp: nút lá, 1 con, 2 con, nút gốc; chặn xóa phòng đang sử dụng), `find`, `height`, `makeEmpty` (Post-order), đếm số phép so sánh.
* **Nguyễn Tuấn Tú — A52276 (`RoomBST_Query.cpp`, `RoomLog.h/.cpp`):**
  * Duyệt `In-order` liệt kê phòng tăng dần; `rangeSearch` tìm phòng trống thuộc `[L, R]` đủ sức chứa.
  * Thống kê: số phòng theo loại, tỷ lệ đang sử dụng, danh sách phòng đơn giá thấp nhất.
  * Lưu/nạp file dữ liệu (`rooms.txt`) và `rebuildBalanced()` dựng lại cây cân bằng từ dãy In-order bằng Chia để trị.
  * **Phần mở rộng (Phương án A):** `RoomLog` — Lưu nhật ký nhận/trả phòng (`NHAN_PHONG` / `TRA_PHONG` kèm thời gian thực và ghi chú), hỗ trợ lọc theo số phòng và lưu/nạp file nhật ký.
* **Trần Lâm Bách — A53643 (`RoomManager.h/.cpp`, `main.cpp`, `tests/test_bst.cpp`, `docs/`):**
  * Điều phối nghiệp vụ `checkIn` / `checkOut` tự động ghi nhật ký vào `RoomLog`.
  * Giao diện Menu CLI, bộ kiểm thử tự động và tổng hợp báo cáo.

---

## 2. Kiến thức áp dụng từ `!Lessons`

1. **Chương 00 (C++, Struct & Class):** `struct`/`class`, tách `.h`/`.cpp`, con trỏ, cấp phát động `new`/`delete`, truyền tham chiếu `BinaryNode*& t`, `fstream`.
2. **Chương 1 (Phân tích thuật toán):** Phân tích độ phức tạp theo chiều cao $h$ ($O(h)$), trung bình $O(\log n)$ và suy biến $O(n)$.
3. **Chương 2 (Vector):** Lưu dãy In-order để tái tạo cây cân bằng, lưu kết quả truy vấn `[L, R]`, lưu danh sách `LogEntry`.
4. **Chương 5 & Chương 6 (Cây nhị phân & BST):** `BinaryNode`, duyệt In-order, Post-order (`makeEmpty`), `insert`, `findMin`, `remove`, truy vấn đoạn $[L, R]$.
5. **Chương 11 (Chia để trị):** Dựng lại cây BST cân bằng từ mảng In-order đã sắp xếp trong $O(n)$.

---

## 3. Phân tích độ phức tạp theo chiều cao $h$

* `insert`, `find`, `remove`, `update`: $O(h)$ — đạt $O(\log n)$ khi cây cân bằng, suy biến $O(n)$ khi chèn số phòng tăng dần ($h = n - 1$).
* `getAllInOrder`, `computeStats`, `rebuildBalanced`: $O(n)$.
* `findAvailableInRange(L, R)`: $O(h + k)$ với $k$ là số nút trong đoạn $[L, R]$ nhờ cắt tỉa nhánh.

---

## 4. Kết quả kiểm thử & Thực nghiệm (biên dịch `-Wall -Wextra -Werror`)

Chạy `tests/test_bst.cpp` cho kết quả **5/5 nhóm test PASS**:
1. `testEmptyAndSingleNode`: Cây rỗng ($h = -1$), cây 1 nút ($h = 0$), xóa nút duy nhất.
2. `testValidationAndDuplicates`: Chặn đơn giá âm, sức chứa $\le 0$, số phòng $\le 0$, trùng khóa; sửa giữ nguyên khóa.
3. `testCheckInOutDeleteAndLogExtension`: Từ chối check-in/out sai trạng thái; chặn xóa phòng đang sử dụng (`REMOVE_OCCUPIED`); xóa lá/1 con/2 con/gốc; ghi, lọc và lưu/nạp nhật ký `RoomLog`.
4. `testRangeSearchStatsAndFileIO`: Tìm phòng trống trong `[L, R]` đủ sức chứa, khoảng `[900, 999]` rỗng, thống kê, lưu/nạp file.
5. `testWorstCaseSkewedAndRebuildBenchmark` ($N = 63$ phòng nhập tăng dần, chạy 63 lần `findRoom` + 10 lần `findAvailableInRange(200, 400, 2)`):

| Trạng thái cây ($N = 63$ tăng dần) | Chiều cao $h$ | Tổng số phép so sánh khóa |
| :--- | :---: | :---: |
| **Trước `rebuildBalanced()`** (cây lệch $O(n)$) | **62** | **5632** |
| **Sau `rebuildBalanced()`** (cây cân bằng) | **5** | **1433** |

$\Rightarrow$ Chiều cao giảm từ **62 xuống 5**, tổng số phép so sánh giảm **~74.6%**.

---

## 5. Hướng dẫn biên dịch và chạy

Tại `CTDL-Nhom-07/src/`:
```powershell
# Biên dịch bằng g++
g++ -std=c++17 -Wall -Wextra -Werror RoomBST_Core.cpp RoomBST_Query.cpp RoomLog.cpp RoomManager.cpp main.cpp -o main.exe
.\main.exe

# Hoặc biên dịch bằng MSVC trong Command Prompt (cmd)
cl /EHsc /std:c++17 *.cpp /Fe:main.exe && main
```

Tại `CTDL-Nhom-07/tests/`:
```powershell
# Biên dịch bằng g++
g++ -std=c++17 -Wall -Wextra -Werror ..\src\RoomBST_Core.cpp ..\src\RoomBST_Query.cpp ..\src\RoomLog.cpp ..\src\RoomManager.cpp test_bst.cpp -o test_bst.exe
.\test_bst.exe

# Hoặc biên dịch bằng MSVC trong Command Prompt (cmd)
cl /EHsc /std:c++17 ..\src\RoomBST_Core.cpp ..\src\RoomBST_Query.cpp ..\src\RoomLog.cpp ..\src\RoomManager.cpp test_bst.cpp /Fe:test_bst.exe && test_bst
```
