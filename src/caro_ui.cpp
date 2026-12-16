#include "caro_ui.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "file_manager.h"

namespace {

// Ve hinh chu nhat bo goc co vien, tuong thich moi phien ban Raylib 4.x/5.x.
void DrawBorderedRoundedRect(Rectangle rect,
                             float roundness,
                             int segments,
                             Color fill,
                             Color border,
                             float border_thickness) {
  DrawRectangleRounded(rect, roundness, segments, border);
  Rectangle inner = {rect.x + border_thickness,
                     rect.y + border_thickness,
                     rect.width - 2.0f * border_thickness,
                     rect.height - 2.0f * border_thickness};
  DrawRectangleRounded(inner, roundness, segments, fill);
}

// Ve nut bam co hieu ung hover va tra ve true neu duoc click trong khung hinh nay.
bool DrawAndCheckButton(Rectangle rect,
                        const char* label,
                        int font_size,
                        Color normal_bg,
                        Color hover_bg,
                        Color border_color,
                        Color text_color,
                        bool* out_hovered) {
  const Vector2 mouse = GetMousePosition();
  const bool hovered = CheckCollisionPointRec(mouse, rect);
  if (hovered && out_hovered != nullptr) {
    *out_hovered = true;
  }

  DrawBorderedRoundedRect(rect, 0.22f, 8, hovered ? hover_bg : normal_bg,
                          border_color, 1.5f);

  const int text_w = MeasureText(label, font_size);
  const int text_x = static_cast<int>(rect.x + (rect.width - text_w) * 0.5f);
  const int text_y =
      static_cast<int>(rect.y + (rect.height - font_size) * 0.5f);
  DrawText(label, text_x, text_y, font_size, text_color);

  return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Ve quan X voi dau mut bo tron sac net.
void DrawPieceX(Vector2 center, float radius, float thickness, Color color) {
  const Vector2 tl = {center.x - radius, center.y - radius};
  const Vector2 br = {center.x + radius, center.y + radius};
  const Vector2 tr = {center.x + radius, center.y - radius};
  const Vector2 bl = {center.x - radius, center.y + radius};

  DrawLineEx(tl, br, thickness, color);
  DrawLineEx(tr, bl, thickness, color);
  const float cap_r = thickness * 0.5f;
  DrawCircleV(tl, cap_r, color);
  DrawCircleV(br, cap_r, color);
  DrawCircleV(tr, cap_r, color);
  DrawCircleV(bl, cap_r, color);
}

// Ve quan O min bang DrawRing.
void DrawPieceO(Vector2 center, float radius, float thickness, Color color) {
  const float inner_r = (radius - thickness > 1.0f) ? (radius - thickness) : 1.0f;
  DrawRing(center, inner_r, radius, 0.0f, 360.0f, 36, color);
}

// Tinh toa do tam mot o (row, col) tren man hinh.
Vector2 GetCellCenter(const UiLayout* layout, int row, int col) {
  return {layout->board_rect.x + (col + 0.5f) * layout->cell_size,
          layout->board_rect.y + (row + 0.5f) * layout->cell_size};
}

// Anh xa toa do chuot thanh o (row, col) tren ban co.
bool ScreenToBoardCell(Vector2 mouse,
                       const UiLayout* layout,
                       int board_size,
                       int* out_row,
                       int* out_col) {
  if (!CheckCollisionPointRec(mouse, layout->board_rect)) {
    return false;
  }
  const int col = static_cast<int>((mouse.x - layout->board_rect.x) /
                                   layout->cell_size);
  const int row = static_cast<int>((mouse.y - layout->board_rect.y) /
                                   layout->cell_size);
  if (!IsInsideBoard(board_size, row, col)) {
    return false;
  }
  *out_row = row;
  *out_col = col;
  return true;
}

// Cap nhat chuoi ky tu nhap tu ban phim cho o input trong man hinh Auth.
void AppendKeyboardInput(char* buffer, int max_len) {
  int len = static_cast<int>(std::strlen(buffer));

  int key = GetCharPressed();
  while (key > 0) {
    if (key >= 33 && key <= 126 && len < max_len - 1) {
      buffer[len] = static_cast<char>(key);
      buffer[len + 1] = '\0';
      ++len;
    }
    key = GetCharPressed();
  }

  if (IsKeyPressed(KEY_BACKSPACE) && len > 0) {
    buffer[len - 1] = '\0';
  }
}

void SubmitAuthForm(GameState* state, AuthFormState* form) {
  if (form->is_register_mode) {
    if (std::strcmp(form->password, form->confirm_password) != 0) {
      std::strncpy(form->feedback_message,
                   "Mat khau xac nhan khong khop!",
                   sizeof(form->feedback_message) - 1);
      form->feedback_is_error = true;
      return;
    }
    const bool ok = RegisterAccount(kUsersFilePath,
                                    form->username,
                                    form->password,
                                    form->feedback_message,
                                    static_cast<int>(sizeof(form->feedback_message)));
    form->feedback_is_error = !ok;
    if (ok) {
      form->is_register_mode = false;
      form->confirm_password[0] = '\0';
      form->active_field = 1;
    }
  } else {
    const bool ok = LoginAccount(kUsersFilePath,
                                 form->username,
                                 form->password,
                                 state,
                                 form->feedback_message,
                                 static_cast<int>(sizeof(form->feedback_message)));
    form->feedback_is_error = !ok;
  }
}

}  // namespace

ThemePalette GetThemePalette(ThemeType theme) {
  ThemePalette p = {};
  if (theme == kThemeClassicWood) {
    p.window_bg = {244, 239, 230, 255};        // #F4EFE6
    p.board_frame = {107, 66, 38, 255};        // #6B4226
    p.board_bg = {229, 190, 131, 255};         // #E5BE83
    p.grid_line = {122, 78, 45, 255};          // #7A4E2D
    p.coord_text = {245, 235, 220, 255};
    p.panel_bg = {250, 246, 240, 255};         // #FAF6F0
    p.card_bg = {255, 253, 249, 255};
    p.card_border = {222, 203, 177, 255};      // #DECBB1
    p.text_primary = {44, 27, 16, 255};        // #2C1B10
    p.text_secondary = {117, 90, 71, 255};     // #755A47
    p.piece_x = {200, 62, 55, 255};            // #C83E37
    p.piece_o = {31, 86, 115, 255};            // #1F5673
    p.hover_fill = Fade({139, 90, 43, 255}, 0.16f);
    p.last_move_dot = {234, 179, 8, 255};      // Vang ho phach noi bat
    p.win_glow = {250, 204, 21, 255};
    p.accent_btn = {180, 83, 9, 255};
    p.accent_btn_hover = {217, 119, 6, 255};
    p.secondary_btn = {237, 226, 210, 255};
    p.secondary_btn_hover = {226, 210, 187, 255};
  } else {
    p.window_bg = {11, 17, 32, 255};           // #0B1120
    p.board_frame = {41, 53, 72, 255};         // #293548
    p.board_bg = {22, 32, 50, 255};            // #162032
    p.grid_line = {51, 65, 85, 255};           // #334155
    p.coord_text = {148, 163, 184, 255};
    p.panel_bg = {17, 24, 39, 255};            // #111827
    p.card_bg = {30, 41, 59, 255};             // #1E293B
    p.card_border = {51, 65, 85, 255};         // #334155
    p.text_primary = {248, 250, 252, 255};     // #F8FAFC
    p.text_secondary = {148, 163, 184, 255};   // #94A3B8
    p.piece_x = {244, 63, 94, 255};            // #F43F5E
    p.piece_o = {56, 189, 248, 255};           // #38BDF8
    p.hover_fill = Fade({148, 163, 184, 255}, 0.16f);
    p.last_move_dot = {251, 191, 36, 255};
    p.win_glow = {250, 204, 21, 255};
    p.accent_btn = {37, 99, 235, 255};
    p.accent_btn_hover = {59, 130, 246, 255};
    p.secondary_btn = {30, 41, 59, 255};
    p.secondary_btn_hover = {51, 65, 85, 255};
  }
  return p;
}

UiLayout ComputeUiLayout(int screen_width, int screen_height, int board_size) {
  UiLayout layout = {};

  const float panel_width = 340.0f;
  const float outer_margin = 24.0f;
  const float avail_w = static_cast<float>(screen_width) - panel_width - 3.0f * outer_margin;
  const float avail_h = static_cast<float>(screen_height) - 2.0f * outer_margin - 40.0f;
  const float max_board_px = (avail_w < avail_h) ? avail_w : avail_h;

  layout.cell_size = std::floor(max_board_px / static_cast<float>(board_size));
  const float board_px = layout.cell_size * static_cast<float>(board_size);

  const float left_area_w = static_cast<float>(screen_width) - panel_width - outer_margin;
  layout.board_rect = {
      (left_area_w - board_px) * 0.5f,
      (static_cast<float>(screen_height) - board_px) * 0.5f,
      board_px,
      board_px
  };

  layout.panel_rect = {
      static_cast<float>(screen_width) - panel_width - outer_margin,
      outer_margin,
      panel_width,
      static_cast<float>(screen_height) - 2.0f * outer_margin
  };

  const float btn_x = layout.panel_rect.x + 20.0f;
  const float btn_w = layout.panel_rect.width - 40.0f;
  const float btn_h = 44.0f;
  const float btn_gap = 12.0f;
  const float start_y = layout.panel_rect.y + 420.0f;

  layout.btn_reset = {btn_x, start_y, btn_w, btn_h};
  layout.btn_rule_toggle = {btn_x, start_y + (btn_h + btn_gap) * 1.0f, btn_w, btn_h};
  layout.btn_theme_toggle = {btn_x, start_y + (btn_h + btn_gap) * 2.0f, btn_w, btn_h};
  layout.btn_logout = {btn_x, start_y + (btn_h + btn_gap) * 3.0f + 16.0f, btn_w, 40.0f};

  return layout;
}

void InitAuthForm(AuthFormState* form) {
  if (form == nullptr) {
    return;
  }
  form->is_register_mode = false;
  form->username[0] = '\0';
  form->password[0] = '\0';
  form->confirm_password[0] = '\0';
  form->active_field = 0;
  std::strncpy(form->feedback_message,
               "Dang nhap hoac tao tai khoan moi de bat dau.",
               sizeof(form->feedback_message) - 1);
  form->feedback_message[sizeof(form->feedback_message) - 1] = '\0';
  form->feedback_is_error = false;
}

void UpdateAuthScreen(GameState* state,
                      AuthFormState* form,
                      int screen_width,
                      int screen_height) {
  if (state == nullptr || form == nullptr) {
    return;
  }

  const float card_w = 460.0f;
  const float card_h = form->is_register_mode ? 490.0f : 420.0f;
  const float card_x = (static_cast<float>(screen_width) - card_w) * 0.5f;
  const float card_y = (static_cast<float>(screen_height) - card_h) * 0.5f;

  const Rectangle tab_login = {card_x + 30.0f, card_y + 76.0f, 195.0f, 38.0f};
  const Rectangle tab_reg = {card_x + 235.0f, card_y + 76.0f, 195.0f, 38.0f};
  const Rectangle box_user = {card_x + 30.0f, card_y + 152.0f, card_w - 60.0f, 42.0f};
  const Rectangle box_pass = {card_x + 30.0f, card_y + 226.0f, card_w - 60.0f, 42.0f};
  const Rectangle box_conf = {card_x + 30.0f, card_y + 300.0f, card_w - 60.0f, 42.0f};

  const float action_y = form->is_register_mode ? (card_y + 362.0f) : (card_y + 292.0f);
  const Rectangle btn_submit = {card_x + 30.0f, action_y, card_w - 60.0f, 44.0f};
  const Rectangle btn_guest = {card_x + 30.0f, action_y + 56.0f, card_w - 60.0f, 38.0f};

  const Vector2 mouse = GetMousePosition();
  const bool over_clickable =
      CheckCollisionPointRec(mouse, tab_login) ||
      CheckCollisionPointRec(mouse, tab_reg) ||
      CheckCollisionPointRec(mouse, btn_submit) ||
      CheckCollisionPointRec(mouse, btn_guest);
  const bool over_text =
      CheckCollisionPointRec(mouse, box_user) ||
      CheckCollisionPointRec(mouse, box_pass) ||
      (form->is_register_mode && CheckCollisionPointRec(mouse, box_conf));
  if (over_clickable) {
    SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
  } else if (over_text) {
    SetMouseCursor(MOUSE_CURSOR_IBEAM);
  } else {
    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
  }

  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    if (CheckCollisionPointRec(mouse, tab_login)) {
      form->is_register_mode = false;
      form->active_field = 0;
      form->feedback_is_error = false;
    } else if (CheckCollisionPointRec(mouse, tab_reg)) {
      form->is_register_mode = true;
      form->active_field = 0;
      form->feedback_is_error = false;
    } else if (CheckCollisionPointRec(mouse, box_user)) {
      form->active_field = 0;
    } else if (CheckCollisionPointRec(mouse, box_pass)) {
      form->active_field = 1;
    } else if (form->is_register_mode && CheckCollisionPointRec(mouse, box_conf)) {
      form->active_field = 2;
    } else if (CheckCollisionPointRec(mouse, btn_submit)) {
      SubmitAuthForm(state, form);
    } else if (CheckCollisionPointRec(mouse, btn_guest)) {
      SetLoggedInUser(state, "Khach");
    }
  }

  // Ho tro phim Tab de chuyen o va phim Enter de gui form
  if (IsKeyPressed(KEY_TAB)) {
    const int total_fields = form->is_register_mode ? 3 : 2;
    form->active_field = (form->active_field + 1) % total_fields;
  }
  if (IsKeyPressed(KEY_ENTER)) {
    SubmitAuthForm(state, form);
  }

  if (form->active_field == 0) {
    AppendKeyboardInput(form->username, kMaxUsernameLen);
  } else if (form->active_field == 1) {
    AppendKeyboardInput(form->password, kMaxPasswordLen);
  } else if (form->is_register_mode && form->active_field == 2) {
    AppendKeyboardInput(form->confirm_password, kMaxPasswordLen);
  }
}

void DrawAuthScreen(const GameState* state,
                    const AuthFormState* form,
                    int screen_width,
                    int screen_height) {
  if (state == nullptr || form == nullptr) {
    return;
  }

  const ThemePalette p = GetThemePalette(state->theme);
  ClearBackground(p.window_bg);

  const float card_w = 460.0f;
  const float card_h = form->is_register_mode ? 490.0f : 420.0f;
  const float card_x = (static_cast<float>(screen_width) - card_w) * 0.5f;
  const float card_y = (static_cast<float>(screen_height) - card_h) * 0.5f;

  DrawBorderedRoundedRect({card_x, card_y, card_w, card_h}, 0.06f, 12,
                          p.panel_bg, p.card_border, 2.0f);

  const char* title = "CO CARO GOMOKU - V1.0";
  const int title_w = MeasureText(title, 26);
  DrawText(title,
           static_cast<int>(card_x + (card_w - title_w) * 0.5f),
           static_cast<int>(card_y + 24.0f), 26, p.text_primary);

  // 2 tab chuyen doi Dang nhap / Tao tai khoan
  const Rectangle tab_login = {card_x + 30.0f, card_y + 76.0f, 195.0f, 38.0f};
  const Rectangle tab_reg = {card_x + 235.0f, card_y + 76.0f, 195.0f, 38.0f};
  DrawBorderedRoundedRect(
      tab_login, 0.2f, 8,
      !form->is_register_mode ? p.accent_btn : p.secondary_btn,
      p.card_border, 1.5f);
  DrawText("DANG NHAP",
           static_cast<int>(tab_login.x + 48.0f),
           static_cast<int>(tab_login.y + 10.0f), 17,
           !form->is_register_mode ? WHITE : p.text_primary);

  DrawBorderedRoundedRect(
      tab_reg, 0.2f, 8,
      form->is_register_mode ? p.accent_btn : p.secondary_btn,
      p.card_border, 1.5f);
  DrawText("TAO TAI KHOAN",
           static_cast<int>(tab_reg.x + 30.0f),
           static_cast<int>(tab_reg.y + 10.0f), 17,
           form->is_register_mode ? WHITE : p.text_primary);

  // O nhap Ten dang nhap
  DrawText("Ten dang nhap:", static_cast<int>(card_x + 30.0f),
           static_cast<int>(card_y + 130.0f), 16, p.text_secondary);
  const Rectangle box_user = {card_x + 30.0f, card_y + 152.0f, card_w - 60.0f, 42.0f};
  DrawBorderedRoundedRect(
      box_user, 0.18f, 8, p.card_bg,
      (form->active_field == 0) ? p.accent_btn : p.card_border, 2.0f);
  DrawText(form->username, static_cast<int>(box_user.x + 12.0f),
           static_cast<int>(box_user.y + 11.0f), 20, p.text_primary);

  // O nhap Mat khau (an thanh dau '*')
  DrawText("Mat khau:", static_cast<int>(card_x + 30.0f),
           static_cast<int>(card_y + 204.0f), 16, p.text_secondary);
  const Rectangle box_pass = {card_x + 30.0f, card_y + 226.0f, card_w - 60.0f, 42.0f};
  DrawBorderedRoundedRect(
      box_pass, 0.18f, 8, p.card_bg,
      (form->active_field == 1) ? p.accent_btn : p.card_border, 2.0f);
  char masked_pass[kMaxPasswordLen];
  const int pass_len = static_cast<int>(std::strlen(form->password));
  for (int i = 0; i < pass_len; ++i) {
    masked_pass[i] = '*';
  }
  masked_pass[pass_len] = '\0';
  DrawText(masked_pass, static_cast<int>(box_pass.x + 12.0f),
           static_cast<int>(box_pass.y + 11.0f), 20, p.text_primary);

  // O Xac nhan mat khau (chi hien khi Dang ky)
  if (form->is_register_mode) {
    DrawText("Xac nhan mat khau:", static_cast<int>(card_x + 30.0f),
             static_cast<int>(card_y + 278.0f), 16, p.text_secondary);
    const Rectangle box_conf = {card_x + 30.0f, card_y + 300.0f, card_w - 60.0f, 42.0f};
    DrawBorderedRoundedRect(
        box_conf, 0.18f, 8, p.card_bg,
        (form->active_field == 2) ? p.accent_btn : p.card_border, 2.0f);
    char masked_conf[kMaxPasswordLen];
    const int conf_len = static_cast<int>(std::strlen(form->confirm_password));
    for (int i = 0; i < conf_len; ++i) {
      masked_conf[i] = '*';
    }
    masked_conf[conf_len] = '\0';
    DrawText(masked_conf, static_cast<int>(box_conf.x + 12.0f),
             static_cast<int>(box_conf.y + 11.0f), 20, p.text_primary);
  }

  // Nut xac nhan & nut choi voi tu cach Khach
  const float action_y = form->is_register_mode ? (card_y + 362.0f) : (card_y + 292.0f);
  const Rectangle btn_submit = {card_x + 30.0f, action_y, card_w - 60.0f, 44.0f};
  const Rectangle btn_guest = {card_x + 30.0f, action_y + 56.0f, card_w - 60.0f, 38.0f};

  const char* submit_label =
      form->is_register_mode ? "DANG KY TAI KHOAN" : "VAO CHOI NGAY";
  DrawBorderedRoundedRect(btn_submit, 0.22f, 8, p.accent_btn, p.accent_btn_hover, 1.5f);
  const int sw = MeasureText(submit_label, 18);
  DrawText(submit_label,
           static_cast<int>(btn_submit.x + (btn_submit.width - sw) * 0.5f),
           static_cast<int>(btn_submit.y + 13.0f), 18, WHITE);

  DrawBorderedRoundedRect(btn_guest, 0.22f, 8, p.secondary_btn, p.card_border, 1.5f);
  const char* guest_label = "Choi nhanh khong can dang nhap (Khach)";
  const int gw = MeasureText(guest_label, 15);
  DrawText(guest_label,
           static_cast<int>(btn_guest.x + (btn_guest.width - gw) * 0.5f),
           static_cast<int>(btn_guest.y + 11.0f), 15, p.text_primary);

  // Thong bao phan hoi (loi hoac thanh cong)
  const Color msg_color = form->feedback_is_error ? p.piece_x : p.text_secondary;
  DrawText(form->feedback_message,
           static_cast<int>(card_x + 30.0f),
           static_cast<int>(card_y + card_h + 14.0f), 16, msg_color);
}

void HandleGameUiEvents(GameState* state, const UiLayout* layout) {
  if (state == nullptr || layout == nullptr) {
    return;
  }

  const Vector2 mouse = GetMousePosition();
  bool any_hover = false;

  // 1. Xu ly click tren cac o cua ban co 15x15
  int hover_r = -1;
  int hover_c = -1;
  if (state->status == kStatusPlaying &&
      ScreenToBoardCell(mouse, layout, state->board_size, &hover_r, &hover_c)) {
    if (state->board[hover_r][hover_c] == kCellEmpty) {
      any_hover = true;
      if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        const GameStatus prev_status = state->status;
        if (HandleMove(state, hover_r, hover_c) &&
            state->status != prev_status && state->status != kStatusPlaying) {
          // Luu lai ti so ngay khi ket thuc van dau
          SaveAccountScores(kUsersFilePath, state);
        }
      }
    }
  }

  // 2. Xu ly click cac nut dieu khien tren Side Panel
  if (CheckCollisionPointRec(mouse, layout->btn_reset)) {
    any_hover = true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      ResetMatch(state);
    }
  } else if (CheckCollisionPointRec(mouse, layout->btn_rule_toggle)) {
    any_hover = true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      ToggleBlockTwoEndsRule(state);
    }
  } else if (CheckCollisionPointRec(mouse, layout->btn_theme_toggle)) {
    any_hover = true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      ToggleTheme(state);
    }
  } else if (CheckCollisionPointRec(mouse, layout->btn_logout)) {
    any_hover = true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      SaveAccountScores(kUsersFilePath, state);
      LogoutUser(state);
    }
  }

  SetMouseCursor(any_hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
}

void DrawWinningLine(const GameState* state,
                     const UiLayout* layout,
                     const ThemePalette* palette) {
  if (state == nullptr || layout == nullptr || palette == nullptr) {
    return;
  }
  if (state->winning_count != kWinLength) {
    return;
  }

  const Vector2 start = GetCellCenter(layout,
                                      state->winning_cells[0].row,
                                      state->winning_cells[0].col);
  const Vector2 end = GetCellCenter(layout,
                                    state->winning_cells[kWinLength - 1].row,
                                    state->winning_cells[kWinLength - 1].col);

  // Hieu ung nhip tho (pulse) phat sang 3 lop dong tam
  const float pulse = 0.85f + 0.15f * std::sin(static_cast<float>(GetTime()) * 4.5f);

  DrawLineEx(start, end, 20.0f * pulse, Fade(palette->win_glow, 0.22f));
  DrawLineEx(start, end, 11.0f * pulse, Fade(palette->win_glow, 0.50f));
  DrawLineEx(start, end, 5.0f, Fade(WHITE, 0.95f));
  DrawCircleV(start, 4.5f, WHITE);
  DrawCircleV(end, 4.5f, WHITE);
}

void DrawBoard(const GameState* state, const UiLayout* layout) {
  if (state == nullptr || state->board == nullptr || layout == nullptr) {
    return;
  }

  const ThemePalette p = GetThemePalette(state->theme);
  const Rectangle br = layout->board_rect;
  const float frame_pad = 24.0f;

  // Khung vien ban co sang trong
  DrawBorderedRoundedRect(
      {br.x - frame_pad, br.y - frame_pad,
       br.width + 2.0f * frame_pad, br.height + 2.0f * frame_pad},
      0.03f, 8, p.board_frame, p.card_border, 2.0f);

  // Mat ban co
  DrawRectangleRec(br, p.board_bg);

  // Ve luoi N x N va nhan toa do A-O / 1-15
  for (int i = 0; i <= state->board_size; ++i) {
    const float x = br.x + i * layout->cell_size;
    const float y = br.y + i * layout->cell_size;
    DrawLineEx({x, br.y}, {x, br.y + br.height}, 1.2f, p.grid_line);
    DrawLineEx({br.x, y}, {br.x + br.width, y}, 1.2f, p.grid_line);

    if (i < state->board_size) {
      char col_label[2] = {static_cast<char>('A' + i), '\0'};
      const int cw = MeasureText(col_label, 13);
      DrawText(col_label,
               static_cast<int>(x + (layout->cell_size - cw) * 0.5f),
               static_cast<int>(br.y - 18.0f), 13, p.coord_text);

      char row_label[4];
      std::snprintf(row_label, sizeof(row_label), "%d", i + 1);
      const int rw = MeasureText(row_label, 13);
      DrawText(row_label,
               static_cast<int>(br.x - rw - 6.0f),
               static_cast<int>(y + (layout->cell_size - 13.0f) * 0.5f),
               13, p.coord_text);
    }
  }

  // Ve 5 diem sao (Hoshi) cho ban co 15x15
  if (state->board_size == 15) {
    const GridPos hoshi[5] = {{3, 3}, {3, 11}, {7, 7}, {11, 3}, {11, 11}};
    for (int i = 0; i < 5; ++i) {
      DrawCircleV(GetCellCenter(layout, hoshi[i].row, hoshi[i].col),
                  3.5f, Fade(p.grid_line, 0.85f));
    }
  }

  // Highlight o chuot dang tro toi + hover preview quan X/O mo
  int hover_r = -1;
  int hover_c = -1;
  if (state->status == kStatusPlaying &&
      ScreenToBoardCell(GetMousePosition(), layout, state->board_size,
                        &hover_r, &hover_c) &&
      state->board[hover_r][hover_c] == kCellEmpty) {
    const Rectangle cell_rec = {
        br.x + hover_c * layout->cell_size + 1.0f,
        br.y + hover_r * layout->cell_size + 1.0f,
        layout->cell_size - 2.0f,
        layout->cell_size - 2.0f
    };
    DrawRectangleRec(cell_rec, p.hover_fill);

    const Vector2 center = GetCellCenter(layout, hover_r, hover_c);
    const float r = layout->cell_size * 0.31f;
    if (state->current_player == kPlayerX) {
      DrawPieceX(center, r, 4.0f, Fade(p.piece_x, 0.38f));
    } else {
      DrawPieceO(center, r + 2.0f, 4.5f, Fade(p.piece_o, 0.38f));
    }
  }

  // Ve toan bo cac quan X / O da dat tren ban co
  const float piece_radius = layout->cell_size * 0.32f;
  for (int r = 0; r < state->board_size; ++r) {
    for (int c = 0; c < state->board_size; ++c) {
      const int val = state->board[r][c];
      if (val == kCellEmpty) {
        continue;
      }

      const Vector2 center = GetCellCenter(layout, r, c);
      if (val == kPlayerX) {
        DrawPieceX(center, piece_radius, 4.4f, p.piece_x);
      } else if (val == kPlayerO) {
        DrawPieceO(center, piece_radius + 2.0f, 4.8f, p.piece_o);
      }

      // Danh dau cham vang/do noi bat o nuoc di vua danh (last_move)
      if (r == state->last_move.row && c == state->last_move.col) {
        const Vector2 dot_pos = {
            br.x + (c + 0.82f) * layout->cell_size,
            br.y + (r + 0.18f) * layout->cell_size
        };
        DrawCircleV(dot_pos, 5.5f, Fade(p.last_move_dot, 0.35f));
        DrawCircleV(dot_pos, 3.6f, p.last_move_dot);
      }
    }
  }

  // Ve duong line phat sang gach ngang 5 quan chien thang
  if (state->status == kStatusWinX || state->status == kStatusWinO) {
    DrawWinningLine(state, layout, &p);
  }
}

void DrawSidePanel(const GameState* state, const UiLayout* layout) {
  if (state == nullptr || layout == nullptr) {
    return;
  }

  const ThemePalette p = GetThemePalette(state->theme);
  const Rectangle pr = layout->panel_rect;

  DrawBorderedRoundedRect(pr, 0.04f, 10, p.panel_bg, p.card_border, 1.5f);

  const float pad_x = pr.x + 20.0f;
  const float inner_w = pr.width - 40.0f;

  // 1. Tieu de & thong tin tai khoan
  DrawText("CARO GOMOKU", static_cast<int>(pad_x), static_cast<int>(pr.y + 20.0f),
           24, p.text_primary);
  DrawText("Version 1.0 - Core PvP (int**)", static_cast<int>(pad_x),
           static_cast<int>(pr.y + 48.0f), 14, p.text_secondary);

  char user_line[64];
  std::snprintf(user_line, sizeof(user_line), "Tai khoan: %s",
                state->is_logged_in ? state->current_username : "Khach");
  DrawBorderedRoundedRect({pad_x, pr.y + 76.0f, inner_w, 36.0f}, 0.25f, 8,
                          p.card_bg, p.card_border, 1.0f);
  DrawText(user_line, static_cast<int>(pad_x + 12.0f),
           static_cast<int>(pr.y + 86.0f), 16, p.text_primary);

  // 2. The Luot hien tai / Thong bao chien thang
  const Rectangle status_card = {pad_x, pr.y + 128.0f, inner_w, 100.0f};
  Color status_accent = p.card_border;
  const char* status_title = "";
  const char* status_sub = "";

  if (state->status == kStatusWinX) {
    status_accent = p.piece_x;
    status_title = "NGUOI CHOI X THANG!";
    status_sub = "Bam Reset ban co de dau van moi.";
  } else if (state->status == kStatusWinO) {
    status_accent = p.piece_o;
    status_title = "NGUOI CHOI O THANG!";
    status_sub = "Bam Reset ban co de dau van moi.";
  } else if (state->status == kStatusDraw) {
    status_accent = p.last_move_dot;
    status_title = "VAN DAU HOA!";
    status_sub = "Ban co da day 225 o.";
  } else {
    status_accent = (state->current_player == kPlayerX) ? p.piece_x : p.piece_o;
    status_title = (state->current_player == kPlayerX) ? "LUOT CUA QUAN X"
                                                       : "LUOT CUA QUAN O";
    status_sub = "Click chuot vao o trong de danh.";
  }

  DrawBorderedRoundedRect(status_card, 0.14f, 8, p.card_bg, status_accent, 2.5f);
  DrawText(status_title, static_cast<int>(status_card.x + 16.0f),
           static_cast<int>(status_card.y + 22.0f), 20, status_accent);
  DrawText(status_sub, static_cast<int>(status_card.x + 16.0f),
           static_cast<int>(status_card.y + 56.0f), 14, p.text_secondary);

  // 3. The Ti so thang X / O / Hoa
  const Rectangle score_card = {pad_x, pr.y + 244.0f, inner_w, 110.0f};
  DrawBorderedRoundedRect(score_card, 0.14f, 8, p.card_bg, p.card_border, 1.5f);
  DrawText("TI SO TRAN DAU", static_cast<int>(score_card.x + 16.0f),
           static_cast<int>(score_card.y + 12.0f), 14, p.text_secondary);

  char sx[16];
  char so[16];
  char sd[32];
  std::snprintf(sx, sizeof(sx), "X: %d", state->score_x);
  std::snprintf(so, sizeof(so), "O: %d", state->score_o);
  std::snprintf(sd, sizeof(sd), "Hoa: %d  |  Nuoc di: %d",
                state->score_draw, state->move_count);
  DrawText(sx, static_cast<int>(score_card.x + 28.0f),
           static_cast<int>(score_card.y + 40.0f), 28, p.piece_x);
  DrawText(so, static_cast<int>(score_card.x + 160.0f),
           static_cast<int>(score_card.y + 40.0f), 28, p.piece_o);
  DrawText(sd, static_cast<int>(score_card.x + 16.0f),
           static_cast<int>(score_card.y + 80.0f), 14, p.text_secondary);

  // 4. Hien thi luat hien tai
  const char* rule_desc = state->block_two_ends_rule
                              ? "Luat: CHAN 2 DAU (Caro VN)"
                              : "Luat: KHONG CHAN 2 DAU";
  DrawText(rule_desc, static_cast<int>(pad_x + 4.0f),
           static_cast<int>(pr.y + 382.0f), 15, p.text_primary);

  // 5. Cac nut dieu khien chinh
  bool dummy_hover = false;
  DrawAndCheckButton(layout->btn_reset, "RESET BAN CO (VAN MOI)", 16,
                     p.accent_btn, p.accent_btn_hover, p.accent_btn_hover,
                     WHITE, &dummy_hover);

  const char* rule_btn_label = state->block_two_ends_rule
                                   ? "Doi luat -> Khong chan"
                                   : "Doi luat -> Chan 2 dau";
  DrawAndCheckButton(layout->btn_rule_toggle, rule_btn_label, 16,
                     p.secondary_btn, p.secondary_btn_hover, p.card_border,
                     p.text_primary, &dummy_hover);

  const char* theme_btn_label = (state->theme == kThemeClassicWood)
                                    ? "Theme: Go Co Dien -> Dark"
                                    : "Theme: Dark Mode -> Go";
  DrawAndCheckButton(layout->btn_theme_toggle, theme_btn_label, 16,
                     p.secondary_btn, p.secondary_btn_hover, p.card_border,
                     p.text_primary, &dummy_hover);

  DrawAndCheckButton(layout->btn_logout, "DANG XUAT TAI KHOAN", 15,
                     p.secondary_btn, p.secondary_btn_hover, p.piece_x,
                     p.piece_x, &dummy_hover);
}
