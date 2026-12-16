---
name: graphify-docs
description: >-
  Quy tắc tự động duy trì và cập nhật tài liệu kiến trúc ARCHITECTURE.md bằng sơ đồ
  Mermaid.js (Call Graph từ main(), State Machine của ván cờ) và bảng tiến hóa 3 phiên bản Vibe Coding.
---

# Graphify Skill — Tự động Hóa Sơ đồ Kiến trúc (`ARCHITECTURE.md`)

Tài liệu này quy định việc xây dựng và **tự động cập nhật** file `ARCHITECTURE.md` ở thư mục gốc của dự án mỗi khi hoàn thành một phiên bản hoặc thay đổi kiến trúc hàm/trạng thái.

---

## 1. Thời điểm kích hoạt bắt buộc

Phải cập nhật `ARCHITECTURE.md` ngay sau khi:
- Khởi tạo khung dự án ban đầu.
- Hoàn thành **Version 1.0 (Core MVP)**.
- Hoàn thành **Version 2.0 (Pro UI & AI)**.
- Hoàn thành **Version 3.0 (Persistence & Polish)**.
- Có thay đổi đáng kể về danh sách hàm công khai trong `.h`, luồng gọi từ `main()`, hoặc trạng thái trong `GameStatus`.

---

## 2. Cấu trúc bắt buộc của `ARCHITECTURE.md`

File `ARCHITECTURE.md` phải luôn chứa đầy đủ 4 phần sau:

### Phần 1: Tổng quan kiến trúc hướng thủ tục & cấu trúc thư mục
- Nêu rõ cách tách biệt 4 module (`main.cpp`, `caro_logic`, `caro_ui`, `file_manager`) và luồng dữ liệu một chiều xoay quanh con trỏ `GameState* state`.

### Phần 2: Call Graph từ `main()` (Mermaid `flowchart TD`)
- Biểu diễn đầy đủ luồng gọi hàm khởi đầu từ `main()`:
  - **Nhánh Khởi tạo**: `main()` -> `InitWindow()` -> `InitGame(&state)` -> `CreateBoard(size)` & `LoadScores(&state)`.
  - **Nhánh Vòng lặp Game (`while (!WindowShouldClose())`)**:
    - Xử lý đầu vào & Logic: `HandleUiEvents(&state)` -> `HandleMove(&state, r, c)` -> `CheckWin(&state, r, c)`, `UndoMove(&state)`, `MakeAiMove(&state)`, `ResetMatch(&state)`.
    - Lưu trữ: `SaveMatchHistory(&state)` / `SaveScores(&state)` khi kết thúc ván.
    - Hiển thị: `BeginDrawing()` -> `DrawBoard(&state)` -> `DrawWinningLine(&state)` -> `DrawSidePanel(&state)` -> `EndDrawing()`.
  - **Nhánh Dọn dẹp**: `CleanupGame(&state)` -> `FreeBoard(state.board, state.board_size)` -> `CloseWindow()`.
- Nhóm các hàm bằng `subgraph` tương ứng với từng module (`main.cpp`, `caro_logic`, `caro_ui`, `file_manager`).

### Phần 3: State Machine của ván cờ (Mermaid `stateDiagram-v2`)
- Biểu diễn rõ vòng đời trạng thái `GameStatus`:
  - `MENU` (hoặc vào thẳng `PLAYING` kèm chọn chế độ)
  - `PLAYING` (lượt người chơi X / O)
  - `AI_THINKING` (khi ở chế độ PvE và đến lượt máy O)
  - `WIN_X` (X đạt 5 quân liên tiếp hoặc O hết giờ)
  - `WIN_O` (O đạt 5 quân liên tiếp hoặc X hết giờ)
  - `DRAW` (đầy bàn cờ `move_count == N * N` mà chưa ai thắng)
- Ghi rõ các điều kiện chuyển trạng thái (`Click ô hợp lệ`, `CheckWin == true`, `Hết giờ lượt`, `Bàn cờ đầy`, `Bấm Chơi mới`, `Bấm Undo`).

### Phần 4: Bảng tiến hóa 3 phiên bản Vibe Coding
- Bảng Markdown chuẩn theo dõi lộ trình từ V1.0 -> V2.0 -> V3.0 với các cột:
  - **Phiên bản**
  - **Tên gọi / Mục tiêu**
  - **Tính năng & UI/UX chính**
  - **Trọng tâm kỹ thuật C++ (Vấn đáp)**
  - **Trạng thái** (`Chưa bắt đầu`, `Đang thực hiện`, `Hoàn thành`)

---

## 3. Quy tắc cú pháp Mermaid.js an toàn

- Luôn dùng các loại sơ đồ được hỗ trợ chuẩn: `flowchart TD` / `flowchart LR` và `stateDiagram-v2`.
- **Luôn đặt nhãn node trong dấu ngoặc kép `"..."`** nếu nhãn chứa ký tự đặc biệt như `()`, `*`, `&`, `/`, `[` hoặc dấu hai chấm. Ví dụ: `A["InitGame(&state)"]` thay vì `A[InitGame(&state)]`.
- Không dùng thẻ HTML (`<br/>`, `<b>`) bên trong nhãn Mermaid; dùng văn bản ngắn gọn, trong sáng.
- Đảm bảo tên hàm trong sơ đồ **khớp 100%** với tên hàm thực tế trong các file `.h`/`.cpp`.
