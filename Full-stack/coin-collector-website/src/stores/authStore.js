import { computed, ref } from 'vue'
import * as api from '../api'

// De ingelogde speler (null = niet ingelogd). Komt van de API: id, username, email, coins, ...
export const player = ref(null)

export const isLoggedIn = computed(() => player.value !== null)

// Haal de speler op als er nog een token bewaard is (bv. na verversen van de pagina).
export async function loadPlayer() {
  if (!api.isLoggedIn()) {
    player.value = null
    return
  }
  try {
    player.value = await api.getMe()
  } catch {
    // token verlopen of API niet bereikbaar
    player.value = null
  }
}

export async function login(usernameOrEmail, password) {
  player.value = await api.login(usernameOrEmail, password)
}

export async function register(username, email, password) {
  player.value = await api.register(username, email, password)
}

export async function logout() {
  await api.logout()
  player.value = null
}
