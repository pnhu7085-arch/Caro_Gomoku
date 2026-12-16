#ifndef CARO_SRC_CARO_LOGIC_H_
#define CARO_SRC_CARO_LOGIC_H_

// ============================================================================
// Module: caro_logic.h
// Mo ta : Dinh nghia hang so, kieu du lieu thuan tuy (POD struct/enum) va
//         cac ham xu ly logic game Co Caro (Gomoku - 5 quan lien tiep).
// Chuan : 100% lap trinh huong thu tuc (khong class, khong ham trong struct).
// ============================================================================

constexpr int kDefaultBoardSize = 15;
constexpr int kWinLength = 5;
constexpr int kMaxBoardCells = 25 * 25;
constexpr int kMaxUsernameLen = 32;
constexpr int kMaxPasswordLen = 32;

// Gia tri moi o tren ban co (luu trong mang dong int** board)
constexpr int kCellEmpty = 0;
constexpr int kPlayerX = 1;
constexpr int kPlayerO = 2;

// Trang thai cua chuong trinh va van co (State Machine)
enum GameStatus {
  kStatusAuth = 0,     // Man hinh Dang nhap / Tao tai khoan
  kStatusPlaying = 1,  // Dang thi dau
  kStatusWinX = 2,     // Nguoi choi X chien thang
  kStatusWinO = 3,     // Nguoi choi O chien thang
  kStatusDraw = 4      // Hoa (ban co da day)
};

// Che do choi
enum GameMode {
  kModePvP = 0,  // Nguoi vs Nguoi (Version 1.0)
  kModePvE = 1   // Nguoi vs May AI (Version 2.0)
};

// Chu de giao dien (UI/UX Pro Max)
enum ThemeType {
  kThemeClassicWood = 0,  // Go co dien am ap
  kThemeMinimalDark = 1   // Dark Mode toi gian
};

// Toa do mot o tren luoi ban co (du lieu thuan tuy)
struct GridPos {
  int row;
  int col;
};

// Cau truc du lieu trung tam cua toan bo tro choi (100% du lieu thuan tuy).
// Moi ham xu ly se nhan con tro GameState* state (hoac const GameState* state).
struct GameState {
  int** board;                           // Con tro cap 2 cap phat dong N x N
  int board_size;                        // Kich thuoc ban co (mac dinh 15)
  int current_player;                    // Luot hien tai: kPlayerX hoac kPlayerO
  int score_x;                           // So van thang cua X
  int score_o;                           // So van thang cua O
  int score_draw;                        // So van hoa
  GameStatus status;                     // Trang thai hien tai cua van dau
  GameMode mode;                         // Che do PvP / PvE
  ThemeType theme;                       // Chu de Go co dien / Dark Mode
  bool block_two_ends_rule;              // true: Luat chan 2 dau; false: Khong chan
  GridPos last_move;                     // Toa do nuoc di vua danh (-1, -1 neu chua co)
  GridPos winning_cells[kWinLength];     // Toa do 5 quan thang lien tiep
  int winning_count;                     // 0 neu chua thang, 5 neu da thang
  GridPos move_history[kMaxBoardCells];  // Lich su nuoc di (phuc vu Undo/Hoa)
  int move_count;                        // Tong so nuoc da danh trong van

  // Thong tin phien tai khoan nguoi choi (thuan mang ky tu C)
  bool is_logged_in;
  char current_username[kMaxUsernameLen];
};

// Cap phat dong mang 2 chieu size x size bang con tro cap 2 (int**).
int** CreateBoard(int size);

// Giai phong bo nho mang dong 2 chieu chong ro ri bo nho (memory leak).
void FreeBoard(int** board, int size);

// Kiem tra toa do (row, col) co nam trong bien ban co hay khong.
bool IsInsideBoard(int board_size, int row, int col);

// Khoi tao trang thai ban dau cho GameState va cap phat ban co int**.
void InitGame(GameState* state, int board_size, GameMode mode);

// Reset ban co de bat dau van moi (giu nguyen ti so, tai khoan, luat, theme).
void ResetMatch(GameState* state);

// Xu ly mot nuoc di tai o (row, col). Tra ve true neu nuoc di hop le.
bool HandleMove(GameState* state, int row, int col);

// Kiem tra chien thang bang giai thuat duyet 8 huong gom thanh 4 truc O(1).
// Ho tro ca 2 luat: chan 2 dau va khong chan 2 dau.
bool CheckWin(GameState* state, int row, int col);

// Doi luat choi giua Chan 2 dau va Khong chan.
void ToggleBlockTwoEndsRule(GameState* state);

// Doi chu de giao dien giua Go co dien va Dark Mode.
void ToggleTheme(GameState* state);

// Gan trang thai dang nhap thanh cong cho GameState.
void SetLoggedInUser(GameState* state, const char* username);

// Dang xuat tai khoan hien tai va quay ve man hinh Auth.
void LogoutUser(GameState* state);

// Giai phong toan bo tai nguyen dong truoc khi thoat chuong trinh.
void CleanupGame(GameState* state);

#endif  // CARO_SRC_CARO_LOGIC_H_
