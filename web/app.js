// ============================================================================
// Caro Arena — Bản Web HTML5/JS (Version 1.0 + Trang Chính + Sảnh Đấu)
// Luồng màn hình:
//   1. Trang chính (Landing) — mở ngay khi vào web, có nút Đăng nhập / Đăng ký
//   2. Modal Đăng nhập / Đăng ký (<dialog>)
//   3. Sảnh Đấu (Lobby) — Chọn chế độ, Tìm & Tạo phòng, Kết bạn, Hồ sơ
//   4. Sân Đấu Cờ Caro 15x15 — Đồng bộ 1-1 thuật toán CheckWin 4 trục (C++)
// ============================================================================

const BOARD_SIZE = 15;
const WIN_LENGTH = 5;
const CELL_EMPTY = 0;
const PLAYER_X = 1;
const PLAYER_O = 2;

const STORAGE_USERS_KEY = "caro_v1_users";
const STORAGE_SESSION_KEY = "caro_v1_session";
const STORAGE_THEME_KEY = "caro_v1_theme";
const STORAGE_ROOMS_KEY = "caro_v1_rooms";

const HOSHI_POINTS = new Set(["3,3", "3,11", "7,7", "11,3", "11,11"]);

// Danh sách người chơi cộng đồng mẫu để trải nghiệm tìm kiếm & kết bạn ngay
const COMMUNITY_PLAYERS = [
  { username: "MinhKhoa_KTLT", code: "#CR-1024", online: true, rank: "Cao Thủ" },
  { username: "LinhChi_Caro", code: "#CR-2048", online: true, rank: "Kỳ Thủ" },
  { username: "HoangNam_Pro", code: "#CR-3091", online: true, rank: "Đại Kiện Tướng" },
  { username: "TuanAnh_2026", code: "#CR-4115", online: false, rank: "Kỳ Thủ" },
  { username: "ThuHa_Gomoku", code: "#CR-5208", online: true, rank: "Tân Thủ" },
];

// Danh sách phòng mẫu ban đầu
const DEFAULT_ROOMS = [
  {
    id: "CARO-101",
    name: "Phòng Giao Lưu KTLT",
    host: "MinhKhoa_KTLT",
    blockTwoEndsRule: true,
    players: 1,
    password: "",
  },
  {
    id: "CARO-204",
    name: "Cao Thủ Chặn 2 Đầu",
    host: "HoangNam_Pro",
    blockTwoEndsRule: true,
    players: 2,
    password: "",
  },
  {
    id: "CARO-309",
    name: "Đánh Nhanh Không Chặn",
    host: "LinhChi_Caro",
    blockTwoEndsRule: false,
    players: 1,
    password: "",
  },
  {
    id: "CARO-415",
    name: "Phòng Riêng Nhóm Đồ Án (Pass: 1234)",
    host: "ThuHa_Gomoku",
    blockTwoEndsRule: true,
    players: 1,
    password: "1234",
  },
];

// Trạng thái trung tâm của ứng dụng & ván cờ (tương đương struct GameState C++)
const gameState = {
  screen: "LANDING", // LANDING | LOBBY | GAME
  lobbyTab: "modes", // modes | rooms | friends | profile
  roomFilter: "all", // all | waiting | block | open
  roomSearch: "",
  friendSearch: "",

  board: [],
  boardSize: BOARD_SIZE,
  currentPlayer: PLAYER_X,
  scoreX: 0,
  scoreO: 0,
  scoreDraw: 0,
  status: "PLAYING", // PLAYING | WIN_X | WIN_O | DRAW
  theme: "wood",
  blockTwoEndsRule: true,
  lastMove: { row: -1, col: -1 },
  winningCells: [],
  moveCount: 0,

  currentUser: null, // null nếu đang ở Khách/chưa đăng nhập
  activeRoom: {
    id: "LOCAL",
    name: "Đấu 2 Người (PvP)",
    opponentName: "Người chơi O",
  },
};

// ============================================================================
// 1. TIỆN ÍCH AN TOÀN & LƯU TRỮ DỮ LIỆU (LOCALSTORAGE)
// ============================================================================
function escapeHtml(text) {
  return String(text)
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;")
    .replace(/'/g, "&#39;");
}

function generateFriendCode(username) {
  let hash = 0;
  for (let i = 0; i < username.length; i++) {
    hash = (hash * 31 + username.charCodeAt(i)) % 9000;
  }
  return `#CR-${1000 + Math.abs(hash)}`;
}

function computeRank(totalWins) {
  if (totalWins >= 20) return "Đại Kiện Tướng";
  if (totalWins >= 10) return "Cao Thủ";
  if (totalWins >= 3) return "Kỳ Thủ";
  return "Tân Thủ";
}

function showToast(message) {
  const container = document.getElementById("toast-container");
  const item = document.createElement("div");
  item.className = "toast";
  item.textContent = message;
  container.appendChild(item);
  setTimeout(() => {
    item.remove();
  }, 3000);
}

function loadUsersMap() {
  try {
    const raw = localStorage.getItem(STORAGE_USERS_KEY);
    const parsed = raw ? JSON.parse(raw) : {};
    // Chuẩn hóa tài khoản cũ (nếu đã tạo từ bản trước) để có đủ danh sách bạn bè
    for (const key of Object.keys(parsed)) {
      const u = parsed[key];
      if (!u.code) u.code = generateFriendCode(u.username || key);
      if (!Array.isArray(u.friends)) u.friends = [];
      if (!Array.isArray(u.incomingRequests)) u.incomingRequests = ["LinhChi_Caro"];
      if (!Array.isArray(u.outgoingRequests)) u.outgoingRequests = [];
    }
    return parsed;
  } catch {
    return {};
  }
}

function saveUsersMap(users) {
  localStorage.setItem(STORAGE_USERS_KEY, JSON.stringify(users));
}

function loadRoomsList() {
  try {
    const raw = localStorage.getItem(STORAGE_ROOMS_KEY);
    if (raw) {
      const parsed = JSON.parse(raw);
      if (Array.isArray(parsed) && parsed.length > 0) {
        return parsed;
      }
    }
  } catch {
    // Fallback sang danh sách mẫu
  }
  const cloned = DEFAULT_ROOMS.map((r) => ({ ...r }));
  localStorage.setItem(STORAGE_ROOMS_KEY, JSON.stringify(cloned));
  return cloned;
}

function saveRoomsList(rooms) {
  localStorage.setItem(STORAGE_ROOMS_KEY, JSON.stringify(rooms));
}

function isValidCredential(text, minLen) {
  if (!text || text.length < minLen || text.length > 30) {
    return false;
  }
  return !/\s/.test(text);
}

// ============================================================================
// 2. QUẢN LÝ TÀI KHOẢN (ĐĂNG KÝ, ĐĂNG NHẬP, LƯU TỈ SỐ)
// ============================================================================
function registerAccount(username, password, confirmPassword) {
  if (!isValidCredential(username, 3)) {
    return { ok: false, message: "Tên đăng nhập phải từ 3–30 ký tự, không chứa dấu cách." };
  }
  if (!isValidCredential(password, 4)) {
    return { ok: false, message: "Mật khẩu phải từ 4–30 ký tự, không chứa dấu cách." };
  }
  if (password !== confirmPassword) {
    return { ok: false, message: "Mật khẩu xác nhận không khớp!" };
  }

  const users = loadUsersMap();
  const isReservedBot = COMMUNITY_PLAYERS.some(
    (p) => p.username.toLowerCase() === username.toLowerCase()
  );
  if (users[username] || isReservedBot || username.toLowerCase() === "khach") {
    return { ok: false, message: "Tên tài khoản đã tồn tại! Hãy chọn tên khác." };
  }

  users[username] = {
    username,
    password,
    code: generateFriendCode(username),
    scoreX: 0,
    scoreO: 0,
    scoreDraw: 0,
    friends: [],
    incomingRequests: ["LinhChi_Caro"],
    outgoingRequests: [],
    createdAt: new Date().toISOString(),
  };
  saveUsersMap(users);
  return { ok: true, message: "Đăng ký thành công! Bạn có thể đăng nhập ngay." };
}

function loginAccount(username, password) {
  if (!isValidCredential(username, 3) || !password) {
    return { ok: false, message: "Vui lòng nhập đầy đủ tên đăng nhập và mật khẩu." };
  }

  const users = loadUsersMap();
  const record = users[username];
  if (!record) {
    return { ok: false, message: "Tài khoản không tồn tại!" };
  }
  if (record.password !== password) {
    return { ok: false, message: "Sai mật khẩu! Vui lòng kiểm tra lại." };
  }

  gameState.currentUser = username;
  gameState.scoreX = record.scoreX || 0;
  gameState.scoreO = record.scoreO || 0;
  gameState.scoreDraw = record.scoreDraw || 0;
  localStorage.setItem(STORAGE_SESSION_KEY, username);
  return { ok: true, message: "Đăng nhập thành công!" };
}

function persistCurrentUserScores() {
  if (!gameState.currentUser) {
    return;
  }
  const users = loadUsersMap();
  if (users[gameState.currentUser]) {
    users[gameState.currentUser].scoreX = gameState.scoreX;
    users[gameState.currentUser].scoreO = gameState.scoreO;
    users[gameState.currentUser].scoreDraw = gameState.scoreDraw;
    saveUsersMap(users);
  }
}

// ============================================================================
// 3. QUẢN LÝ KẾT BẠN (TÌM NGƯỜI CHƠI, GỬI / CHẤP NHẬN / TỪ CHỐI LỜI MỜI)
// ============================================================================
function getAllDiscoverablePlayers() {
  const users = loadUsersMap();
  const map = new Map();

  for (const bot of COMMUNITY_PLAYERS) {
    map.set(bot.username, { ...bot, isRealUser: false });
  }
  for (const username of Object.keys(users)) {
    const u = users[username];
    const wins = (u.scoreX || 0) + (u.scoreO || 0);
    map.set(username, {
      username,
      code: u.code || generateFriendCode(username),
      online: true,
      rank: computeRank(wins),
      isRealUser: true,
    });
  }
  return Array.from(map.values());
}

function sendFriendRequest(targetUsername) {
  if (!gameState.currentUser || targetUsername === gameState.currentUser) {
    return { ok: false, message: "Không thể tự kết bạn với chính mình." };
  }
  const users = loadUsersMap();
  const me = users[gameState.currentUser];
  if (!me) return { ok: false, message: "Vui lòng đăng nhập lại." };

  if (me.friends.includes(targetUsername)) {
    return { ok: false, message: `Bạn và ${targetUsername} đã là bạn bè.` };
  }
  if (me.outgoingRequests.includes(targetUsername)) {
    return { ok: false, message: `Đã gửi lời mời tới ${targetUsername} trước đó.` };
  }

  // Nếu người kia đã gửi lời mời cho mình -> tự động chấp nhận luôn
  if (me.incomingRequests.includes(targetUsername)) {
    return acceptFriendRequest(targetUsername);
  }

  me.outgoingRequests.push(targetUsername);
  if (users[targetUsername]) {
    if (!users[targetUsername].incomingRequests.includes(gameState.currentUser)) {
      users[targetUsername].incomingRequests.push(gameState.currentUser);
    }
  }
  saveUsersMap(users);
  return { ok: true, message: `Đã gửi lời mời kết bạn tới ${targetUsername}!` };
}

function acceptFriendRequest(senderUsername) {
  const users = loadUsersMap();
  const me = users[gameState.currentUser];
  if (!me) return { ok: false, message: "Vui lòng đăng nhập lại." };

  me.incomingRequests = me.incomingRequests.filter((name) => name !== senderUsername);
  me.outgoingRequests = me.outgoingRequests.filter((name) => name !== senderUsername);
  if (!me.friends.includes(senderUsername)) {
    me.friends.push(senderUsername);
  }

  if (users[senderUsername]) {
    users[senderUsername].outgoingRequests = users[senderUsername].outgoingRequests.filter(
      (name) => name !== gameState.currentUser
    );
    if (!users[senderUsername].friends.includes(gameState.currentUser)) {
      users[senderUsername].friends.push(gameState.currentUser);
    }
  }
  saveUsersMap(users);
  return { ok: true, message: `Đã trở thành bạn bè với ${senderUsername}!` };
}

function declineFriendRequest(senderUsername) {
  const users = loadUsersMap();
  const me = users[gameState.currentUser];
  if (!me) return;
  me.incomingRequests = me.incomingRequests.filter((name) => name !== senderUsername);
  if (users[senderUsername]) {
    users[senderUsername].outgoingRequests = users[senderUsername].outgoingRequests.filter(
      (name) => name !== gameState.currentUser
    );
  }
  saveUsersMap(users);
}

function removeFriend(friendUsername) {
  const users = loadUsersMap();
  const me = users[gameState.currentUser];
  if (!me) return;
  me.friends = me.friends.filter((name) => name !== friendUsername);
  if (users[friendUsername]) {
    users[friendUsername].friends = users[friendUsername].friends.filter(
      (name) => name !== gameState.currentUser
    );
  }
  saveUsersMap(users);
}

// ============================================================================
// 4. LOGIC BÀN CỜ CARO 15x15 (ĐỒNG BỘ 1-1 VỚI C++ caro_logic.cpp)
// ============================================================================
function createBoard(size) {
  const board = [];
  for (let r = 0; r < size; r++) {
    board.push(new Array(size).fill(CELL_EMPTY));
  }
  return board;
}

function isInsideBoard(size, row, col) {
  return row >= 0 && row < size && col >= 0 && col < size;
}

function resetMatch(state) {
  state.board = createBoard(state.boardSize);
  state.currentPlayer = PLAYER_X;
  state.status = "PLAYING";
  state.lastMove = { row: -1, col: -1 };
  state.winningCells = [];
  state.moveCount = 0;
}

// Duyệt 8 hướng gom thành 4 trục O(1), hỗ trợ Luật chặn 2 đầu / Không chặn
function checkWin(state, row, col) {
  const player = state.board[row][col];
  if (player === CELL_EMPTY) {
    return false;
  }
  const opponent = player === PLAYER_X ? PLAYER_O : PLAYER_X;
  const DELTA_ROW = [0, 1, 1, 1];
  const DELTA_COL = [1, 0, 1, -1];

  for (let axis = 0; axis < 4; axis++) {
    const dr = DELTA_ROW[axis];
    const dc = DELTA_COL[axis];

    let backSteps = 0;
    let r = row - dr;
    let c = col - dc;
    while (isInsideBoard(state.boardSize, r, c) && state.board[r][c] === player) {
      backSteps++;
      r -= dr;
      c -= dc;
    }

    let forwardSteps = 0;
    r = row + dr;
    c = col + dc;
    while (isInsideBoard(state.boardSize, r, c) && state.board[r][c] === player) {
      forwardSteps++;
      r += dr;
      c += dc;
    }

    const totalCount = 1 + backSteps + forwardSteps;
    if (totalCount >= WIN_LENGTH) {
      const startRow = row - backSteps * dr;
      const startCol = col - backSteps * dc;
      const endRow = row + forwardSteps * dr;
      const endCol = col + forwardSteps * dc;

      if (state.blockTwoEndsRule) {
        const beforeRow = startRow - dr;
        const beforeCol = startCol - dc;
        const afterRow = endRow + dr;
        const afterCol = endCol + dc;

        const blockedBefore =
          isInsideBoard(state.boardSize, beforeRow, beforeCol) &&
          state.board[beforeRow][beforeCol] === opponent;
        const blockedAfter =
          isInsideBoard(state.boardSize, afterRow, afterCol) &&
          state.board[afterRow][afterCol] === opponent;

        if (blockedBefore && blockedAfter) {
          continue;
        }
      }

      state.winningCells = [];
      for (let i = 0; i < WIN_LENGTH; i++) {
        state.winningCells.push({
          row: startRow + i * dr,
          col: startCol + i * dc,
        });
      }
      return true;
    }
  }
  return false;
}

function handleMove(state, row, col) {
  if (state.status !== "PLAYING") {
    return false;
  }
  if (!isInsideBoard(state.boardSize, row, col) || state.board[row][col] !== CELL_EMPTY) {
    return false;
  }

  state.board[row][col] = state.currentPlayer;
  state.lastMove = { row, col };
  state.moveCount++;

  if (checkWin(state, row, col)) {
    if (state.currentPlayer === PLAYER_X) {
      state.status = "WIN_X";
      state.scoreX++;
    } else {
      state.status = "WIN_O";
      state.scoreO++;
    }
    persistCurrentUserScores();
    return true;
  }

  if (state.moveCount >= state.boardSize * state.boardSize) {
    state.status = "DRAW";
    state.scoreDraw++;
    persistCurrentUserScores();
    return true;
  }

  state.currentPlayer = state.currentPlayer === PLAYER_X ? PLAYER_O : PLAYER_X;
  return true;
}

// ============================================================================
// 5. THAM CHIẾU DOM & ĐIỀU HƯỚNG MÀN HÌNH
// ============================================================================
const dom = {
  landingScreen: document.getElementById("landing-screen"),
  lobbyScreen: document.getElementById("lobby-screen"),
  gameScreen: document.getElementById("game-screen"),

  heroPreviewGrid: document.getElementById("hero-preview-grid"),
  btnLandingTheme: document.getElementById("btn-landing-theme"),
  btnOpenLogin: document.getElementById("btn-open-login"),
  btnOpenRegister: document.getElementById("btn-open-register"),
  btnPlayGuestHero: document.getElementById("btn-play-guest-hero"),
  btnHeroLogin: document.getElementById("btn-hero-login"),

  authModal: document.getElementById("auth-modal"),
  btnCloseAuth: document.getElementById("btn-close-auth"),
  tabLogin: document.getElementById("tab-login"),
  tabRegister: document.getElementById("tab-register"),
  loginForm: document.getElementById("login-form"),
  registerForm: document.getElementById("register-form"),
  authFeedback: document.getElementById("auth-feedback"),

  lobbyUserAvatar: document.getElementById("lobby-user-avatar"),
  lobbyUserName: document.getElementById("lobby-user-name"),
  lobbyUserCode: document.getElementById("lobby-user-code"),
  btnLobbyTheme: document.getElementById("btn-lobby-theme"),
  btnLobbyLogout: document.getElementById("btn-lobby-logout"),
  navRoomsCount: document.getElementById("nav-rooms-count"),
  navRequestsCount: document.getElementById("nav-requests-count"),
  lobbyStatX: document.getElementById("lobby-stat-x"),
  lobbyStatO: document.getElementById("lobby-stat-o"),
  lobbyStatDraw: document.getElementById("lobby-stat-draw"),
  lobbyStatFriends: document.getElementById("lobby-stat-friends"),
  lobbyDefaultRule: document.getElementById("lobby-default-rule"),

  btnModePvp: document.getElementById("btn-mode-pvp"),
  btnModeQuickmatch: document.getElementById("btn-mode-quickmatch"),
  btnModeOpenCreate: document.getElementById("btn-mode-open-create"),

  btnToggleCreateRoom: document.getElementById("btn-toggle-create-room"),
  btnCancelCreateRoom: document.getElementById("btn-cancel-create-room"),
  createRoomForm: document.getElementById("create-room-form"),
  roomSearchInput: document.getElementById("room-search-input"),
  roomsList: document.getElementById("rooms-list"),

  friendSearchInput: document.getElementById("friend-search-input"),
  friendFeedback: document.getElementById("friend-feedback"),
  friendSearchResults: document.getElementById("friend-search-results"),
  friendRequestsList: document.getElementById("friend-requests-list"),
  friendsList: document.getElementById("friends-list"),

  profileAvatarLg: document.getElementById("profile-avatar-lg"),
  profileUsername: document.getElementById("profile-username"),
  profileCode: document.getElementById("profile-code"),
  profileRank: document.getElementById("profile-rank"),
  profileScoreX: document.getElementById("profile-score-x"),
  profileScoreO: document.getElementById("profile-score-o"),
  profileScoreDraw: document.getElementById("profile-score-draw"),
  profileFriendCount: document.getElementById("profile-friend-count"),

  btnBackLobby: document.getElementById("btn-back-lobby"),
  gameRoomTitle: document.getElementById("game-room-title"),
  gameRoomCode: document.getElementById("game-room-code"),
  userAvatar: document.getElementById("user-avatar"),
  userName: document.getElementById("user-name"),
  btnGameLoginPrompt: document.getElementById("btn-game-login-prompt"),
  btnThemeToggle: document.getElementById("btn-theme-toggle"),
  btnLogout: document.getElementById("btn-logout"),

  coordTop: document.getElementById("coord-top"),
  coordLeft: document.getElementById("coord-left"),
  boardEl: document.getElementById("caro-board"),
  winLineSvg: document.getElementById("win-line-svg"),
  statusCard: document.getElementById("status-card"),
  statusTitle: document.getElementById("status-title"),
  statusDesc: document.getElementById("status-desc"),
  labelPlayerX: document.getElementById("label-player-x"),
  labelPlayerO: document.getElementById("label-player-o"),
  scoreX: document.getElementById("score-x"),
  scoreO: document.getElementById("score-o"),
  scoreDraw: document.getElementById("score-draw"),
  moveCount: document.getElementById("move-count"),
  ruleToggle: document.getElementById("rule-block-toggle"),
  ruleLabel: document.getElementById("rule-label"),
  ruleHint: document.getElementById("rule-hint"),
  btnResetBoard: document.getElementById("btn-reset-board"),
  btnResetScores: document.getElementById("btn-reset-scores"),
};

let lastModalOpener = null;

function applyTheme(theme) {
  gameState.theme = theme;
  document.documentElement.setAttribute("data-theme", theme);
  localStorage.setItem(STORAGE_THEME_KEY, theme);
  const label = theme === "wood" ? "Theme: Gỗ Cổ Điển" : "Theme: Dark Mode";
  dom.btnLandingTheme.textContent = label;
  dom.btnLobbyTheme.textContent = label;
  dom.btnThemeToggle.textContent = label;
}

function updateLandingAuthButtons() {
  if (gameState.currentUser) {
    dom.btnOpenLogin.textContent = `Sảnh Đấu (${gameState.currentUser})`;
    dom.btnHeroLogin.textContent = `Tiếp tục vào Sảnh Đấu (${gameState.currentUser})`;
    dom.btnOpenRegister.classList.add("hidden");
  } else {
    dom.btnOpenLogin.textContent = "Đăng nhập";
    dom.btnHeroLogin.textContent = "Đăng nhập vào Sảnh Đấu";
    dom.btnOpenRegister.classList.remove("hidden");
  }
}

function showScreen(screenName) {
  gameState.screen = screenName;
  dom.landingScreen.classList.toggle("hidden", screenName !== "LANDING");
  dom.lobbyScreen.classList.toggle("hidden", screenName !== "LOBBY");
  dom.gameScreen.classList.toggle("hidden", screenName !== "GAME");

  if (screenName === "LANDING") {
    updateLandingAuthButtons();
  } else if (screenName === "LOBBY") {
    renderLobby();
  } else if (screenName === "GAME") {
    renderGameHeader();
    renderBoard(gameState);
    renderSidePanel(gameState);
  }
}

function openAuthModal(mode, openerEl) {
  lastModalOpener = openerEl || null;
  switchAuthTab(mode);
  setAuthFeedback("", false);
  if (!dom.authModal.open) {
    dom.authModal.showModal();
  }
  const focusTarget =
    mode === "register"
      ? document.getElementById("reg-username")
      : document.getElementById("login-username");
  focusTarget.focus();
}

function closeAuthModal() {
  if (dom.authModal.open) {
    dom.authModal.close();
  }
}

function switchAuthTab(mode) {
  const isRegister = mode === "register";
  dom.tabLogin.classList.toggle("active", !isRegister);
  dom.tabLogin.setAttribute("aria-selected", String(!isRegister));
  dom.tabRegister.classList.toggle("active", isRegister);
  dom.tabRegister.setAttribute("aria-selected", String(isRegister));
  dom.loginForm.classList.toggle("hidden", isRegister);
  dom.registerForm.classList.toggle("hidden", !isRegister);
}

function setAuthFeedback(message, isError) {
  dom.authFeedback.textContent = message;
  dom.authFeedback.className = "auth-feedback " + (isError ? "error" : "success");
}

function renderHeroPreviewBoard() {
  dom.heroPreviewGrid.innerHTML = "";
  const winSet = new Set(["1,1", "2,2", "3,3", "4,4", "5,5"]);
  const oSet = new Set(["1,3", "2,3", "3,2", "4,2", "5,3", "2,4"]);

  for (let r = 0; r < 7; r++) {
    for (let c = 0; c < 7; c++) {
      const cell = document.createElement("div");
      cell.className = "preview-cell";
      const key = `${r},${c}`;
      if (winSet.has(key)) {
        cell.classList.add("win-cell", "mark-x");
        cell.textContent = "X";
      } else if (oSet.has(key)) {
        cell.classList.add("mark-o");
        cell.textContent = "O";
      }
      dom.heroPreviewGrid.appendChild(cell);
    }
  }
}

// ============================================================================
// 6. RENDER SẢNH ĐẤU (LOBBY: CHẾ ĐỘ, PHÒNG, BẠN BÈ, HỒ SƠ)
// ============================================================================
function switchLobbyTab(tabName) {
  gameState.lobbyTab = tabName;
  document.querySelectorAll(".lobby-nav-btn").forEach((btn) => {
    btn.classList.toggle("active", btn.dataset.lobbyTab === tabName);
  });
  ["modes", "rooms", "friends", "profile"].forEach((name) => {
    document
      .getElementById(`lobby-tab-${name}`)
      .classList.toggle("hidden", name !== tabName);
  });
  renderLobby();
}

function renderLobby() {
  if (!gameState.currentUser) {
    showScreen("LANDING");
    return;
  }

  const users = loadUsersMap();
  const me = users[gameState.currentUser];
  if (!me) {
    logoutSession();
    return;
  }

  const rooms = loadRoomsList();
  const code = me.code || generateFriendCode(me.username);

  dom.lobbyUserName.textContent = me.username;
  dom.lobbyUserAvatar.textContent = me.username.charAt(0).toUpperCase();
  dom.lobbyUserCode.textContent = code;

  dom.lobbyStatX.textContent = String(me.scoreX || 0);
  dom.lobbyStatO.textContent = String(me.scoreO || 0);
  dom.lobbyStatDraw.textContent = String(me.scoreDraw || 0);
  dom.lobbyStatFriends.textContent = String(me.friends.length);
  dom.lobbyDefaultRule.checked = gameState.blockTwoEndsRule;

  dom.navRoomsCount.textContent = String(rooms.length);
  if (me.incomingRequests.length > 0) {
    dom.navRequestsCount.textContent = String(me.incomingRequests.length);
    dom.navRequestsCount.classList.remove("hidden");
  } else {
    dom.navRequestsCount.classList.add("hidden");
  }

  renderRoomsList(rooms);
  renderFriendsPanels(me);
  renderProfilePanel(me, code);
}

function renderRoomsList(rooms) {
  const query = gameState.roomSearch.trim().toLowerCase();
  const filtered = rooms.filter((room) => {
    if (gameState.roomFilter === "waiting" && room.players >= 2) return false;
    if (gameState.roomFilter === "block" && !room.blockTwoEndsRule) return false;
    if (gameState.roomFilter === "open" && room.blockTwoEndsRule) return false;
    if (query) {
      const haystack = `${room.id} ${room.name} ${room.host}`.toLowerCase();
      return haystack.includes(query);
    }
    return true;
  });

  dom.roomsList.innerHTML = "";
  if (filtered.length === 0) {
    dom.roomsList.innerHTML =
      '<div class="empty-state">Không tìm thấy phòng phù hợp. Bạn có thể bấm "+ Tạo phòng mới" ở góc trên!</div>';
    return;
  }

  for (const room of filtered) {
    const isWaiting = room.players < 2;
    const ruleText = room.blockTwoEndsRule ? "Chặn 2 đầu" : "Không chặn";
    const lockText = room.password ? " • Có mật khẩu" : " • Công khai";

    const card = document.createElement("article");
    card.className = "room-card";
    card.innerHTML = `
      <div class="room-card-top">
        <span class="room-code-badge">#${escapeHtml(room.id)}</span>
        <span class="room-status-pill ${isWaiting ? "waiting" : "full"}">
          ${isWaiting ? "Đang chờ (1/2)" : "Đang đấu (2/2)"}
        </span>
      </div>
      <h3>${escapeHtml(room.name)}</h3>
      <div class="room-meta">
        <span>Chủ phòng: <strong>${escapeHtml(room.host)}</strong></span>
        <span>Luật: <strong>${ruleText}</strong>${lockText}</span>
      </div>
      <div class="room-card-footer">
        <span class="room-meta">Bàn cờ 15×15</span>
        <button type="button" class="btn ${isWaiting ? "btn-primary" : "btn-secondary"} btn-sm"
          data-join-room="${escapeHtml(room.id)}" ${isWaiting ? "" : "disabled"}>
          ${isWaiting ? "Vào phòng" : "Phòng đã đầy"}
        </button>
      </div>
    `;
    dom.roomsList.appendChild(card);
  }
}

function renderFriendsPanels(me) {
  // 1. Kết quả tìm kiếm người chơi
  const allPlayers = getAllDiscoverablePlayers().filter(
    (p) => p.username !== me.username
  );
  const query = gameState.friendSearch.trim().toLowerCase();
  const matched = allPlayers.filter((p) => {
    if (!query) return true;
    return (
      p.username.toLowerCase().includes(query) ||
      p.code.toLowerCase().includes(query)
    );
  });

  dom.friendSearchResults.innerHTML = "";
  if (matched.length === 0) {
    dom.friendSearchResults.innerHTML =
      '<div class="empty-state">Không tìm thấy tài khoản nào khớp từ khóa.</div>';
  } else {
    for (const person of matched) {
      const isFriend = me.friends.includes(person.username);
      const isOutgoing = me.outgoingRequests.includes(person.username);
      const isIncoming = me.incomingRequests.includes(person.username);

      let actionHtml = `<button type="button" class="btn btn-primary btn-sm" data-add-friend="${escapeHtml(person.username)}">Kết bạn</button>`;
      if (isFriend) {
        actionHtml = `<button type="button" class="btn btn-secondary btn-sm" disabled>Đã là bạn</button>`;
      } else if (isOutgoing) {
        actionHtml = `<button type="button" class="btn btn-secondary btn-sm" disabled>Đã gửi</button>`;
      } else if (isIncoming) {
        actionHtml = `<button type="button" class="btn btn-primary btn-sm" data-accept-friend="${escapeHtml(person.username)}">Chấp nhận</button>`;
      }

      const row = document.createElement("div");
      row.className = "person-row";
      row.innerHTML = `
        <div class="person-info">
          <span class="user-avatar">${escapeHtml(person.username.charAt(0).toUpperCase())}</span>
          <div class="person-text">
            <strong>${escapeHtml(person.username)}</strong>
            <span class="${person.online ? "status-online" : ""}">
              ${escapeHtml(person.code)} • ${person.online ? "Đang trực tuyến" : "Ngoại tuyến"}
            </span>
          </div>
        </div>
        <div class="person-actions">${actionHtml}</div>
      `;
      dom.friendSearchResults.appendChild(row);
    }
  }

  // 2. Lời mời kết bạn đến
  dom.friendRequestsList.innerHTML = "";
  if (me.incomingRequests.length === 0) {
    dom.friendRequestsList.innerHTML =
      '<div class="empty-state">Chưa có lời mời kết bạn nào đang chờ.</div>';
  } else {
    for (const sender of me.incomingRequests) {
      const row = document.createElement("div");
      row.className = "person-row";
      row.innerHTML = `
        <div class="person-info">
          <span class="user-avatar">${escapeHtml(sender.charAt(0).toUpperCase())}</span>
          <div class="person-text">
            <strong>${escapeHtml(sender)}</strong>
            <span>Muốn kết bạn với bạn</span>
          </div>
        </div>
        <div class="person-actions">
          <button type="button" class="btn btn-primary btn-sm" data-accept-friend="${escapeHtml(sender)}">Chấp nhận</button>
          <button type="button" class="btn btn-secondary btn-sm" data-decline-friend="${escapeHtml(sender)}">Từ chối</button>
        </div>
      `;
      dom.friendRequestsList.appendChild(row);
    }
  }

  // 3. Danh sách bạn bè hiện có
  dom.friendsList.innerHTML = "";
  if (me.friends.length === 0) {
    dom.friendsList.innerHTML =
      '<div class="empty-state">Bạn chưa có bạn bè nào. Hãy tìm người chơi ở cột bên trái hoặc chấp nhận lời mời!</div>';
  } else {
    for (const friendName of me.friends) {
      const row = document.createElement("div");
      row.className = "person-row";
      row.innerHTML = `
        <div class="person-info">
          <span class="user-avatar">${escapeHtml(friendName.charAt(0).toUpperCase())}</span>
          <div class="person-text">
            <strong>${escapeHtml(friendName)}</strong>
            <span class="status-online">Sẵn sàng thách đấu</span>
          </div>
        </div>
        <div class="person-actions">
          <button type="button" class="btn btn-primary btn-sm" data-challenge-friend="${escapeHtml(friendName)}">Thách đấu</button>
          <button type="button" class="btn btn-danger-outline btn-sm" data-remove-friend="${escapeHtml(friendName)}">Xóa</button>
        </div>
      `;
      dom.friendsList.appendChild(row);
    }
  }
}

function renderProfilePanel(me, code) {
  const totalWins = (me.scoreX || 0) + (me.scoreO || 0);
  dom.profileAvatarLg.textContent = me.username.charAt(0).toUpperCase();
  dom.profileUsername.textContent = me.username;
  dom.profileCode.textContent = code;
  dom.profileRank.textContent = computeRank(totalWins);
  dom.profileScoreX.textContent = String(me.scoreX || 0);
  dom.profileScoreO.textContent = String(me.scoreO || 0);
  dom.profileScoreDraw.textContent = String(me.scoreDraw || 0);
  dom.profileFriendCount.textContent = String(me.friends.length);
}

// ============================================================================
// 7. MỞ PHÒNG ĐẤU & RENDER BÀN CỜ 15x15
// ============================================================================
function startMatchInRoom(roomInfo) {
  gameState.activeRoom = {
    id: roomInfo.id || "LOCAL",
    name: roomInfo.name || "Đấu 2 Người (PvP)",
    opponentName: roomInfo.opponentName || "Người chơi O",
  };
  if (typeof roomInfo.blockTwoEndsRule === "boolean") {
    gameState.blockTwoEndsRule = roomInfo.blockTwoEndsRule;
  }
  resetMatch(gameState);
  showScreen("GAME");
}

function renderGameHeader() {
  const isLoggedIn = Boolean(gameState.currentUser);
  const displayName = isLoggedIn ? gameState.currentUser : "Khách";

  dom.btnBackLobby.textContent = isLoggedIn ? "← Về Sảnh Đấu" : "← Về Trang chủ";
  dom.gameRoomTitle.textContent = gameState.activeRoom.name;
  dom.gameRoomCode.textContent = `#${gameState.activeRoom.id}`;
  dom.userName.textContent = displayName;
  dom.userAvatar.textContent = displayName.charAt(0).toUpperCase();

  dom.btnGameLoginPrompt.classList.toggle("hidden", isLoggedIn);
  dom.btnLogout.classList.toggle("hidden", !isLoggedIn);

  dom.labelPlayerX.textContent = `${displayName} (X)`;
  dom.labelPlayerO.textContent = `${gameState.activeRoom.opponentName} (O)`;
}

function renderCoordinates() {
  dom.coordTop.innerHTML = "";
  dom.coordLeft.innerHTML = "";
  for (let i = 0; i < BOARD_SIZE; i++) {
    const colSpan = document.createElement("span");
    colSpan.textContent = String.fromCharCode(65 + i);
    dom.coordTop.appendChild(colSpan);

    const rowSpan = document.createElement("span");
    rowSpan.textContent = String(i + 1);
    dom.coordLeft.appendChild(rowSpan);
  }
}

function renderBoard(state) {
  dom.boardEl.innerHTML = "";
  dom.boardEl.className = "caro-board";

  if (state.status === "PLAYING") {
    dom.boardEl.classList.add(state.currentPlayer === PLAYER_X ? "turn-x" : "turn-o");
  } else {
    dom.boardEl.classList.add("game-over");
  }

  for (let r = 0; r < state.boardSize; r++) {
    for (let c = 0; c < state.boardSize; c++) {
      const cell = document.createElement("button");
      cell.type = "button";
      cell.className = "cell";
      cell.dataset.row = String(r);
      cell.dataset.col = String(c);
      cell.setAttribute("aria-label", `Hàng ${r + 1}, Cột ${String.fromCharCode(65 + c)}`);

      if (HOSHI_POINTS.has(`${r},${c}`)) {
        cell.classList.add("hoshi");
      }

      const val = state.board[r][c];
      if (val !== CELL_EMPTY) {
        cell.classList.add("occupied");
        const piece = document.createElement("span");
        piece.className = val === PLAYER_X ? "piece piece-x" : "piece piece-o";
        piece.textContent = val === PLAYER_X ? "X" : "O";
        cell.appendChild(piece);
      }

      if (state.lastMove.row === r && state.lastMove.col === c) {
        cell.classList.add("last-move");
        const dot = document.createElement("span");
        dot.className = "last-move-dot";
        cell.appendChild(dot);
      }

      dom.boardEl.appendChild(cell);
    }
  }

  renderWinningLine(state);
}

function renderWinningLine(state) {
  dom.winLineSvg.innerHTML = "";
  if (state.winningCells.length !== WIN_LENGTH) {
    return;
  }

  const first = state.winningCells[0];
  const last = state.winningCells[WIN_LENGTH - 1];
  const unit = 1500 / state.boardSize;

  const x1 = (first.col + 0.5) * unit;
  const y1 = (first.row + 0.5) * unit;
  const x2 = (last.col + 0.5) * unit;
  const y2 = (last.row + 0.5) * unit;

  for (const cls of ["win-line-outer", "win-line-mid", "win-line-core"]) {
    const line = document.createElementNS("http://www.w3.org/2000/svg", "line");
    line.setAttribute("x1", String(x1));
    line.setAttribute("y1", String(y1));
    line.setAttribute("x2", String(x2));
    line.setAttribute("y2", String(y2));
    line.setAttribute("class", cls);
    dom.winLineSvg.appendChild(line);
  }
}

function renderSidePanel(state) {
  const playerXName = state.currentUser || "Khách";
  const playerOName = state.activeRoom.opponentName || "Người chơi O";

  dom.scoreX.textContent = String(state.scoreX);
  dom.scoreO.textContent = String(state.scoreO);
  dom.scoreDraw.textContent = String(state.scoreDraw);
  dom.moveCount.textContent = String(state.moveCount);

  dom.statusCard.className = "panel-card status-card";
  if (state.status === "WIN_X") {
    dom.statusCard.classList.add("win-x");
    dom.statusTitle.textContent = `${playerXName} (X) chiến thắng!`;
    dom.statusDesc.textContent = "Đủ 5 quân liên tiếp hợp lệ. Bấm Reset bàn cờ để đấu tiếp.";
  } else if (state.status === "WIN_O") {
    dom.statusCard.classList.add("win-o");
    dom.statusTitle.textContent = `${playerOName} (O) chiến thắng!`;
    dom.statusDesc.textContent = "Đủ 5 quân liên tiếp hợp lệ. Bấm Reset bàn cờ để đấu tiếp.";
  } else if (state.status === "DRAW") {
    dom.statusCard.classList.add("draw");
    dom.statusTitle.textContent = "Ván đấu hòa!";
    dom.statusDesc.textContent = "Toàn bộ 225 ô đã được đánh kín.";
  } else if (state.currentPlayer === PLAYER_X) {
    dom.statusCard.classList.add("turn-x");
    dom.statusTitle.textContent = `Lượt của ${playerXName} (X)`;
    dom.statusDesc.textContent = "Click vào ô trống bất kỳ để đặt quân X.";
  } else {
    dom.statusCard.classList.add("turn-o");
    dom.statusTitle.textContent = `Lượt của ${playerOName} (O)`;
    dom.statusDesc.textContent = "Click vào ô trống bất kỳ để đặt quân O.";
  }

  dom.ruleToggle.checked = state.blockTwoEndsRule;
  if (state.blockTwoEndsRule) {
    dom.ruleLabel.textContent = "Luật chặn 2 đầu (Caro VN)";
    dom.ruleHint.textContent = "Đủ 5 quân nhưng bị đối thủ chặn cả 2 đầu sẽ chưa thắng.";
  } else {
    dom.ruleLabel.textContent = "Luật không chặn 2 đầu";
    dom.ruleHint.textContent = "Đủ 5 quân liên tiếp là thắng ngay kể cả bị chặn 2 đầu.";
  }
}

function logoutSession() {
  persistCurrentUserScores();
  localStorage.removeItem(STORAGE_SESSION_KEY);
  gameState.currentUser = null;
  gameState.scoreX = 0;
  gameState.scoreO = 0;
  gameState.scoreDraw = 0;
  showScreen("LANDING");
  showToast("Đã đăng xuất và quay về Trang chính.");
}

// ============================================================================
// 8. GẮN SỰ KIỆN & KHỞI CHẠY
// ============================================================================
function bindEvents() {
  // Đổi Theme ở cả 3 màn hình
  const toggleTheme = () => applyTheme(gameState.theme === "wood" ? "dark" : "wood");
  dom.btnLandingTheme.addEventListener("click", toggleTheme);
  dom.btnLobbyTheme.addEventListener("click", toggleTheme);
  dom.btnThemeToggle.addEventListener("click", toggleTheme);

  // Mở / đóng Modal Đăng nhập & Đăng ký (nếu đã đăng nhập thì vào thẳng Sảnh Đấu)
  dom.btnOpenLogin.addEventListener("click", () => {
    if (gameState.currentUser) {
      showScreen("LOBBY");
    } else {
      openAuthModal("login", dom.btnOpenLogin);
    }
  });
  dom.btnHeroLogin.addEventListener("click", () => {
    if (gameState.currentUser) {
      showScreen("LOBBY");
    } else {
      openAuthModal("login", dom.btnHeroLogin);
    }
  });
  dom.btnOpenRegister.addEventListener("click", () =>
    openAuthModal("register", dom.btnOpenRegister)
  );
  dom.btnGameLoginPrompt.addEventListener("click", () =>
    openAuthModal("login", dom.btnGameLoginPrompt)
  );
  dom.btnCloseAuth.addEventListener("click", closeAuthModal);

  dom.authModal.addEventListener("click", (event) => {
    if (event.target === dom.authModal) {
      closeAuthModal();
    }
  });
  dom.authModal.addEventListener("close", () => {
    if (lastModalOpener) {
      lastModalOpener.focus();
    }
  });

  dom.tabLogin.addEventListener("click", () => {
    switchAuthTab("login");
    setAuthFeedback("", false);
  });
  dom.tabRegister.addEventListener("click", () => {
    switchAuthTab("register");
    setAuthFeedback("", false);
  });

  // Chơi ngay từ Trang chính (Khách nếu chưa đăng nhập, hoặc PvP nhanh nếu đã đăng nhập)
  dom.btnPlayGuestHero.addEventListener("click", () => {
    if (!gameState.currentUser) {
      gameState.scoreX = 0;
      gameState.scoreO = 0;
      gameState.scoreDraw = 0;
    }
    startMatchInRoom({
      id: gameState.currentUser ? "PVP-NHANH" : "KHACH",
      name: gameState.currentUser ? "Ván Đấu Nhanh (PvP)" : "Ván Đấu Nhanh (Khách)",
      opponentName: "Người chơi O",
      blockTwoEndsRule: true,
    });
  });

  // Submit Đăng nhập -> Vào Sảnh Đấu (Lobby)
  dom.loginForm.addEventListener("submit", (event) => {
    event.preventDefault();
    const username = document.getElementById("login-username").value.trim();
    const password = document.getElementById("login-password").value;
    const res = loginAccount(username, password);
    setAuthFeedback(res.message, !res.ok);
    if (res.ok) {
      dom.loginForm.reset();
      closeAuthModal();
      switchLobbyTab("modes");
      showScreen("LOBBY");
      showToast(`Chào mừng ${username} đến với Sảnh Đấu!`);
    }
  });

  // Submit Đăng ký -> Chuyển sang tab Đăng nhập điền sẵn tên
  dom.registerForm.addEventListener("submit", (event) => {
    event.preventDefault();
    const username = document.getElementById("reg-username").value.trim();
    const password = document.getElementById("reg-password").value;
    const confirm = document.getElementById("reg-confirm").value;
    const res = registerAccount(username, password, confirm);
    setAuthFeedback(res.message, !res.ok);
    if (res.ok) {
      dom.registerForm.reset();
      switchAuthTab("login");
      document.getElementById("login-username").value = username;
      document.getElementById("login-password").focus();
      setAuthFeedback(res.message, false);
    }
  });

  // Điều hướng các tab trong Sảnh Đấu
  document.querySelectorAll(".lobby-nav-btn").forEach((btn) => {
    btn.addEventListener("click", () => switchLobbyTab(btn.dataset.lobbyTab));
  });

  dom.btnLobbyLogout.addEventListener("click", logoutSession);
  dom.btnLogout.addEventListener("click", logoutSession);

  dom.lobbyDefaultRule.addEventListener("change", () => {
    gameState.blockTwoEndsRule = dom.lobbyDefaultRule.checked;
  });

  // Tab 1: Chọn chế độ
  dom.btnModePvp.addEventListener("click", () => {
    startMatchInRoom({
      id: "PVP-LOCAL",
      name: "Đấu 2 Người (PvP)",
      opponentName: "Người chơi O",
      blockTwoEndsRule: gameState.blockTwoEndsRule,
    });
  });

  dom.btnModeQuickmatch.addEventListener("click", () => {
    const rooms = loadRoomsList();
    const match =
      rooms.find(
        (r) =>
          r.players < 2 &&
          !r.password &&
          r.blockTwoEndsRule === gameState.blockTwoEndsRule
      ) || rooms.find((r) => r.players < 2 && !r.password);

    if (match) {
      showToast(`Đã ghép trận vào phòng #${match.id} cùng ${match.host}!`);
      startMatchInRoom({
        id: match.id,
        name: match.name,
        opponentName: match.host,
        blockTwoEndsRule: match.blockTwoEndsRule,
      });
    } else {
      showToast("Hiện chưa có phòng công khai đang chờ, đã tạo bàn đấu nhanh!");
      startMatchInRoom({
        id: "QUICK-MATCH",
        name: "Ghép Trận Nhanh",
        opponentName: "Đối thủ Ngẫu nhiên",
        blockTwoEndsRule: gameState.blockTwoEndsRule,
      });
    }
  });

  dom.btnModeOpenCreate.addEventListener("click", () => {
    switchLobbyTab("rooms");
    dom.createRoomForm.classList.remove("hidden");
    document.getElementById("room-name-input").focus();
  });

  // Tab 2: Tìm phòng & Tạo phòng
  dom.btnToggleCreateRoom.addEventListener("click", () => {
    dom.createRoomForm.classList.toggle("hidden");
    if (!dom.createRoomForm.classList.contains("hidden")) {
      document.getElementById("room-name-input").focus();
    }
  });

  dom.btnCancelCreateRoom.addEventListener("click", () => {
    dom.createRoomForm.classList.add("hidden");
  });

  dom.createRoomForm.addEventListener("submit", (event) => {
    event.preventDefault();
    const roomName = document.getElementById("room-name-input").value.trim();
    const ruleVal = document.getElementById("room-rule-select").value;
    const roomPass = document.getElementById("room-pass-input").value.trim();
    if (!roomName) return;

    const rooms = loadRoomsList();
    const randomNum = 500 + Math.floor(Math.random() * 499);
    const newRoom = {
      id: `CARO-${randomNum}`,
      name: roomName,
      host: gameState.currentUser || "Khách",
      blockTwoEndsRule: ruleVal === "block",
      players: 1,
      password: roomPass,
    };
    rooms.unshift(newRoom);
    saveRoomsList(rooms);

    dom.createRoomForm.reset();
    dom.createRoomForm.classList.add("hidden");
    showToast(`Đã tạo phòng #${newRoom.id}!`);
    startMatchInRoom({
      id: newRoom.id,
      name: newRoom.name,
      opponentName: "Người chơi O",
      blockTwoEndsRule: newRoom.blockTwoEndsRule,
    });
  });

  dom.roomSearchInput.addEventListener("input", () => {
    gameState.roomSearch = dom.roomSearchInput.value;
    renderRoomsList(loadRoomsList());
  });

  document.querySelectorAll(".filter-pill").forEach((pill) => {
    pill.addEventListener("click", () => {
      gameState.roomFilter = pill.dataset.roomFilter;
      document
        .querySelectorAll(".filter-pill")
        .forEach((p) => p.classList.toggle("active", p === pill));
      renderRoomsList(loadRoomsList());
    });
  });

  dom.roomsList.addEventListener("click", (event) => {
    const joinBtn = event.target.closest("[data-join-room]");
    if (!joinBtn) return;

    const roomId = joinBtn.dataset.joinRoom;
    const room = loadRoomsList().find((r) => r.id === roomId);
    if (!room || room.players >= 2) return;

    if (room.password) {
      const entered = window.prompt(`Phòng "${room.name}" yêu cầu mật khẩu:`);
      if (entered === null) return;
      if (entered !== room.password) {
        showToast("Mật khẩu phòng không đúng!");
        return;
      }
    }

    showToast(`Đã vào phòng #${room.id} (${room.name})!`);
    startMatchInRoom({
      id: room.id,
      name: room.name,
      opponentName: room.host === gameState.currentUser ? "Người chơi O" : room.host,
      blockTwoEndsRule: room.blockTwoEndsRule,
    });
  });

  // Tab 3: Kết bạn & Thách đấu
  dom.friendSearchInput.addEventListener("input", () => {
    gameState.friendSearch = dom.friendSearchInput.value;
    renderLobby();
  });

  const handleFriendAction = (event) => {
    const addBtn = event.target.closest("[data-add-friend]");
    const acceptBtn = event.target.closest("[data-accept-friend]");
    const declineBtn = event.target.closest("[data-decline-friend]");
    const challengeBtn = event.target.closest("[data-challenge-friend]");
    const removeBtn = event.target.closest("[data-remove-friend]");

    if (addBtn) {
      const res = sendFriendRequest(addBtn.dataset.addFriend);
      dom.friendFeedback.textContent = res.message;
      dom.friendFeedback.className = "inline-feedback " + (res.ok ? "" : "error");
      renderLobby();
    } else if (acceptBtn) {
      const res = acceptFriendRequest(acceptBtn.dataset.acceptFriend);
      showToast(res.message);
      renderLobby();
    } else if (declineBtn) {
      declineFriendRequest(declineBtn.dataset.declineFriend);
      showToast("Đã từ chối lời mời kết bạn.");
      renderLobby();
    } else if (challengeBtn) {
      const friendName = challengeBtn.dataset.challengeFriend;
      showToast(`Đang mở bàn thách đấu với ${friendName}!`);
      startMatchInRoom({
        id: `VS-${friendName.slice(0, 4).toUpperCase()}`,
        name: `Thách đấu cùng ${friendName}`,
        opponentName: friendName,
        blockTwoEndsRule: gameState.blockTwoEndsRule,
      });
    } else if (removeBtn) {
      const friendName = removeBtn.dataset.removeFriend;
      removeFriend(friendName);
      showToast(`Đã hủy kết bạn với ${friendName}.`);
      renderLobby();
    }
  };

  dom.friendSearchResults.addEventListener("click", handleFriendAction);
  dom.friendRequestsList.addEventListener("click", handleFriendAction);
  dom.friendsList.addEventListener("click", handleFriendAction);

  // Màn hình 3: Bàn cờ 15x15
  dom.btnBackLobby.addEventListener("click", () => {
    if (gameState.currentUser) {
      showScreen("LOBBY");
    } else {
      showScreen("LANDING");
    }
  });

  dom.boardEl.addEventListener("click", (event) => {
    const cell = event.target.closest(".cell");
    if (!cell) return;
    const row = Number(cell.dataset.row);
    const col = Number(cell.dataset.col);
    if (handleMove(gameState, row, col)) {
      renderBoard(gameState);
      renderSidePanel(gameState);
    }
  });

  dom.btnResetBoard.addEventListener("click", () => {
    resetMatch(gameState);
    renderBoard(gameState);
    renderSidePanel(gameState);
  });

  dom.btnResetScores.addEventListener("click", () => {
    gameState.scoreX = 0;
    gameState.scoreO = 0;
    gameState.scoreDraw = 0;
    persistCurrentUserScores();
    renderSidePanel(gameState);
  });

  dom.ruleToggle.addEventListener("change", () => {
    gameState.blockTwoEndsRule = dom.ruleToggle.checked;
    renderSidePanel(gameState);
  });
}

function initApp() {
  const savedTheme = localStorage.getItem(STORAGE_THEME_KEY) || "wood";
  applyTheme(savedTheme);
  renderHeroPreviewBoard();
  renderCoordinates();
  loadRoomsList();
  bindEvents();

  // Mặc định mở Trang chính (Landing). Nếu đã đăng nhập từ trước,
  // khôi phục dữ liệu phiên để nút trên Trang chính cho phép vào thẳng Sảnh Đấu.
  const savedUser = localStorage.getItem(STORAGE_SESSION_KEY);
  const users = loadUsersMap();
  if (savedUser && users[savedUser]) {
    const u = users[savedUser];
    gameState.currentUser = savedUser;
    gameState.scoreX = u.scoreX || 0;
    gameState.scoreO = u.scoreO || 0;
    gameState.scoreDraw = u.scoreDraw || 0;
  }

  showScreen("LANDING");
}

initApp();
