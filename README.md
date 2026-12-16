# Cờ Caro (Gomoku - 5 Quân Liên Tiếp) — Raylib C/C++

Đồ án môn **Kỹ thuật Lập trình (KTLT)** xây dựng game **Cờ Caro (Gomoku)** bằng ngôn ngữ **C/C++ theo phong cách lập trình hướng thủ tục 100%** kết hợp giao diện đồ họa **Raylib**.

## Cấu trúc thư mục

```text
KTLT-BTL/
├── .agent/skills/          # 4 bộ quy tắc & kỹ năng phát triển (Superpowers, UI/UX, Agent, Graphify)
│   ├── superpowers.md
│   ├── ui-ux-pro-max.md
│   ├── agent-workflow.md
│   └── graphify-docs.md
├── AGENTS.md               # Tệp quy tắc gốc liên kết 4 skill
├── ARCHITECTURE.md         # Tài liệu kiến trúc tự động cập nhật bằng Mermaid.js
├── CMakeLists.txt          # Cấu hình build CMake (tự tìm Raylib hoặc FetchContent)
├── Makefile                # Cấu hình build nhanh cho MinGW / Raylib w64devkit
├── src/
│   ├── main.cpp            # Điểm vào chương trình & vòng lặp chính Raylib
│   ├── caro_logic.h/.cpp   # Quản lý int** board, GameState, kiểm tra thắng 4 trục, AI
│   ├── caro_ui.h/.cpp      # Giao diện Wood/Dark, Auth, hover preview, line thắng phát sáng, Side Panel
│   └── file_manager.h/.cpp # Đăng ký / Đăng nhập và lưu tỉ số người chơi (data/users.txt)
├── web/
│   ├── index.html          # Bản giao diện Web HTML5 (Trang chính, Sảnh Đấu, Bàn cờ)
│   ├── style.css           # Stylesheet 2 theme Gỗ Cổ Điển / Dark Mode
│   └── app.js              # Logic Cờ Caro V1.0 + Đăng nhập / Kết bạn / Tìm phòng
├── run-web.bat             # Nhấp đúp để chạy nhanh bản Web tại http://127.0.0.1:8000
└── data/                   # Dữ liệu lưu trữ tài khoản & tỉ số (bản C++)
```

## Chạy nhanh bản Web HTML5 (Không cần cài trình biên dịch)

- **Cách 1 (Khuyên dùng):** Nhấp đúp file `run-web.bat` -> trình duyệt tự mở `http://127.0.0.1:8000`.
- **Cách 2:** Nhấp đúp trực tiếp file `web/index.html` bằng Chrome / Edge.

## Hướng dẫn Build & Chạy bản C++ Raylib (Windows)

### Cách 1: Dùng CMake (Khuyến nghị — tự tải Raylib nếu chưa có)
```powershell
cmake -B build
cmake --build build --config Release
.\build\caro_game.exe
```
*(Nếu dùng Visual Studio generator, file chạy nằm ở `.\build\Release\caro_game.exe`.)*

### Cách 2: Dùng Makefile với bộ cài Raylib chính thức (`C:\raylib\w64devkit`)
```powershell
mingw32-make
mingw32-make run
```

### Cách 3: Dùng MSYS2 (`UCRT64` / `MinGW64` đã cài gói `raylib`)
```bash
make USE_SYSTEM_RAYLIB=1
./build/caro_game.exe
```
