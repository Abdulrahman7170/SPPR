import { onMounted, ref } from 'vue'
import { useRouter } from 'vue-router'
import { getCharacters, getMyCoins, getMyUpgrades, getShop } from '@/api'

// De afbeeldingen horen bij de website. Prijzen, aantallen en effecten komen van de API.
const artwork = {
  speed_boost: { image: '/images/Speed.jpg' },
  jump_boost: { image: '/images/Jump.jpg' },
  magnet: { image: '/images/Magnet.jpg' },
  mini_boost: { icon: 'fa-bolt' },
  extra_time: { icon: 'fa-stopwatch' },
  double_coins: { icon: 'fa-coins' },
  golden_skin: { icon: 'fa-crown' },
  robot: { icon: 'fa-robot' },
  default: { icon: 'fa-user' },
}

function card(upgrade, quantity) {
  const art = artwork[upgrade.code] ?? { icon: 'fa-star' }
  return { ...upgrade, ...art, quantity }
}

async function loadShop() {
  const [shop, balance, owned] = await Promise.all([getShop(), getMyCoins(), getMyUpgrades()])
  const amounts = new Map(owned.map(({ upgrade, quantity }) => [upgrade.code, quantity]))
  return {
    coins: balance.coins,
    items: shop.map((upgrade) => card(upgrade, amounts.get(upgrade.code) ?? 0)),
  }
}

async function loadCollection() {
  const [characters, owned] = await Promise.all([getCharacters(), getMyUpgrades()])
  const items = owned.map(({ upgrade, quantity }) => card(upgrade, quantity))
  const standard = characters.find((character) => character.code === 'default')
  if (standard) items.unshift(card({ ...standard, category: 'character', consumable: false }, 1))
  return { items, character: characters.find((item) => item.selected)?.code }
}

// Elke pagina leest de actuele voorraad opnieuw, ook na een potje of een accountwissel.
export function useUpgradeStore(page) {
  const router = useRouter()
  const items = ref([])
  const coins = ref(null)
  const character = ref('')
  const loading = ref(true)
  const error = ref('')

  function reportError(e) {
    if (e.status === 401) router.replace('/login')
    return e.status ? e.message : 'Geen verbinding met de API. Probeer het opnieuw.'
  }

  async function refresh() {
    loading.value = true
    error.value = ''
    try {
      const data = page === 'shop' ? await loadShop() : await loadCollection()
      items.value = data.items
      coins.value = data.coins
      character.value = data.character
    } catch (e) {
      error.value = reportError(e)
    } finally {
      loading.value = false
    }
  }

  onMounted(refresh)
  return { items, coins, character, loading, error, refresh, reportError }
}
