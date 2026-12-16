# Quy tắc & Tích hợp Tự động Skill — Dự án Cờ Caro (Gomoku)

Tệp `AGENTS.md` này luôn được Antigravity nạp tự động ở mọi phiên làm việc trong `e:\KTLT-BTL`. Agent **bắt buộc tự động kích hoạt** đúng các quy tắc và skill dưới đây theo ngữ cảnh yêu cầu — **người dùng không cần gọi tên skill thủ công**.

---

## 1. Quy tắc Bắt buộc của Đồ án Cờ Caro (Luôn áp dụng)

1. **Superpowers Đồ án** ([superpowers.md](.agent/skills/superpowers.md)): Lập trình C/C++ hướng thủ tục 100% (cấm `class`, kế thừa, đa hình, hàm thành viên trong `struct`), cấp phát động bàn cờ bằng con trỏ cấp 2 `int** board` kèm `FreeBoard`, truyền con trỏ `GameState* state`, chia 4 module chuẩn trong `src/`, tuân thủ Google C++ Style Guide.
2. **UI/UX Pro Max Đồ án** ([ui-ux-pro-max.md](.agent/skills/ui-ux-pro-max.md)): Giao diện hiện đại (Theme Gỗ cổ điển ấm áp / Dark Mode tối giản), hover preview quân X/O mờ, chấm đánh dấu nước đi cuối, đường line phát sáng gạch ngang 5 quân thắng, Side Panel đầy đủ chức năng.
3. **Agent Workflow Đồ án** ([agent-workflow.md](.agent/skills/agent-workflow.md)): Comment tiếng Việt sư phạm, giải thích rõ cơ chế cấp phát động `int**` (kèm sơ đồ ASCII Stack/Heap) và giải thuật duyệt 8 hướng (4 trục) $O(1)$ để cả nhóm nắm vững bảo vệ đồ án.
4. **Graphify Docs Đồ án** ([graphify-docs.md](.agent/skills/graphify-docs.md)): Tự động cập nhật `ARCHITECTURE.md` với sơ đồ Mermaid.js (Call Graph từ `main()`, State Machine của ván cờ) và bảng tiến hóa 3 phiên bản Vibe Coding sau mỗi cột mốc.

---

## 2. Tự động Kích hoạt 4 Bộ Skill GitHub (Auto-Routing)

Khi người dùng gửi bất kỳ yêu cầu nào (kể cả khi không nhắc tên skill), agent **tự động đọc `SKILL.md` tương ứng** trong `.agent/skills/` và áp dụng:

| Ngữ cảnh yêu cầu của người dùng | Skill tự động kích hoạt trong `.agent/skills/` | Hành động tự động |
| :--- | :--- | :--- |
| **Thiết kế / sửa giao diện Web (`web/`) hoặc Raylib (`src/caro_ui.*`)** | `ui-ux-pro-max`, `frontend-ui-engineering`, `ui-styling`, `design-system` | Tra cứu gợi ý thiết kế qua `uv run python .agent/skills/ui-ux-pro-max/scripts/search.py ...`, đảm bảo tương phản WCAG, responsive, micro-interactions mượt mà. |
| **Bắt đầu tính năng / phiên bản mới (V2.0 AI, Undo, Timer, V3.0 Lịch sử)** | `brainstorming`, `writing-plans`, `spec-driven-development`, `incremental-implementation` | Phân rã rõ bước thực hiện, thống nhất phạm vi gọn gàng, triển khai từng lát cắt sạch và đồng bộ cả `src/` (C++) lẫn `web/` (HTML5). |
| **Gỡ lỗi, sửa bug, hành vi sai hoặc kiểm thử logic** | `systematic-debugging`, `test-driven-development`, `debugging-and-error-recovery` | Xác định nguyên nhân gốc trước khi sửa, thêm kiểm thử hoặc kịch bản kiểm chứng cho trường hợp lỗi (VD: luật chặn 2 đầu, biên bàn cờ, memory leak). |
| **Hỏi về kiến trúc, quan hệ file, luồng gọi hàm, hoặc kết thúc cột mốc code** | `graphify` (`graphify-out/graph.json`) | Ưu tiên đọc/truy vấn `graphify-out/graph.json` trước khi dò file thủ công; tự động chạy `graphify update .` và cập nhật `ARCHITECTURE.md` sau mỗi cột mốc lớn. |
| **Trước khi báo hoàn thành hoặc đánh giá code** | `verification-before-completion`, `code-review-and-quality`, `security-and-hardening` | Kiểm tra lại file thực tế, rà soát rò rỉ bộ nhớ `int**`, xác thực dữ liệu đăng nhập/tài khoản, không khẳng định "đã xong" nếu chưa kiểm chứng. |

---

## 3. Ghi chú Môi trường Máy Local (Windows)

- Chạy Python bằng `uv run python` (tránh `python` mặc định trỏ vào Microsoft Store alias).
- Chạy Graphify trực tiếp bằng lệnh `graphify` (đã cài sẵn qua `uv tool install graphifyy`).
- Khởi chạy bản Web HTML5 nhanh bằng cách mở `web/index.html` hoặc chạy `run-web.bat`.
