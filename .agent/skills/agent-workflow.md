---
name: agent-workflow
description: >-
  Quy trình làm việc và chuẩn giải thích thuật toán bằng tiếng Việt sư phạm (cấp phát động int**,
  duyệt 8 hướng / 4 trục kiểm tra thắng, quy trình phát triển theo 3 phiên bản) để cả nhóm
  nắm vững kiến thức khi bảo vệ đồ án Kỹ thuật Lập trình.
---

# Agent Skill — Quy trình Phát triển & Giải thích Kiến thức Bảo vệ Đồ án

Tài liệu này hướng dẫn cách AI cộng tác với nhóm sinh viên trong suốt quá trình viết code, chú thích (comment) và giải thích thuật toán cho đồ án **Cờ Caro (Gomoku - Raylib C/C++)**.

---

## 1. Nguyên tắc viết Comment tiếng Việt sư phạm

- Mọi hàm quan trọng đều có comment đầu hàm ngắn gọn nêu rõ: **Mục đích**, **Tham số**, và **Giá trị trả về**.
- Comment tập trung giải thích **"TẠI SAO làm như vậy"** và **cơ chế bộ nhớ / thuật toán**, không chú thích thừa những dòng hiển nhiên (như `i++ // tang i`).
- Ngôn ngữ tiếng Việt chuẩn xác, mạch lạc, dùng đúng thuật ngữ môn Kỹ thuật Lập trình (Stack, Heap, con trỏ cấp 2, rò rỉ bộ nhớ, con trỏ treo, vector hướng, độ phức tạp thời gian).

---

## 2. Hai chủ đề BẮT BUỘC giải thích tường minh trong mã nguồn

### 2.1. Cấp phát động và giải phóng con trỏ cấp 2 (`int** board`)
Tại `CreateBoard` và `FreeBoard` trong `src/caro_logic.cpp`, **luôn có comment tiếng Việt giải thích trực quan kèm sơ đồ bộ nhớ ASCII**:

```text
  [STACK]                  [HEAP - Mảng con trỏ hàng]         [HEAP - Dữ liệu từng hàng]
  board (int**) ---------> board[0] (int*) -----------------> [0, 0, 0, ..., 0] (N phần tử int)
                           board[1] (int*) -----------------> [0, 0, 0, ..., 0] (N phần tử int)
                           ...
                           board[N-1] (int*) ---------------> [0, 0, 0, ..., 0] (N phần tử int)
```

Cần nêu bật 3 ý trọng tâm để trả lời câu hỏi vấn đáp:
1. **Lý do dùng `int**` thay vì mảng tĩnh `int board[15][15]`**: Cho phép cấp phát kích thước `N x N` linh hoạt lúc chạy (runtime) trên vùng nhớ Heap rộng lớn và rèn luyện kỹ thuật quản lý con trỏ động.
2. **Thứ tự giải phóng bắt buộc trong `FreeBoard`**: Phải giải phóng từng mảng hàng `delete[] board[i]` **trước**, sau đó mới `delete[] board`. Nếu làm ngược lại sẽ làm mất địa chỉ các hàng con gây **rò rỉ bộ nhớ (memory leak)**.
3. **Chống con trỏ treo (Dangling Pointer)**: Sau khi gọi `FreeBoard(state->board, state->board_size)`, luôn gán `state->board = nullptr;` để tránh truy cập vùng nhớ đã thu hồi.

### 2.2. Giải thuật duyệt 8 hướng gom thành 4 trục (`CheckWin`)
Tại `CheckWin` trong `src/caro_logic.cpp`, **luôn có comment tiếng Việt giải thích rõ bảng hướng và cách gom 8 hướng thành 4 trục**:

- Từ ô vừa đánh `(row, col)`, để kiểm tra xem có đủ 5 quân liên tiếp cùng phe không, ta chỉ cần xét **4 trục đi qua ô đó** (tương ứng **8 hướng** ngược chiều nhau):
  1. **Trục Ngang (`—`)**: hướng phải `(dr = 0, dc = +1)` và hướng trái `(0, -1)`.
  2. **Trục Dọc (`|`)**: hướng xuống `(dr = +1, dc = 0)` và hướng lên `(-1, 0)`.
  3. **Trục Chéo chính (`\`)**: hướng xuống-phải `(dr = +1, dc = +1)` và lên-trái `(-1, -1)`.
  4. **Trục Chéo phụ (`/`)**: hướng xuống-trái `(dr = +1, dc = -1)` và lên-phải `(-1, +1)`.
- Biểu diễn gọn bằng 2 mảng hằng số:
  - `const int kDeltaRow[4] = {0, 1, 1, 1};`
  - `const int kDeltaCol[4] = {1, 0, 1, -1};`
- **Cách đếm và lưu 5 quân chiến thắng**:
  - Với mỗi trục `d` từ `0` đến `3`:
    - Bắt đầu từ chính ô `(row, col)` (đã có `1` quân).
    - Đi xuôi theo `(+kDeltaRow[d], +kDeltaCol[d])` khi còn trong biên bàn cờ và ô cùng giá trị `player`.
    - Đi ngược theo `(-kDeltaRow[d], -kDeltaCol[d])` tương tự.
    - Nếu tổng số quân liên tiếp `>= 5`: lưu lại tọa độ 5 quân thẳng hàng liên tiếp (theo thứ tự từ đầu này sang đầu kia của đoạn thắng) vào `state->winning_cells[0..4]`, đặt `state->winning_count = 5` và trả về `true`.
- **Phân tích hiệu năng (để trả lời vấn đáp)**:
  - Thay vì duyệt toàn bộ bàn cờ $O(N^2)$ sau mỗi nước đánh, thuật toán chỉ kiểm tra cục bộ quanh nước đi mới nhất `(row, col)` với tối đa 4 bước mỗi hướng $\Rightarrow$ độ phức tạp **hằng số $O(1)$**.

---

## 3. Quy trình triển khai theo từng phiên bản (Iterative Workflow)

Mỗi khi thực hiện một phiên bản (Version 1.0, Version 2.0, Version 3.0), AI thực hiện theo đúng 5 bước:
1. **Xác nhận phạm vi**: Tóm tắt ngắn gọn các tính năng sẽ làm trong phiên bản đó và các file sẽ tác động.
2. **Viết code chuẩn Superpowers + UI/UX Pro Max**: Đảm bảo 100% hướng thủ tục, đúng Google C++ Style, comment tiếng Việt rõ ràng.
3. **Kiểm tra biên dịch & rà soát bộ nhớ**: Build thử (nếu môi trường có compiler + Raylib) và rà soát thủ công mọi điểm cấp phát/giải phóng con trỏ.
4. **Cập nhật tài liệu Graphify**: Cập nhật `ARCHITECTURE.md` (Call Graph, State Machine, bảng tiến hóa phiên bản).
5. **Tóm tắt kiến thức vấn đáp**: Cuối mỗi phiên bản, liệt kê 2–3 câu hỏi vấn đáp điển hình cùng gợi ý trả lời ngắn gọn để cả nhóm ôn tập ngay.
