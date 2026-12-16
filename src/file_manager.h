#ifndef CARO_SRC_FILE_MANAGER_H_
#define CARO_SRC_FILE_MANAGER_H_

#include "caro_logic.h"

// ============================================================================
// Module: file_manager.h
// Mo ta : Quan ly tao tai khoan, dang nhap va luu/doc ti so nguoi choi
//         bang thao tac file thuan thu tuc (khong class).
// ============================================================================

constexpr char kUsersFilePath[] = "data/users.txt";

// Kiem tra tinh hop le cua ten dang nhap hoac mat khau (khong rong, khong dau cach).
bool IsValidCredentialText(const char* text, int min_len);

// Dang ky tai khoan moi va ghi vao file du lieu.
// Tra ve true neu dang ky thanh cong; false neu trung ten hoac du lieu khong hop le.
bool RegisterAccount(const char* file_path,
                     const char* username,
                     const char* password,
                     char* out_message,
                     int out_message_size);

// Kiem tra dang nhap tai khoan. Neu dung, nap luon ti so (score_x, score_o, score_draw)
// vao GameState* state.
bool LoginAccount(const char* file_path,
                  const char* username,
                  const char* password,
                  GameState* state,
                  char* out_message,
                  int out_message_size);

// Cap nhat ti so cua tai khoan dang dang nhap vao file du lieu.
bool SaveAccountScores(const char* file_path, const GameState* state);

#endif  // CARO_SRC_FILE_MANAGER_H_
