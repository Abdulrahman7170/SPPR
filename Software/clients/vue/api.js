// SPPR Coin Collector – API-client voor de Vue-website.
// Kopieer dit bestand naar src/api.js in het Vue-project.
// Gebruik: import * as api from "@/api";  await api.login("koen", "geheim123");

export const API_URL = import.meta.env?.VITE_API_URL ?? "http://localhost:8000";

const TOKEN_KEY = "sppr_token";
export const getToken = () => localStorage.getItem(TOKEN_KEY);
export const isLoggedIn = () => !!getToken();

async function request(path, { method = "GET", body, auth = true } = {}) {
  const headers = {};
  if (body !== undefined) headers["Content-Type"] = "application/json";
  if (auth && getToken()) headers.Authorization = `Bearer ${getToken()}`;

  const res = await fetch(`${API_URL}${path}`, {
    method,
    headers,
    body: body !== undefined ? JSON.stringify(body) : undefined,
  });
  if (res.status === 401 && auth) localStorage.removeItem(TOKEN_KEY); // token verlopen
  if (res.status === 204) return null;
  const data = await res.json().catch(() => null);
  if (!res.ok) {
    // FastAPI geeft { detail: "tekst" } of bij validatiefouten { detail: [ ... ] }
    const msg = typeof data?.detail === "string" ? data.detail : "Ongeldige invoer";
    const err = new Error(msg);
    err.status = res.status;
    err.data = data;
    throw err;
  }
  return data;
}

// ---------- Usersystem / My account ----------
export async function register(username, email, password) {
  const data = await request("/auth/register", { method: "POST", body: { username, email, password }, auth: false });
  localStorage.setItem(TOKEN_KEY, data.access_token);
  return data.player;
}
export async function login(usernameOrEmail, password) {
  const data = await request("/auth/login", { method: "POST", body: { username: usernameOrEmail, password }, auth: false });
  localStorage.setItem(TOKEN_KEY, data.access_token);
  return data.player;
}
export async function logout() {
  try { await request("/auth/logout", { method: "POST" }); } finally { localStorage.removeItem(TOKEN_KEY); }
}
export const getMe = () => request("/players/me");
export const updateMe = (changes) => request("/players/me", { method: "PATCH", body: changes });
// changes: { email } of { password, current_password }

// ---------- Dashboard ----------
export const getDashboard = () => request("/players/me/dashboard");

// ---------- Scores ----------
export const getMyScores = (limit = 20, offset = 0) => request(`/players/me/scores?limit=${limit}&offset=${offset}`);
export const getLeaderboard = (limit = 10, level = null) =>
  request(`/scores/leaderboard?limit=${limit}${level ? `&level=${level}` : ""}`, { auth: false });
export const getPlayer = (id) => request(`/players/${id}`, { auth: false });
export const getPlayerScores = (id) => request(`/players/${id}/scores`, { auth: false });

// ---------- Coins ----------
export const getMyCoins = () => request("/players/me/coins");
export const getCoinHistory = () => request("/players/me/coins/history");

// ---------- Coinshop / My upgrades ----------
export const getShop = (category = null) =>
  request(`/shop/upgrades${category ? `?category=${category}` : ""}`, { auth: false }); // boost | perk | character
export const buyUpgrade = (code, quantity = 1) =>
  request(`/shop/upgrades/${code}/buy`, { method: "POST", body: { quantity } });
export const getMyUpgrades = () => request("/players/me/upgrades");

// ---------- Personage kiezen ----------
export const getCharacters = () => request("/players/me/characters");
export const selectCharacter = (code) => request("/players/me/character", { method: "PUT", body: { code } });

// ---------- Game starten vanuit de website ----------
// useUpgrades: codes van boosts/perks die de speler dit potje wil inzetten, bv. ["magnet"]
// Geeft { session_id, join_code, launch_url, ... }. Toon join_code op het scherm als reserve.
export async function startGame(useUpgrades = []) {
  const session = await request("/game/sessions", { method: "POST", body: { use_upgrades: useUpgrades } });
  window.location.href = session.launch_url; // opent de game via coincollector://
  return session;
}
export const getGameStatus = (sessionId) => request(`/game/sessions/${sessionId}`);

// Wacht tot het potje klaar is en geef dan de score terug (voor "Vue toont de score").
export async function waitForGameResult(sessionId, { intervalMs = 3000, timeoutMs = 15 * 60 * 1000 } = {}) {
  const until = Date.now() + timeoutMs;
  while (Date.now() < until) {
    const st = await getGameStatus(sessionId);
    if (st.status === "finished") return st.score;
    await new Promise((r) => setTimeout(r, intervalMs));
  }
  throw new Error("Geen resultaat ontvangen van de game");
}
