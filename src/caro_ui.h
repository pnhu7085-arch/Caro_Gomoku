#ifndef CARO_SRC_CARO_UI_H_
#define CARO_SRC_CARO_UI_H_

#include "raylib.h"

#include "caro_logic.h"

// ============================================================================
// Module: caro_ui.h
// Mo ta : Dinh nghia bang mau (Wood / Dark), bo cuc giao dien, form dang nhap
//         va cac ham ve + xu ly tuong tac chuot/ban phim bang Raylib.
// Chuan : 100% lap trinh huong thu tuc (chi dung struct du lieu thuan tuy).
// ============================================================================

// Bang mau theo chu de (UI/UX Pro Max)
struct ThemePalette {
  Color window_bg;
  Color board_frame;
  Color board_bg;
  Color grid_line;
  Color coord_text;
  Color panel_bg;
  Color card_bg;
  Color card_border;
  Color text_primary;
  Color text_secondary;
  Color piece_x;
  Color piece_o;
  Color hover_fill;
  Color last_move_dot;
  Color win_glow;
  Color accent_btn;
  Color accent_btn_hover;
  Color secondary_btn;
  Color secondary_btn_hover;
};

// Trang thai form Dang nhap / Dang ky (thuan du lieu)
struct AuthFormState {
  bool is_register_mode;
  char username[kMaxUsernameLen];
  char password[kMaxPasswordLen];
  char confirm_password[kMaxPasswordLen];
  int active_field;  // 0: username, 1: password, 2: confirm_password
  char feedback_message[128];
  bool feedback_is_error;
};

// Bo cuc toa do ban co va cac nut bam trong Side Panel
struct UiLayout {
  Rectangle board_rect;
  float cell_size;
  Rectangle panel_rect;
  Rectangle btn_reset;
  Rectangle btn_rule_toggle;
  Rectangle btn_theme_toggle;
  Rectangle btn_logout;
};

// Lay bang mau ung voi ThemeType hien tai.
ThemePalette GetThemePalette(ThemeType theme);

// Tinh toan bo cuc ban co va Side Panel theo kich thuoc cua so.
UiLayout ComputeUiLayout(int screen_width, int screen_height, int board_size);

// Khoi tao trang thai ban dau cho man hinh Dang nhap / Dang ky.
void InitAuthForm(AuthFormState* form);

// Xu ly nhap lieu va bam nut tren man hinh Dang nhap / Tao tai khoan.
void UpdateAuthScreen(GameState* state,
                      AuthFormState* form,
                      int screen_width,
                      int screen_height);

// Ve man hinh Dang nhap / Tao tai khoan.
void DrawAuthScreen(const GameState* state,
                    const AuthFormState* form,
                    int screen_width,
                    int screen_height);

// Xu ly su kien click chuot tren ban co va cac nut Side Panel.
void HandleGameUiEvents(GameState* state, const UiLayout* layout);

// Ve ban co 15x15, toa do, quan X/O, hover preview mo, cham nuoc cuoi va line thang.
void DrawBoard(const GameState* state, const UiLayout* layout);

// Ve duong line phat sang da lop gach ngang 5 quan chien thang.
void DrawWinningLine(const GameState* state,
                     const UiLayout* layout,
                     const ThemePalette* palette);

// Ve bang dieu khien ben phai (Side Panel).
void DrawSidePanel(const GameState* state, const UiLayout* layout);

#endif  // CARO_SRC_CARO_UI_H_
