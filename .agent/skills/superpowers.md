---
name: superpowers
description: >-
  Quy tắc kỹ thuật C/C++ hướng thủ tục 100%, quản lý bộ nhớ động con trỏ cấp 2 (int**),
  truyền con trỏ GameState*, tổ chức module và tuân thủ Google C++ Style Guide cho dự án Cờ Caro (Raylib).
---

# Superpowers Skill — Kỹ thuật C/C++ Hướng Thủ Tục (Cờ Caro Raylib)

Tài liệu này định nghĩa các quy chuẩn kỹ thuật **bắt buộc** cho toàn bộ mã nguồn của đồ án **Cờ Caro (Gomoku - 5 quân liên tiếp)** bằng C/C++ và thư viện **Raylib**. Mọi đoạn code được tạo hoặc chỉnh sửa phải tuân thủ nghiêm ngặt các quy tắc sau để đảm bảo chất lượng kỹ thuật và phục vụ bảo vệ vấn đáp môn Kỹ thuật Lập trình (KTLT).

---

## 1. Lập trình hướng thủ tục 100% (Strict Procedural Programming)

- **TUYỆT ĐỐI KHÔNG sử dụng OOP**:
  - Không dùng từ khóa `class`.
  - Không dùng kế thừa (`inheritance`), đa hình (`virtual`, `override`), đóng gói (`private`, `protected`, `public`).
  - Không viết hàm thành viên (member functions), constructor, destructor hay operator overloading bên trong `struct`.
- **Chỉ dùng `struct` dữ liệu thuần túy (POD / Plain Data)** kết hợp với các **hàm tự do (free functions)** xử lý trên dữ liệu đó.
- Ưu tiên dùng mảng thuần, con trỏ động (`new` / `delete[]`), `enum` và cấu trúc điều khiển cơ bản; hạn chế tối đa các container STL phức tạp cho cấu trúc cốt lõi của bàn cờ để thể hiện rõ năng lực làm chủ bộ nhớ C/C++.

---

## 2. Kỹ thuật C++ trọng tâm (Trọng điểm vấn đáp)

### 2.1. Cấp phát động bàn cờ bằng con trỏ cấp 2 (`int** board`)
- Bàn cờ kích thước `N x N` (mặc định `kDefaultBoardSize = 15`) **phải** được cấp phát động trên vùng nhớ Heap bằng con trỏ cấp 2 `int** board`:
  - Hàm cấp phát: `int** CreateBoard(int size);`
    - Cấp phát mảng con trỏ hàng: `int** board = new int*[size];`
    - Với từng hàng `i` từ `0` đến `size - 1`, cấp phát mảng cột: `board[i] = new int[size];` và khởi tạo toàn bộ ô về `kCellEmpty` (`0`).
  - Hàm giải phóng chuẩn xác, chống rò rỉ bộ nhớ (memory leak):
    - `void FreeBoard(int** board, int size);` (kèm quy ước gán `state->board = nullptr;` ngay sau khi gọi để tránh dangling pointer).
    - Kiểm tra `if (board == nullptr) return;`.
    - Giải phóng từng hàng trước: `for (int i = 0; i < size; ++i) { delete[] board[i]; }`.
    - Sau đó mới giải phóng mảng con trỏ gốc: `delete[] board;`.
- Mọi kịch bản thoát chương trình, khởi tạo lại kích thước bàn cờ mới hoặc reset toàn phần đều phải kiểm soát chặt vòng đời `CreateBoard` -> `FreeBoard`, đảm bảo **0 memory leak**.

### 2.2. Cấu trúc dữ liệu thuần túy `struct GameState`
Định nghĩa trong `src/caro_logic.h`, chỉ chứa dữ liệu:
- `int** board`: Con trỏ cấp 2 trỏ tới ma trận bàn cờ `board_size x board_size`.
- `int board_size`: Kích thước bàn cờ `N` (mặc định `15`).
- `int current_player`: Lượt chơi hiện tại (`kPlayerX = 1`, `kPlayerO = 2`).
- `int score_x`, `int score_o`, `int score_draw`: Điểm số tích lũy của X, O và số ván hòa.
- `GameStatus status`: Trạng thái ván đấu (`kStatusMenu`, `kStatusPlaying`, `kStatusWinX`, `kStatusWinO`, `kStatusDraw`).
- `GameMode mode`: Chế độ chơi (`kModePvP`, `kModePvE`).
- `GridPos last_move`: Tọa độ `(row, col)` của nước đi vừa đánh (`{-1, -1}` nếu chưa có nước đi).
- `GridPos winning_cells[5]`: Danh sách tọa độ 5 quân liên tiếp tạo nên chiến thắng.
- `int winning_count`: Số lượng quân thắng đã ghi nhận (`0` hoặc `5`).
- `MoveRecord* move_history` (hoặc mảng cố định `GridPos move_history[kMaxCells]`) & `int move_count`: Phục vụ tính năng **Đi lại (Undo)** và kiểm tra bàn cờ đầy (Hòa).
- Cấu hình bổ trợ thuần dữ liệu: `ThemeType theme`, `bool timer_enabled`, `float turn_time_limit`, `float turn_time_left`.

### 2.3. Truyền con trỏ `GameState* state` vào các hàm xử lý
- Mọi hàm thay đổi trạng thái trò chơi nhận con trỏ `GameState* state`:
  - `void InitGame(GameState* state, int board_size, GameMode mode);`
  - `void ResetMatch(GameState* state);`
  - `bool HandleMove(GameState* state, int row, int col);`
  - `bool CheckWin(GameState* state, int row, int col);`
  - `bool UndoMove(GameState* state);`
  - `void MakeAiMove(GameState* state);`
  - `void CleanupGame(GameState* state);`
- Các hàm chỉ đọc dữ liệu để hiển thị hoặc lưu file nhận `const GameState* state`:
  - `void DrawBoard(const GameState* state, const UiLayout* layout);`
  - `void DrawSidePanel(const GameState* state, const UiLayout* layout);`
  - `bool SaveScores(const GameState* state, const char* file_path);`
- Luôn kiểm tra `if (state == nullptr || state->board == nullptr)` ở đầu các hàm quan trọng để đảm bảo an toàn con trỏ.

---

## 3. Phân chia file & trách nhiệm module

Dự án được chia làm 4 cụm file rõ ràng trong thư mục `src/`:

| Module | File | Trách nhiệm chính |
| :--- | :--- | :--- |
| **Entry & Loop** | `src/main.cpp` | Khởi tạo cửa sổ Raylib, khởi tạo `GameState`, vòng lặp chính (Input -> Update -> Render), gọi `CleanupGame(&state)` trước `CloseWindow()`. Không chứa logic kiểm tra thắng hay chi tiết vẽ phức tạp. |
| **Game Logic & AI** | `src/caro_logic.h`, `src/caro_logic.cpp` | Định nghĩa `struct GameState`, `CreateBoard` / `FreeBoard`, `InitGame`, `HandleMove`, `UndoMove`, `CheckWin` (4 trục / 8 hướng), kiểm tra hòa, và thuật toán AI đánh với máy (`MakeAiMove`). |
| **UI & Rendering** | `src/caro_ui.h`, `src/caro_ui.cpp` | Định nghĩa bảng màu (Wood / Dark), tính toán layout (`UiLayout`), ánh xạ tọa độ chuột <-> ô cờ, vẽ bàn cờ, hover preview mờ, chấm nước vừa đánh, đường line phát sáng 5 quân thắng, và Side Panel. |
| **File Persistence** | `src/file_manager.h`, `src/file_manager.cpp` | Lưu và tải tỉ số (`data/scores.txt`), ghi nhận và đọc lịch sử các ván đấu (`data/match_history.txt`) bằng thao tác file thuần thủ tục. |

---

## 4. Tuân thủ Google C++ Style Guide

- **Quy ước đặt tên**:
  - Hàm: `PascalCase` — VD: `CreateBoard`, `FreeBoard`, `HandleMove`, `CheckWin`, `DrawBoard`.
  - Kiểu dữ liệu (`struct`, `enum`): `PascalCase` — VD: `GameState`, `GridPos`, `GameStatus`, `ThemeType`.
  - Biến cục bộ, tham số, trường của `struct`: `snake_case` — VD: `board_size`, `current_player`, `last_move`, `score_x`.
  - Hằng số & giá trị `enum`: `kPascalCase` — VD: `kDefaultBoardSize`, `kWinLength`, `kCellEmpty`, `kPlayerX`.
- **Header Guards**: Dùng `#ifndef` / `#define` / `#endif` theo đường dẫn dự án (VD: `CARO_SRC_CARO_LOGIC_H_`).
- **Includes**:
  - Trong `foo.cpp`, include `foo.h` đầu tiên, sau đó đến thư viện chuẩn C/C++, rồi thư viện bên thứ ba (`raylib.h`), cuối cùng là các header nội bộ khác.
  - Tuyệt đối không viết `using namespace std;` trong file `.h`.
- **Định dạng**:
  - Thụt lề **2 khoảng trắng (2 spaces)**, không dùng tab.
  - Dấu ngoặc nhọn mở `{` đặt cùng dòng với khai báo hàm, `if`, `for`, `while`, `struct`.
  - Độ dài dòng khuyến nghị tối đa 80–100 ký tự.
  - Biên dịch sạch không cảnh báo với `-Wall -Wextra`.
