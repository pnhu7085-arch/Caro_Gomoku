# Kiến trúc Dự án Cờ Caro (Gomoku - Raylib C/C++ & Web HTML5)

> Tài liệu này được duy trì tự động theo quy chuẩn **Graphify Skill** (`.agent/skills/graphify-docs.md`).
> Trạng thái hiện tại: **Hoàn thành Version 1.0 (Core Gameplay + Tạo tài khoản / Đăng nhập + Giao diện HTML5 & Raylib C++)**.

---

## 1. Tổng quan Kiến trúc Hướng Thủ Tục (Version 1.0)

Dự án được triển khai song song và đồng bộ logic 1-1:
- **Lõi C/C++ Raylib (`src/`)** — Tuân thủ **100% lập trình hướng thủ tục** (không `class`, không hàm thành viên trong `struct`), quản lý bàn cờ `15x15` bằng con trỏ cấp 2 `int** board` (`CreateBoard` / `FreeBoard`) và truyền `GameState* state` qua toàn bộ 4 module.
- **Bản Web HTML5 (`web/`)** — Mở trực tiếp `web/index.html` trên trình duyệt (không cần biên dịch), đồng bộ hoàn toàn luồng Tạo tài khoản / Đăng nhập, bàn cờ `15x15`, thuật toán duyệt 4 trục hỗ trợ **Luật chặn 2 đầu / Không chặn**, và 2 theme Gỗ Cổ Điển / Dark Mode.

| Module | File | Vai trò trong Version 1.0 |
| :--- | :--- | :--- |
| **Entry & Loop** | `src/main.cpp` | Khởi tạo cửa sổ Raylib, `InitGame(&state, 15, kModePvP)`, vòng lặp Auth/Game, `SaveAccountScores` & `CleanupGame(&state)` trước khi thoát. |
| **Game Logic** | `src/caro_logic.h/.cpp` | `CreateBoard`, `FreeBoard`, `InitGame`, `ResetMatch`, `HandleMove`, `CheckWin` (4 trục / 8 hướng + tùy chọn chặn 2 đầu), `ToggleBlockTwoEndsRule`, `ToggleTheme`, `SetLoggedInUser`, `LogoutUser`, `CleanupGame`. |
| **UI & Rendering** | `src/caro_ui.h/.cpp` | `GetThemePalette`, `ComputeUiLayout`, `InitAuthForm`, `UpdateAuthScreen`, `DrawAuthScreen`, `HandleGameUiEvents`, `DrawBoard`, `DrawWinningLine`, `DrawSidePanel`. |
| **Auth & Storage** | `src/file_manager.h/.cpp` | `IsValidCredentialText`, `RegisterAccount`, `LoginAccount`, `SaveAccountScores` (lưu bền vững trong `data/users.txt`). |
| **Web HTML5** | `web/index.html`, `web/style.css`, `web/app.js` | Giao diện web đầy đủ tiếng Việt: Trang chính (Landing) -> Modal `<dialog>` Đăng nhập / Đăng ký -> Sảnh Đấu (Chọn chế độ, Tìm & Tạo phòng, Kết bạn & Thách đấu, Hồ sơ) -> Bàn cờ 15×15 (hover preview, chấm nước cuối, SVG glowing win line, công tắc Luật chặn 2 đầu & Reset). |

---

## 2. Call Graph từ `main()` (Version 1.0 Thực tế)

```mermaid
flowchart TD
    subgraph MainModule["src/main.cpp"]
        M["main()"]
        Loop["Game Loop: while (!WindowShouldClose())"]
    end

    subgraph LogicModule["src/caro_logic.h/.cpp"]
        InitG["InitGame(GameState* state, 15, kModePvP)"]
        CreateB["CreateBoard(int size) -> int**"]
        ResetM["ResetMatch(GameState* state)"]
        HandleM["HandleMove(GameState* state, int r, int c)"]
        CheckW["CheckWin(GameState* state, int r, int c)"]
        TogRule["ToggleBlockTwoEndsRule(GameState* state)"]
        TogTheme["ToggleTheme(GameState* state)"]
        SetUser["SetLoggedInUser(GameState* state, username)"]
        LogoutU["LogoutUser(GameState* state)"]
        CleanG["CleanupGame(GameState* state)"]
        FreeB["FreeBoard(int** board, int size)"]
    end

    subgraph UiModule["src/caro_ui.h/.cpp"]
        InitAuth["InitAuthForm(AuthFormState* form)"]
        CalcL["ComputeUiLayout(w, h, board_size)"]
        UpdAuth["UpdateAuthScreen(state, form)"]
        DrwAuth["DrawAuthScreen(state, form)"]
        HandleUI["HandleGameUiEvents(state, layout)"]
        DrawB["DrawBoard(state, layout)"]
        DrawWin["DrawWinningLine(state, layout, palette)"]
        DrawSP["DrawSidePanel(state, layout)"]
    end

    subgraph FileModule["src/file_manager.h/.cpp"]
        RegAcc["RegisterAccount(data/users.txt)"]
        LogAcc["LoginAccount(data/users.txt, state)"]
        SaveSc["SaveAccountScores(data/users.txt, state)"]
    end

    M --> InitG
    InitG --> CreateB
    M --> InitAuth
    M --> CalcL
    M --> Loop

    Loop --> UpdAuth
    UpdAuth --> RegAcc
    UpdAuth --> LogAcc
    UpdAuth --> SetUser
    LogAcc --> SetUser
    SetUser --> ResetM
    Loop --> DrwAuth

    Loop --> HandleUI
    HandleUI --> HandleM
    HandleUI --> ResetM
    HandleUI --> TogRule
    HandleUI --> TogTheme
    HandleUI --> LogoutU
    HandleUI --> SaveSc
    HandleM --> CheckW

    Loop --> DrawB
    DrawB --> DrawWin
    Loop --> DrawSP

    Loop --> SaveSc
    Loop --> CleanG
    CleanG --> FreeB
```

---

## 3. State Machine của Ván Cờ (Version 1.0)

```mermaid
stateDiagram-v2
    [*] --> kStatusAuth: "InitGame(&state) / Khoi dong chuong trinh"

    kStatusAuth --> kStatusAuth: "RegisterAccount() / Dang ky tai khoan moi"
    kStatusAuth --> kStatusPlaying: "LoginAccount() thanh cong hoac Choi Khach"

    kStatusPlaying --> kStatusPlaying: "Click o trong hop le -> Doi luot X <-> O"
    kStatusPlaying --> kStatusPlaying: "Doi luat Chan 2 dau / Doi Theme / ResetMatch()"

    kStatusPlaying --> kStatusWinX: "CheckWin() == true (X du 5 quan hop le) -> SaveAccountScores()"
    kStatusPlaying --> kStatusWinO: "CheckWin() == true (O du 5 quan hop le) -> SaveAccountScores()"
    kStatusPlaying --> kStatusDraw: "move_count == 225 (Ban co day) -> SaveAccountScores()"

    kStatusWinX --> kStatusPlaying: "Bam Reset ban co -> ResetMatch(&state)"
    kStatusWinO --> kStatusPlaying: "Bam Reset ban co -> ResetMatch(&state)"
    kStatusDraw --> kStatusPlaying: "Bam Reset ban co -> ResetMatch(&state)"

    kStatusPlaying --> kStatusAuth: "Bam Dang xuat -> SaveAccountScores() & LogoutUser()"
    kStatusWinX --> kStatusAuth: "Bam Dang xuat -> LogoutUser()"
    kStatusWinO --> kStatusAuth: "Bam Dang xuat -> LogoutUser()"
    kStatusDraw --> kStatusAuth: "Bam Dang xuat -> LogoutUser()"

    kStatusAuth --> [*]: "Dong cua so -> CleanupGame() -> FreeBoard()"
    kStatusPlaying --> [*]: "Dong cua so -> SaveAccountScores() -> CleanupGame() -> FreeBoard()"
    kStatusWinX --> [*]: "Dong cua so -> CleanupGame() -> FreeBoard()"
    kStatusWinO --> [*]: "Dong cua so -> CleanupGame() -> FreeBoard()"
    kStatusDraw --> [*]: "Dong cua so -> CleanupGame() -> FreeBoard()"
```

---

## 3.5. Luồng Màn Hình Bản Web HTML5 (`web/`)

```mermaid
flowchart LR
    Landing["Trang chính (Landing Page)"]
    Modal["Modal Đăng nhập / Đăng ký (Popup)"]
    Lobby["Sảnh Đấu (Lobby Menu)"]
    Modes["Tab Chọn Chế Độ (PvP / Ghép Nhanh)"]
    Rooms["Tab Tìm & Tạo Phòng (Search/Filter)"]
    Friends["Tab Kết Bạn & Thách Đấu"]
    Profile["Tab Hồ Sơ & Thành Tích"]
    Game["Bàn Cờ Caro 15x15 (CheckWin 4 trục)"]

    Landing -->|"Chơi ngay (Khách)"| Game
    Landing -->|"Bấm Đăng nhập / Đăng ký"| Modal
    Modal -->|"Đăng nhập thành công"| Lobby
    Lobby --> Modes
    Lobby --> Rooms
    Lobby --> Friends
    Lobby --> Profile
    Modes -->|"Vào PvP / Ghép Nhanh"| Game
    Rooms -->|"Vào phòng / Tạo phòng"| Game
    Friends -->|"Bấm Thách đấu"| Game
    Game -->|"Về Sảnh Đấu"| Lobby
    Lobby -->|"Đăng xuất"| Landing
```

---

## 4. Bảng Tiến Hóa 3 Phiên Bản Vibe Coding

| Phiên bản | Tên gọi / Mục tiêu | Tính năng & UI/UX chính | Trọng tâm kỹ thuật C++ (Vấn đáp) | Trạng thái |
| :--- | :--- | :--- | :--- | :--- |
| **Version 1.0** | **Core Gameplay + Tài khoản (C++ & HTML5)** | Bàn cờ `15x15`, Đăng ký / Đăng nhập tài khoản + chơi Khách, 2 người chơi click X/O luân phiên, tùy chọn **Luật chặn 2 đầu / Không chặn**, hover preview mờ, chấm đánh dấu nước đi cuối, đường line phát sáng gạch 5 quân thắng, nút Reset bàn cờ, 2 theme Gỗ/Dark (có cả bản Web HTML5 mở trực tiếp). | Cấp phát động con trỏ cấp 2 `int** board` (`CreateBoard`), giải phóng chuẩn `FreeBoard` + chống dangling pointer, `struct GameState` thuần dữ liệu truyền qua `GameState*`, giải thuật duyệt 8 hướng gom thành 4 trục $O(1)$ (`CheckWin`), đọc/ghi file `data/users.txt` thuần thủ tục. | **Hoàn thành** |
| **Version 2.0** | **Pro UI & Máy AI** | Chế độ **Chơi với Máy AI (PvE)**, nút **Đi lại (Undo)** (1 nước PvP / 2 nước PvE), **Đồng hồ đếm ngược mỗi lượt** (tùy chọn bật/tắt + hết giờ xử thua), đồng bộ cả C++ Raylib và Web HTML5. | Quản lý ngăn xếp lịch sử nước đi `move_history` cho `UndoMove`, thuật toán heuristic chấm điểm tấn công/phòng thủ AI theo 4 trục, tách biệt tuyệt đối logic và UI qua `const GameState*`. | Chưa bắt đầu |
| **Version 3.0** | **Persistence & Polish** | Lưu và hiển thị **Lịch sử các ván đấu** (thời gian, kết quả, số nước, chế độ), bảng xếp hạng tài khoản, hiệu ứng âm thanh khi đánh cờ / chiến thắng, tối ưu AI & rà soát memory leak toàn diện để bảo vệ đồ án. | Quản lý nhiều tệp dữ liệu bền vững (`users.txt`, `match_history.txt`), xử lý lỗi I/O an toàn, kiểm chứng toàn bộ vòng đời cấp phát/giải phóng bộ nhớ. | Chưa bắt đầu |
