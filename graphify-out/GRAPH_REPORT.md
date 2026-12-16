# Graph Report - KTLT-BTL  (2026-12-16)

## Corpus Check
- 12 files · ~18,827 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 4 file(s) not represented in the graph (top: (none) 3, .bat 1)

## Summary
- 134 nodes · 310 edges · 11 communities
- Extraction: 92% EXTRACTED · 8% INFERRED · 0% AMBIGUOUS · INFERRED: 26 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- app.js
- file_manager.cpp
- caro_logic.cpp
- caro_ui.cpp
- loadUsersMap
- Cờ Caro (Gomoku - 5 Quân Liên Tiếp) — Raylib C/C++
- Kiến trúc Dự án Cờ Caro (Gomoku - Raylib C/C++ & Web HTML5)
- bindEvents
- renderLobby
- initApp
- handleMove

## God Nodes (most connected - your core abstractions)
1. `bindEvents()` - 27 edges
2. `main()` - 14 edges
3. `loadUsersMap()` - 12 edges
4. `renderLobby()` - 11 edges
5. `HandleGameUiEvents()` - 11 edges
6. `DrawBoard()` - 11 edges
7. `showScreen()` - 10 edges
8. `initApp()` - 8 edges
9. `UserRecord` - 8 edges
10. `saveUsersMap()` - 7 edges

## Surprising Connections (you probably didn't know these)
- `1. Quy tắc Bắt buộc của Đồ án Cờ Caro (Luôn áp dụng)` --references--> `main()`  [INFERRED]
  AGENTS.md → src/main.cpp
- `2. Call Graph từ `main()` (Version 1.0 Thực tế)` --references--> `main()`  [INFERRED]
  ARCHITECTURE.md → src/main.cpp
- `SubmitAuthForm()` --calls--> `LoginAccount()`  [INFERRED]
  src/caro_ui.cpp → src/file_manager.cpp
- `LoginAccount()` --calls--> `SetLoggedInUser()`  [INFERRED]
  src/file_manager.cpp → src/caro_logic.cpp
- `SubmitAuthForm()` --calls--> `RegisterAccount()`  [INFERRED]
  src/caro_ui.cpp → src/file_manager.cpp

## Import Cycles
- None detected.

## Communities (11 total, 0 thin omitted)

### Community 0 - "app.js"
Cohesion: 0.21
Nodes (14): COMMUNITY_PLAYERS, createBoard(), DEFAULT_ROOMS, dom, gameState, HOSHI_POINTS, renderBoard(), renderGameHeader() (+6 more)

### Community 1 - "file_manager.cpp"
Cohesion: 0.25
Nodes (13): CopyMessage(), IsValidCredentialText(), LoadAllUserRecords(), LoginAccount(), RegisterAccount(), SaveAccountScores(), SaveAllUserRecords(), UserRecord (+5 more)

### Community 2 - "caro_logic.cpp"
Cohesion: 0.28
Nodes (13): CheckWin(), CleanupGame(), CreateBoard(), FreeBoard(), HandleMove(), InitGame(), IsInsideBoard(), LogoutUser() (+5 more)

### Community 3 - "caro_ui.cpp"
Cohesion: 0.17
Nodes (17): AppendKeyboardInput(), ComputeUiLayout(), DrawAndCheckButton(), DrawAuthScreen(), DrawBoard(), DrawBorderedRoundedRect(), DrawPieceO(), DrawPieceX() (+9 more)

### Community 4 - "loadUsersMap"
Cohesion: 0.30
Nodes (12): acceptFriendRequest(), declineFriendRequest(), generateFriendCode(), getAllDiscoverablePlayers(), isValidCredential(), loadUsersMap(), loginAccount(), persistCurrentUserScores() (+4 more)

### Community 5 - "Cờ Caro (Gomoku - 5 Quân Liên Tiếp) — Raylib C/C++"
Cohesion: 0.25
Nodes (7): Chạy nhanh bản Web HTML5 (Không cần cài trình biên dịch), Cách 1: Dùng CMake (Khuyến nghị — tự tải Raylib nếu chưa có), Cách 2: Dùng Makefile với bộ cài Raylib chính thức (`C:\raylib\w64devkit`), Cách 3: Dùng MSYS2 (`UCRT64` / `MinGW64` đã cài gói `raylib`), Cấu trúc thư mục, Cờ Caro (Gomoku - 5 Quân Liên Tiếp) — Raylib C/C++, Hướng dẫn Build & Chạy bản C++ Raylib (Windows)

### Community 6 - "Kiến trúc Dự án Cờ Caro (Gomoku - Raylib C/C++ & Web HTML5)"
Cohesion: 0.13
Nodes (9): 1. Quy tắc Bắt buộc của Đồ án Cờ Caro (Luôn áp dụng), 2. Tự động Kích hoạt 4 Bộ Skill GitHub (Auto-Routing), 3. Ghi chú Môi trường Máy Local (Windows), Quy tắc & Tích hợp Tự động Skill — Dự án Cờ Caro (Gomoku), 1. Tổng quan Kiến trúc Hướng Thủ Tục (Version 1.0), 2. Call Graph từ `main()` (Version 1.0 Thực tế), 3. State Machine của Ván Cờ (Version 1.0), 4. Bảng Tiến Hóa 3 Phiên Bản Vibe Coding (+1 more)

### Community 7 - "bindEvents"
Cohesion: 0.36
Nodes (8): bindEvents(), closeAuthModal(), logoutSession(), openAuthModal(), saveRoomsList(), setAuthFeedback(), showToast(), switchAuthTab()

### Community 8 - "renderLobby"
Cohesion: 0.33
Nodes (7): computeRank(), escapeHtml(), renderFriendsPanels(), renderLobby(), renderProfilePanel(), renderRoomsList(), switchLobbyTab()

### Community 9 - "initApp"
Cohesion: 0.40
Nodes (5): applyTheme(), initApp(), loadRoomsList(), renderCoordinates(), renderHeroPreviewBoard()

### Community 10 - "handleMove"
Cohesion: 1.00
Nodes (3): checkWin(), handleMove(), isInsideBoard()

## Knowledge Gaps
- **5 isolated node(s):** `password`, `score_draw`, `score_o`, `score_x`, `username`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 26 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `main()` connect `caro_ui.cpp` to `file_manager.cpp`, `caro_logic.cpp`, `Kiến trúc Dự án Cờ Caro (Gomoku - Raylib C/C++ & Web HTML5)`?**
  _High betweenness centrality (0.121) - this node is a cross-community bridge._
- **Are the 2 inferred relationships involving `bindEvents()` (e.g. with `closeAuthModal()` and `logoutSession()`) actually correct?**
  _`bindEvents()` has 2 INFERRED edges - model-reasoned connections that need verification._
- **What connects `password`, `score_draw`, `score_o` to the rest of the system?**
  _5 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Kiến trúc Dự án Cờ Caro (Gomoku - Raylib C/C++ & Web HTML5)` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._
- **Why does `HandleGameUiEvents()` connect `caro_logic.cpp` to `file_manager.cpp`, `caro_ui.cpp`?**
  _High betweenness centrality (0.041) - this node is a cross-community bridge._
- **Are the 13 inferred relationships involving `main()` (e.g. with `1. Quy tắc Bắt buộc của Đồ án Cờ Caro (Luôn áp dụng)` and `2. Call Graph từ `main()` (Version 1.0 Thực tế)`) actually correct?**
  _`main()` has 13 INFERRED edges - model-reasoned connections that need verification._
- **Are the 7 inferred relationships involving `HandleGameUiEvents()` (e.g. with `HandleMove()` and `LogoutUser()`) actually correct?**
  _`HandleGameUiEvents()` has 7 INFERRED edges - model-reasoned connections that need verification._