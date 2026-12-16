---
name: ui-ux-pro-max
description: >-
  Tiêu chuẩn thiết kế giao diện đồ họa Raylib hiện đại cho game Cờ Caro: hỗ trợ 2 theme
  (Gỗ cổ điển ấm áp & Dark Mode tối giản), hover preview mờ, chấm đánh dấu nước đi cuối,
  đường line phát sáng gạch ngang 5 quân thắng, và Side Panel tương tác trực quan.
---

# UI/UX Pro Max Skill — Thiết kế Giao diện Cờ Caro (Raylib)

Tài liệu này quy định các nguyên tắc thẩm mỹ, bố cục và phản hồi thị giác (visual feedback) cho module `src/caro_ui.h/.cpp` sử dụng thư viện **Raylib**.

---

## 1. Bố cục tổng thể (Layout & Visual Hierarchy)

- **Kích thước cửa sổ tiêu chuẩn**: `1160 x 800` (hoặc tỷ lệ tương đương cân đối), hỗ trợ căn giữa bàn cờ mượt mà.
- **Cấu trúc 2 vùng rõ ràng**:
  1. **Vùng bàn cờ bên trái (Board Canvas — ~780 x 800 px)**:
     - Bàn cờ vuông `15 x 15` căn giữa, chừa lề đẹp (`padding`) để hiển thị khung viền bàn cờ và nhãn tọa độ (cột `A–O`, hàng `1–15`).
     - Các điểm sao (Hoshi) nhỏ tại giao điểm `(3, 3)`, `(3, 11)`, `(7, 7)`, `(11, 3)`, `(11, 11)` giúp người chơi định vị nhanh như bàn cờ vây/caro cao cấp.
  2. **Bảng điều khiển bên phải (Side Panel — ~340 px)**:
     - Nền panel tách biệt nhẹ với nền chính, bo góc mềm (`DrawRectangleRounded`), chia thành các thẻ (card) gọn gàng có khoảng thở (whitespace) đồng nhất.

---

## 2. Hệ thống 2 Theme hiện đại (Chuyển đổi trực tiếp)

Định nghĩa `struct ThemePalette` thuần dữ liệu trong `src/caro_ui.h` và hàm `GetThemePalette(ThemeType theme)` trả về bảng màu hoàn chỉnh:

### Theme 1: Gỗ Cổ Điển Ấm Áp (`kThemeClassicWood`)
- **Nền cửa sổ**: Kem gỗ ấm `#F4EFE6`
- **Mặt bàn cờ**: Vàng gỗ sáng `#E5BE83` (có thể tạo đổ bóng viền nhẹ bằng khung gỗ gụ `#6B4226`)
- **Đường kẻ lưới**: Nâu gỗ trầm `#7A4E2D`
- **Nền Side Panel**: Kem sáng `#FAF6F0`, viền mảnh `#DECBB1`
- **Chữ chính / phụ**: Nâu đen `#2C1B10` / Nâu xám `#755A47`
- **Quân X**: Đỏ son đậm `#C83E37` (nét vẽ bo tròn đầu bằng `DrawLineEx` + `DrawCircleV`)
- **Quân O**: Xanh mực cổ điển `#1F5673` (vòng tròn nét dày mịn bằng `DrawRing`)
- **Highlight ô hover**: Nâu vàng trong suốt `Fade(#8B5A2B, 0.14f)`

### Theme 2: Dark Mode Tối Giản (`kThemeMinimalDark`)
- **Nền cửa sổ**: Slate đen sâu `#0B1120`
- **Mặt bàn cờ**: Slate đậm `#162032`, khung viền `#293548`
- **Đường kẻ lưới**: Xám xanh tinh tế `#334155`
- **Nền Side Panel**: `#111827`, thẻ card `#1E293B`, viền `#334155`
- **Chữ chính / phụ**: Trắng ngà `#F8FAFC` / Xám sáng `#94A3B8`
- **Quân X**: Hồng san hô neon `#F43F5E`
- **Quân O**: Xanh dương băng `#38BDF8`
- **Highlight ô hover**: Trắng trong suốt `Fade(#94A3B8, 0.16f)`

---

## 3. Hiệu ứng tương tác bắt buộc trên bàn cờ

1. **Hover Preview (Xem trước nước đi)**:
   - Khi ván đấu ở trạng thái `kStatusPlaying` (và đang là lượt người chơi) và con trỏ chuột trỏ vào một ô **trống**:
     - Tô nền highlight nhẹ và/hoặc vẽ 4 góc định vị (corner brackets) tinh tế quanh ô đó.
     - Vẽ trước quân X hoặc O của lượt hiện tại ở dạng **bán trong suốt (alpha ~0.35)** để người chơi cảm nhận trực tiếp vị trí sắp đặt.
2. **Đánh dấu nước đi vừa đánh (`last_move`)**:
   - Nếu `state->last_move.row >= 0`, vẽ một **chấm tròn nhỏ màu đỏ tươi hoặc vàng hổ phách** (kèm viền halo mảnh) tại trung tâm hoặc góc nhỏ của ô vừa đánh (hoặc viền nổi bật quanh ô vừa đánh), giúp dễ dàng theo dõi nước đi mới nhất — đặc biệt quan trọng khi đấu với AI.
3. **Đường line phát sáng gạch ngang 5 quân chiến thắng (Glowing Winning Line)**:
   - Khi trạng thái là `kStatusWinX` hoặc `kStatusWinO` và `state->winning_count == 5`:
     - Lấy tâm ô đầu tiên `winning_cells[0]` và tâm ô cuối cùng `winning_cells[4]`.
     - Tạo hiệu ứng phát sáng đa lớp (multi-layer glow) kết hợp dao động nhẹ theo `sinf(GetTime() * 4.0f)`:
       - Lớp ngoài rộng (outer glow): dày `~18–22px`, độ mờ thấp (`alpha ~0.18`).
       - Lớp giữa (mid glow): dày `~10–12px`, độ mờ trung bình (`alpha ~0.45`).
       - Lõi sáng (bright core): dày `~4–5px`, màu vàng rực/trắng sáng (`alpha ~0.95`), đầu mút bo tròn bằng `DrawCircleV`.
     - Kèm banner thông báo chiến thắng gọn đẹp (không che khuất đường line thắng để người chơi vẫn chiêm ngưỡng được 5 quân ăn điểm).

---

## 4. Thiết kế Bảng điều khiển bên cạnh (Side Panel)

Sắp xếp từ trên xuống dưới theo thứ tự ưu tiên thị giác:

1. **Tiêu đề trò chơi**: Logo/chữ `CARO GOMOKU` gọn gàng + nhãn phụ phiên bản hoặc chế độ hiện tại.
2. **Thẻ Lượt hiện tại (Turn Indicator Card)**:
   - Hiển thị rõ biểu tượng quân X hoặc O cùng chữ `LUOT CUA X` / `LUOT CUA O` (hoặc `MAY AI DANG NGHI...` / `X CHIEN THANG!`).
   - Viền thẻ đổi màu nhấn theo phe đang đi.
3. **Thẻ Tỉ số (Scoreboard Card)**:
   - Hiển thị song song 2 cột nổi bật: **Điểm X** (`state->score_x`) và **Điểm O** (`state->score_o`), có thể kèm số ván hòa ở dòng nhỏ phía dưới.
4. **Thẻ Đồng hồ đếm ngược mỗi lượt (Turn Timer — tùy chọn)**:
   - Hiển thị số giây còn lại (VD: `24s`) và thanh tiến trình (progress bar) thu ngắn dần.
   - Chuyển màu cảnh báo đỏ khi còn `<= 5s`.
   - Có nút bật/tắt nhanh `Dong ho: BAT / TAT`.
5. **Nhóm nút điều khiển chính (Action Buttons)**:
   - Mọi nút đều có phản hồi trạng thái `Normal`, `Hover` (sáng hơn + đổi con trỏ chuột thành `MOUSE_CURSOR_POINTING_HAND`), `Active/Selected` (đánh dấu chế độ đang chọn), và `Disabled` (VD: nút Undo bị mờ khi chưa có nước đi nào).
   - Danh sách nút bắt buộc:
     - **Chơi với Người (PvP)**
     - **Chơi với Máy AI (PvE)**
     - **Đi lại (Undo)**
     - **Chơi mới (New Game)**
     - **Đổi Theme (Gỗ Cổ Điển / Dark Mode)**
     - *(V3.0)* **Lịch sử đấu (History)**

---

## 5. Lưu ý kỹ thuật Raylib

- Bật khử răng cưa `SetConfigFlags(FLAG_MSAA_4X_HINT);` trước `InitWindow(...)` để quân tròn O, đường chéo X và các góc bo tròn hiển thị sắc nét.
- Khóa tốc độ khung hình ổn định `SetTargetFPS(60);`.
- Với font mặc định của Raylib (chỉ hỗ trợ ASCII), viết nhãn tiếng Việt không dấu gọn đẹp HOẶC tải font TTF có bảng mã tiếng Việt từ `assets/fonts/` khi nâng cấp thẩm mỹ, tuyệt đối không để hiển thị ký tự lỗi `?` / ô vuông.
