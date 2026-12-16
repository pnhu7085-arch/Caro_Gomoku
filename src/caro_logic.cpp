#include "caro_logic.h"

#include <cstring>

// ============================================================================
// CAP PHAT DONG BAN CO BANG CON TRO CAP 2 (int** board)
// ============================================================================
// So do bo nho (Stack -> Heap) de nam vung khi bao ve do an KTLT:
//
//   [STACK]               [HEAP - Mang con tro hang]      [HEAP - Du lieu tung hang]
//   board (int**) ------> board[0] (int*) --------------> [0, 0, ..., 0] (size phan tu)
//                         board[1] (int*) --------------> [0, 0, ..., 0] (size phan tu)
//                         ...
//                         board[size-1] (int*) ---------> [0, 0, ..., 0] (size phan tu)
//
// Ly do dung int** thay vi mang tinh int board[15][15]:
//   1. Linh hoat kich thuoc N x N tai thoi diem chay (runtime).
//   2. Du lieu nam tren vung nho Heap rong lon, tranh tran Stack.
//   3. The hien ro ky thuat quan ly con tro dong va chong ro ri bo nho.
// ============================================================================
int** CreateBoard(int size) {
  if (size <= 0) {
    return nullptr;
  }

  // Buoc 1: Cap phat mang gom `size` con tro cap 1 (moi con tro dai dien 1 hang)
  int** board = new int*[size];

  // Buoc 2: Voi tung hang i, cap phat mang `size` so nguyen va khoi tao o trong (0)
  for (int i = 0; i < size; ++i) {
    board[i] = new int[size];
    for (int j = 0; j < size; ++j) {
      board[i][j] = kCellEmpty;
    }
  }

  return board;
}

// ============================================================================
// GIAI PHONG BO NHO BAN CO DONG CHONG RO RI BO NHO (MEMORY LEAK)
// ============================================================================
// Thu tu giai phong BAT BUOC (nguoc lai voi thu tu cap phat):
//   Buoc 1: Duyet tung hang i va goi delete[] board[i] de tra lai cac mang con.
//   Buoc 2: Sau cung moi goi delete[] board de tra lai mang con tro hang.
//
// Canh bao van dap: Neu goi delete[] board truoc, ta se mat toan bo dia chi
// cua board[0..size-1] -> khong the giai phong duoc -> RO RI BO NHO (Memory Leak).
// Ngoai ra, ben goi ham can gan `state->board = nullptr` ngay sau do de tranh
// loi con tro treo (Dangling Pointer).
// ============================================================================
void FreeBoard(int** board, int size) {
  if (board == nullptr) {
    return;
  }

  for (int i = 0; i < size; ++i) {
    delete[] board[i];
  }
  delete[] board;
}

bool IsInsideBoard(int board_size, int row, int col) {
  return row >= 0 && row < board_size && col >= 0 && col < board_size;
}

void InitGame(GameState* state, int board_size, GameMode mode) {
  if (state == nullptr) {
    return;
  }

  // Khoi tao toan bo truong du lieu ve trang thai sach
  state->board_size = (board_size > 0) ? board_size : kDefaultBoardSize;
  state->board = CreateBoard(state->board_size);
  state->current_player = kPlayerX;
  state->score_x = 0;
  state->score_o = 0;
  state->score_draw = 0;
  state->status = kStatusAuth;  // Bat dau tai man hinh Dang nhap / Tao tai khoan
  state->mode = mode;
  state->theme = kThemeClassicWood;
  state->block_two_ends_rule = true;  // Mac dinh bat luat chan 2 dau (Caro Viet Nam)
  state->last_move = {-1, -1};
  state->winning_count = 0;
  state->move_count = 0;
  state->is_logged_in = false;
  state->current_username[0] = '\0';

  for (int i = 0; i < kWinLength; ++i) {
    state->winning_cells[i] = {-1, -1};
  }
}

void ResetMatch(GameState* state) {
  if (state == nullptr || state->board == nullptr) {
    return;
  }

  // Xoa sach gia tri tat ca cac o tren ban co (tai su dung vung nho da cap phat)
  for (int r = 0; r < state->board_size; ++r) {
    for (int c = 0; c < state->board_size; ++c) {
      state->board[r][c] = kCellEmpty;
    }
  }

  state->current_player = kPlayerX;
  state->status = state->is_logged_in ? kStatusPlaying : kStatusAuth;
  state->last_move = {-1, -1};
  state->winning_count = 0;
  state->move_count = 0;

  for (int i = 0; i < kWinLength; ++i) {
    state->winning_cells[i] = {-1, -1};
  }
}

// ============================================================================
// GIAI THUAT KIEM TRA THANG: DUYET 8 HUONG GOM THANH 4 TRUC - DO PHUC TAP O(1)
// ============================================================================
// Tu o vua danh (row, col), ta chi can kiem tra 4 truc di qua o do (tuong ung
// 8 huong doi xung nhau):
//   Truc 0 - Ngang      (—) : phai ( 0, +1) <-> trai ( 0, -1)
//   Truc 1 - Doc        (|) : xuong(+1,  0) <-> len  (-1,  0)
//   Truc 2 - Cheo chinh (\) : x-phai(+1,+1) <-> l-trai(-1,-1)
//   Truc 3 - Cheo phu   (/) : x-trai(+1,-1) <-> l-phai(-1,+1)
//
// Cach tinh:
//   - Voi moi truc d: di nguoc theo (-dr, -dc) de dem so quan lien tiep phia truoc
//     (back_steps) va di xuoi theo (+dr, +dc) de dem phia sau (forward_steps).
//   - Tong so quan cung phe lien tiep: total = 1 + back_steps + forward_steps.
//   - Luat chan 2 dau (neu state->block_two_ends_rule == true):
//       Kiem tra 2 o sat ngoai hai dau cua chuoi lien tiep. Neu CA HAI o do
//       deu chua quan cua doi thu thi chuoi bi chan 2 dau -> KHONG tinh thang.
//   - Neu thoa man chien thang: luu toa do 5 quan lien tiep vao
//     state->winning_cells[0..4] de module UI ve duong line phat sang.
//
// Do phuc tap thoi gian: O(1) cho moi nuoc di (khong phai quet lai ca ban co O(N^2)).
// ============================================================================
bool CheckWin(GameState* state, int row, int col) {
  if (state == nullptr || state->board == nullptr) {
    return false;
  }
  if (!IsInsideBoard(state->board_size, row, col)) {
    return false;
  }

  const int player = state->board[row][col];
  if (player == kCellEmpty) {
    return false;
  }
  const int opponent = (player == kPlayerX) ? kPlayerO : kPlayerX;

  // 4 cap vector huong dai dien cho 4 truc (8 huong khi dao dau)
  const int kDeltaRow[4] = {0, 1, 1, 1};
  const int kDeltaCol[4] = {1, 0, 1, -1};

  for (int axis = 0; axis < 4; ++axis) {
    const int dr = kDeltaRow[axis];
    const int dc = kDeltaCol[axis];

    // 1. Dem so quan cung phe lien tiep theo chieu nguoc (-dr, -dc)
    int back_steps = 0;
    int r = row - dr;
    int c = col - dc;
    while (IsInsideBoard(state->board_size, r, c) &&
           state->board[r][c] == player) {
      ++back_steps;
      r -= dr;
      c -= dc;
    }

    // 2. Dem so quan cung phe lien tiep theo chieu xuoi (+dr, +dc)
    int forward_steps = 0;
    r = row + dr;
    c = col + dc;
    while (IsInsideBoard(state->board_size, r, c) &&
           state->board[r][c] == player) {
      ++forward_steps;
      r += dr;
      c += dc;
    }

    const int total_count = 1 + back_steps + forward_steps;
    if (total_count >= kWinLength) {
      // Toa do diem dau va diem cuoi cua chuoi quan lien tiep
      const int start_row = row - back_steps * dr;
      const int start_col = col - back_steps * dc;
      const int end_row = row + forward_steps * dr;
      const int end_col = col + forward_steps * dc;

      // 3. Kiem tra luat chan 2 dau (neu dang bat)
      if (state->block_two_ends_rule) {
        const int before_row = start_row - dr;
        const int before_col = start_col - dc;
        const int after_row = end_row + dr;
        const int after_col = end_col + dc;

        const bool blocked_before =
            IsInsideBoard(state->board_size, before_row, before_col) &&
            state->board[before_row][before_col] == opponent;
        const bool blocked_after =
            IsInsideBoard(state->board_size, after_row, after_col) &&
            state->board[after_row][after_col] == opponent;

        // Neu bi doi thu chan ca hai dau thi truc nay khong tinh thang
        if (blocked_before && blocked_after) {
          continue;
        }
      }

      // 4. Luu toa do dung 5 quan lien tiep de UI ve duong gach thang phat sang
      for (int i = 0; i < kWinLength; ++i) {
        state->winning_cells[i].row = start_row + i * dr;
        state->winning_cells[i].col = start_col + i * dc;
      }
      state->winning_count = kWinLength;
      return true;
    }
  }

  return false;
}

bool HandleMove(GameState* state, int row, int col) {
  if (state == nullptr || state->board == nullptr) {
    return false;
  }
  if (state->status != kStatusPlaying) {
    return false;
  }
  if (!IsInsideBoard(state->board_size, row, col)) {
    return false;
  }
  if (state->board[row][col] != kCellEmpty) {
    return false;
  }

  // Dat quan cua nguoi choi hien tai vao o (row, col)
  state->board[row][col] = state->current_player;
  state->last_move = {row, col};

  if (state->move_count < kMaxBoardCells) {
    state->move_history[state->move_count] = {row, col};
    ++state->move_count;
  }

  // Kiem tra thang ngay sau nuoc di vua danh
  if (CheckWin(state, row, col)) {
    if (state->current_player == kPlayerX) {
      state->status = kStatusWinX;
      ++state->score_x;
    } else {
      state->status = kStatusWinO;
      ++state->score_o;
    }
    return true;
  }

  // Kiem tra hoa khi toan bo ban co da duoc lap day
  if (state->move_count >= state->board_size * state->board_size) {
    state->status = kStatusDraw;
    ++state->score_draw;
    return true;
  }

  // Chua thang va chua hoa -> chuyen luot cho nguoi choi tiep theo
  state->current_player =
      (state->current_player == kPlayerX) ? kPlayerO : kPlayerX;
  return true;
}

void ToggleBlockTwoEndsRule(GameState* state) {
  if (state == nullptr) {
    return;
  }
  state->block_two_ends_rule = !state->block_two_ends_rule;
}

void ToggleTheme(GameState* state) {
  if (state == nullptr) {
    return;
  }
  state->theme = (state->theme == kThemeClassicWood) ? kThemeMinimalDark
                                                     : kThemeClassicWood;
}

void SetLoggedInUser(GameState* state, const char* username) {
  if (state == nullptr || username == nullptr) {
    return;
  }
  std::strncpy(state->current_username, username, kMaxUsernameLen - 1);
  state->current_username[kMaxUsernameLen - 1] = '\0';
  state->is_logged_in = true;
  ResetMatch(state);
}

void LogoutUser(GameState* state) {
  if (state == nullptr) {
    return;
  }
  state->is_logged_in = false;
  state->current_username[0] = '\0';
  state->score_x = 0;
  state->score_o = 0;
  state->score_draw = 0;
  ResetMatch(state);
  state->status = kStatusAuth;
}

void CleanupGame(GameState* state) {
  if (state == nullptr) {
    return;
  }

  // Giai phong mang dong 2 chieu va gan nullptr tranh con tro treo (dangling pointer)
  FreeBoard(state->board, state->board_size);
  state->board = nullptr;
  state->board_size = 0;
}
