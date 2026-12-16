# Quy tắc Dự án Cờ Caro (Gomoku)

Tệp `AGENTS.md` này được nạp tự động ở mọi phiên làm việc trong dự án. Agent luôn tuân thủ đồng thời 4 file skill gọn nhẹ trong `.agent/skills/` mà người dùng không cần gọi thủ công:

1. **Superpowers** ([superpowers.md](.agent/skills/superpowers.md)): Lập trình C/C++ hướng thủ tục 100% (không `class`, không hàm thành viên trong `struct`), cấp phát động bàn cờ bằng con trỏ cấp 2 `int** board` kèm `FreeBoard`, truyền con trỏ `GameState* state`, chia 4 module chuẩn trong `src/`, tuân thủ Google C++ Style Guide.
2. **UI/UX Pro Max** ([ui-ux-pro-max.md](.agent/skills/ui-ux-pro-max.md)): Giao diện hiện đại 2 theme (Gỗ cổ điển ấm áp / Dark Mode tối giản), hover preview quân X/O mờ, chấm đánh dấu nước đi cuối, đường line phát sáng gạch ngang 5 quân thắng, Side Panel đầy đủ chức năng.
3. **Agent Workflow** ([agent-workflow.md](.agent/skills/agent-workflow.md)): Comment tiếng Việt sư phạm, giải thích rõ cơ chế cấp phát động `int**` (kèm sơ đồ ASCII Stack/Heap) và giải thuật duyệt 8 hướng (4 trục) $O(1)$ phục vụ bảo vệ đồ án.
4. **Graphify Docs** ([graphify-docs.md](.agent/skills/graphify-docs.md)): Tự động cập nhật `ARCHITECTURE.md` với sơ đồ Mermaid.js (Call Graph từ `main()`, State Machine của ván cờ) và bảng tiến hóa 3 phiên bản Vibe Coding sau mỗi cột mốc.

## Ghi chú chạy nhanh (Windows)
- Chạy bản Web HTML5: nhấp đúp `run-web.bat` (mở `http://127.0.0.1:8000`) hoặc mở trực tiếp `web/index.html`.
- Nếu cần sinh đồ thị code cục bộ bằng CLI Graphify: chạy `graphify update .` (thư mục `graphify-out/` đã được bỏ qua trong `.gitignore`).
