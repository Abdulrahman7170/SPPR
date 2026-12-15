// SPPR Coin Collector – API-client voor de Vue-website.
// Kopieer dit bestand naar src/api.js in het Vue-project.
// Gebruik: import * as api from "@/api";  await api.login("koen", "geheim123");

// Standaard de online API (gedeelde database). Lokaal testen met je eigen API:
// zet in .env.local: VITE_API_URL=http://localhost:8000
export const API_URL = import.meta.env?.VITE_API_URL ?? "https://sppr-api.onrender.com";

const TOKEN_KEY = "sppr_token";
export const getToken = () => localStorage.getItem(TOKEN_KEY);
export const isLoggedIn = () => !!getToken();

async function request(path, { method = "GET", body, auth = true } = {}) {
  const headers = {};
  if (body !== undefined) headers["Content-Type"] = "application/json";
  if (auth && getToken()) headers.Authorization = `Bearer ${getToken()}`;

  const options = { method, headers };
  if (body !== undefined) options.body = JSON.stringify(body);
  const res = await fetch(`${API_URL}${path}`, options);
  if (res.status === 401 && auth) localStorage.removeItem(TOKEN_KEY); // token verlopen
  if (res.status === 204) return null;
  const data = await res.json().catch(() => null);
  if (!res.ok) {
    // FastAPI geeft { detail: "tekst" } of bij validatiefouten { detail: [ ... ] }
    const msg =
      typeof data?.detail === "string"
        ? data.detail
        : Array.isArray(data?.detail)
          ? "Ongeldige invoer: " + data.detail.map((d) => d.loc?.at(-1) ?? "").filter(Boolean).join(", ")
          : `Er ging iets mis (${res.status})`;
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
// changes: { username }, { email } of { password, current_password }

// ---------- Dashboard ----------
export const getDashboard = () => request("/players/me/dashboard");

// ---------- Scores ----------
export const getMyScores = (limit = 20, offset = 0) => request(`/players/me/scores?limit=${limit}&offset=${offset}`);
export const getLeaderboard = (limit = 10, level = null) =>
  request(`/scores/leaderboard?limit=${limit}${level ? `&level=${level}` : ""}`, { auth: false });
export const getPlayers = () => request("/players", { auth: false }); // overzicht alle spelers
export const getStats = () => request("/players/stats", { auth: false }); // totalen voor dashboard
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

// ---------- Eigen gegevens verwijderen ----------
export async function deleteMyAccount() {
  await request("/players/me", { method: "DELETE" });
  localStorage.removeItem(TOKEN_KEY);
}
export const deleteMyScore = (scoreId) => request(`/players/me/scores/${scoreId}`, { method: "DELETE" });
export const deleteMyUpgrade = (code) => request(`/players/me/upgrades/${code}`, { method: "DELETE" });

// ---------- Beheer (alleen admins) ----------
// Iemand admin maken: Software\Maak-Admin.cmd <gebruikersnaam>
// Gebruik: import { admin } from "@/api";  await admin.createUpgrade({ code: "shield", name: "Schild", price: 80 })
const json = (method, body) => ({ method, body });
export const admin = {
  // shop-items
  getUpgrades: () => request("/admin/upgrades"),
  createUpgrade: (data) => request("/admin/upgrades", json("POST", data)), // { code, name, price, description?, category?, effect?, consumable?, max_quantity? }
  updateUpgrade: (code, changes) => request(`/admin/upgrades/${code}`, json("PATCH", changes)),
  deleteUpgrade: (code, permanent = false) =>
    request(`/admin/upgrades/${code}${permanent ? "?permanent=true" : ""}`, { method: "DELETE" }),
  // spelers
  getPlayers: () => request("/admin/players"),
  updatePlayer: (id, changes) => request(`/admin/players/${id}`, json("PATCH", changes)), // { username?, email?, is_admin? }
  deletePlayer: (id) => request(`/admin/players/${id}`, { method: "DELETE" }),
  giveCoins: (id, amount, reason = "admin") => request(`/admin/players/${id}/coins`, json("POST", { amount, reason })),
  getPlayerUpgrades: (id) => request(`/admin/players/${id}/upgrades`),
  giveUpgrade: (id, code, quantity = 1) => request(`/admin/players/${id}/upgrades`, json("POST", { code, quantity })),
  takeUpgrade: (id, code) => request(`/admin/players/${id}/upgrades/${code}`, { method: "DELETE" }),
  // scores
  addScore: (id, score) => request(`/admin/players/${id}/scores`, json("POST", score)), // { score, coins_collected?, level?, add_coins_to_balance? }
  deleteScore: (scoreId) => request(`/admin/scores/${scoreId}`, { method: "DELETE" }),
};

// ---------- Game starten vanuit de website ----------
// useUpgrades: codes van boosts/perks die de speler dit potje wil inzetten, bv. ["magnet"]
// Geef de sessie ook terug als de browser het openen van de game blokkeert.
export async function startGame(useUpgrades = []) {
  const session = await request("/game/sessions", { method: "POST", body: { use_upgrades: useUpgrades } });
  if (session.launch_url?.startsWith("coincollector://start?token=")) {
    try {
      window.location.href = session.launch_url;
    } catch {
      // De speler kan de eenmalige code in de game invoeren.
    }
  }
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
