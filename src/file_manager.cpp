#include "file_manager.h"

#include <cstdio>
#include <cstring>

namespace {

constexpr int kMaxStoredUsers = 256;

// Ban ghi du lieu tai khoan luu trong file data/users.txt (struct thuan du lieu)
struct UserRecord {
  char username[kMaxUsernameLen];
  char password[kMaxPasswordLen];
  int score_x;
  int score_o;
  int score_draw;
};

void CopyMessage(char* out_message, int out_message_size, const char* text) {
  if (out_message == nullptr || out_message_size <= 0) {
    return;
  }
  std::strncpy(out_message, text, static_cast<size_t>(out_message_size - 1));
  out_message[out_message_size - 1] = '\0';
}

// Doc toan bo danh sach tai khoan tu file van ban vao mang struct thuan tuy.
int LoadAllUserRecords(const char* file_path,
                       UserRecord* records,
                       int max_records) {
  if (file_path == nullptr || records == nullptr || max_records <= 0) {
    return 0;
  }

  std::FILE* fp = std::fopen(file_path, "r");
  if (fp == nullptr) {
    return 0;
  }

  int count = 0;
  while (count < max_records) {
    UserRecord rec = {};
    const int parsed = std::fscanf(fp, "%31s %31s %d %d %d",
                                   rec.username,
                                   rec.password,
                                   &rec.score_x,
                                   &rec.score_o,
                                   &rec.score_draw);
    if (parsed != 5) {
      break;
    }
    records[count] = rec;
    ++count;
  }

  std::fclose(fp);
  return count;
}

// Ghi toan bo danh sach tai khoan ra file van ban.
bool SaveAllUserRecords(const char* file_path,
                        const UserRecord* records,
                        int count) {
  if (file_path == nullptr || records == nullptr || count < 0) {
    return false;
  }

  std::FILE* fp = std::fopen(file_path, "w");
  if (fp == nullptr) {
    return false;
  }

  for (int i = 0; i < count; ++i) {
    std::fprintf(fp, "%s %s %d %d %d\n",
                 records[i].username,
                 records[i].password,
                 records[i].score_x,
                 records[i].score_o,
                 records[i].score_draw);
  }

  std::fclose(fp);
  return true;
}

}  // namespace

bool IsValidCredentialText(const char* text, int min_len) {
  if (text == nullptr) {
    return false;
  }
  const int len = static_cast<int>(std::strlen(text));
  if (len < min_len || len >= kMaxUsernameLen) {
    return false;
  }
  for (int i = 0; i < len; ++i) {
    const char ch = text[i];
    if (ch <= ' ' || ch > '~') {
      return false;  // Khong cho phep khoang trang hoac ky tu dieu khien
    }
  }
  return true;
}

bool RegisterAccount(const char* file_path,
                     const char* username,
                     const char* password,
                     char* out_message,
                     int out_message_size) {
  if (!IsValidCredentialText(username, 3)) {
    CopyMessage(out_message, out_message_size,
                "Ten dang nhap phai >= 3 ky tu, khong co dau cach.");
    return false;
  }
  if (!IsValidCredentialText(password, 4)) {
    CopyMessage(out_message, out_message_size,
                "Mat khau phai >= 4 ky tu, khong co dau cach.");
    return false;
  }

  UserRecord records[kMaxStoredUsers];
  const int count = LoadAllUserRecords(file_path, records, kMaxStoredUsers);

  // Kiem tra trung ten tai khoan
  for (int i = 0; i < count; ++i) {
    if (std::strcmp(records[i].username, username) == 0) {
      CopyMessage(out_message, out_message_size,
                  "Ten tai khoan da ton tai! Hay chon ten khac.");
      return false;
    }
  }

  if (count >= kMaxStoredUsers) {
    CopyMessage(out_message, out_message_size,
                "Danh sach tai khoan da day.");
    return false;
  }

  UserRecord new_rec = {};
  std::strncpy(new_rec.username, username, kMaxUsernameLen - 1);
  std::strncpy(new_rec.password, password, kMaxPasswordLen - 1);
  new_rec.score_x = 0;
  new_rec.score_o = 0;
  new_rec.score_draw = 0;
  records[count] = new_rec;

  if (!SaveAllUserRecords(file_path, records, count + 1)) {
    CopyMessage(out_message, out_message_size,
                "Khong the luu file data/users.txt!");
    return false;
  }

  CopyMessage(out_message, out_message_size,
              "Tao tai khoan thanh cong! Ban co the dang nhap ngay.");
  return true;
}

bool LoginAccount(const char* file_path,
                  const char* username,
                  const char* password,
                  GameState* state,
                  char* out_message,
                  int out_message_size) {
  if (state == nullptr) {
    return false;
  }
  if (!IsValidCredentialText(username, 3) || !IsValidCredentialText(password, 1)) {
    CopyMessage(out_message, out_message_size,
                "Vui long nhap ten dang nhap va mat khau hop le.");
    return false;
  }

  UserRecord records[kMaxStoredUsers];
  const int count = LoadAllUserRecords(file_path, records, kMaxStoredUsers);

  for (int i = 0; i < count; ++i) {
    if (std::strcmp(records[i].username, username) == 0) {
      if (std::strcmp(records[i].password, password) == 0) {
        state->score_x = records[i].score_x;
        state->score_o = records[i].score_o;
        state->score_draw = records[i].score_draw;
        SetLoggedInUser(state, username);
        CopyMessage(out_message, out_message_size, "Dang nhap thanh cong!");
        return true;
      }
      CopyMessage(out_message, out_message_size, "Sai mat khau!");
      return false;
    }
  }

  CopyMessage(out_message, out_message_size, "Tai khoan khong ton tai!");
  return false;
}

bool SaveAccountScores(const char* file_path, const GameState* state) {
  if (state == nullptr || !state->is_logged_in ||
      std::strcmp(state->current_username, "Khach") == 0) {
    return false;
  }

  UserRecord records[kMaxStoredUsers];
  const int count = LoadAllUserRecords(file_path, records, kMaxStoredUsers);

  for (int i = 0; i < count; ++i) {
    if (std::strcmp(records[i].username, state->current_username) == 0) {
      records[i].score_x = state->score_x;
      records[i].score_o = state->score_o;
      records[i].score_draw = state->score_draw;
      return SaveAllUserRecords(file_path, records, count);
    }
  }

  return false;
}
