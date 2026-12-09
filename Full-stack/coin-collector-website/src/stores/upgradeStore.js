import { computed, ref, watch } from 'vue'
import * as api from '../api'
import { player } from './authStore'

// Het saldo van de speler, komt van de API (via de ingelogde speler).
export const coins = computed(() => player.value?.coins ?? 0)

// Alles wat in de Coin Shop te koop is (komt van de API).
export const shopItems = ref([])

// De upgrades die de speler heeft gekocht: [{ upgrade, quantity, purchased_at }]
export const purchasedUpgrades = ref([])

// Boosts die de speler heeft "ingeschakeld" voor het volgende potje (codes, bv. ["magnet"]).
// Wordt in de browser bewaard; bij "Speel" gaan deze mee naar de game.
const ACTIVE_KEY = 'sppr_active_boosts'
export const activeBoosts = ref(JSON.parse(localStorage.getItem(ACTIVE_KEY) || '[]'))
watch(activeBoosts, (codes) => localStorage.setItem(ACTIVE_KEY, JSON.stringify(codes)), { deep: true })

// Plaatjes uit /public/images bij de upgrade-codes van de API.
const IMAGES = {
  speed_boost: '/images/Speed.jpg',
  jump_boost: '/images/Jump.jpg',
  magnet: '/images/Magnet.jpg',
}
export function imageFor(code) {
  return IMAGES[code] || null
}

export const CATEGORY_NAMES = {
  boost: 'Boosts',
  perk: 'Perks',
  character: 'Personages',
}

export function ownedQuantity(code) {
  return purchasedUpgrades.value.find((item) => item.upgrade.code === code)?.quantity ?? 0
}

export async function loadShop() {
  shopItems.value = await api.getShop()
}

export async function loadMyUpgrades() {
  purchasedUpgrades.value = await api.getMyUpgrades()
  // Boosts die je niet meer hebt, kunnen ook niet meer ingeschakeld zijn.
  activeBoosts.value = activeBoosts.value.filter((code) => ownedQuantity(code) > 0)
}

export async function buy(code) {
  const result = await api.buyUpgrade(code, 1)
  player.value = { ...player.value, coins: result.coins_left }
  await loadMyUpgrades()
  return result
}

export function toggleBoost(code) {
  if (activeBoosts.value.includes(code)) {
    activeBoosts.value = activeBoosts.value.filter((c) => c !== code)
  } else {
    activeBoosts.value = [...activeBoosts.value, code]
  }
}
