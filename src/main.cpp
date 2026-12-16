#include "raylib.h"

#include "caro_logic.h"
#include "caro_ui.h"
#include "file_manager.h"

// ============================================================================
// Diem vao chuong trinh chinh — Co Caro (Gomoku - Raylib C/C++) Version 1.0
// Luong chay huong thu tuc: Init -> Game Loop (Input/Update/Draw) -> Cleanup.
// ============================================================================
int main() {
  constexpr int kScreenWidth = 1160;
  constexpr int kScreenHeight = 800;

  SetConfigFlags(FLAG_MSAA_4X_HINT);
  InitWindow(kScreenWidth, kScreenHeight, "Co Caro (Gomoku) - Version 1.0");
  SetTargetFPS(60);

  // Khoi tao trang thai tro choi va cap phat dong mang int** board (15x15)
  GameState state = {};
  InitGame(&state, kDefaultBoardSize, kModePvP);

  AuthFormState auth_form = {};
  InitAuthForm(&auth_form);

  const UiLayout layout =
      ComputeUiLayout(kScreenWidth, kScreenHeight, state.board_size);

  while (!WindowShouldClose()) {
    // 1. Xu ly su kien (Input & Update)
    if (state.status == kStatusAuth) {
      UpdateAuthScreen(&state, &auth_form, kScreenWidth, kScreenHeight);
    } else {
      HandleGameUiEvents(&state, &layout);
    }

    // 2. Ve giao dien (Render)
    BeginDrawing();
    if (state.status == kStatusAuth) {
      DrawAuthScreen(&state, &auth_form, kScreenWidth, kScreenHeight);
    } else {
      const ThemePalette palette = GetThemePalette(state.theme);
      ClearBackground(palette.window_bg);
      DrawBoard(&state, &layout);
      DrawSidePanel(&state, &layout);
    }
    EndDrawing();
  }

  // Luu ti so va giai phong toan bo bo nho dong int** board truoc khi thoat
  SaveAccountScores(kUsersFilePath, &state);
  CleanupGame(&state);
  CloseWindow();
  return 0;
}
