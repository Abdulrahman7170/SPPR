<script setup>
import { computed, onMounted, onUnmounted, ref } from 'vue'
import { useRouter } from 'vue-router'
import { API_URL, getGameStatus, startGame } from '@/api'

const props = defineProps({ upgrades: Array, loading: Boolean })
const emit = defineEmits(['refresh-upgrades', 'finished'])
const router = useRouter()
const boosts = computed(() =>
  props.upgrades.filter((item) => item.upgrade.consumable && item.quantity > 0),
)
const selected = ref([])
const starting = ref(false)
const session = ref(null)
const verified = ref(false)
const result = ref(null)
const error = ref('')
const storageKey = `sppr_game:${API_URL}`
let timer
let disposed = false

// Bewaar alleen de spelcode in dit tabblad. De startlink bevat een geheim game-token.
function remember(game) {
  session.value = game
  try {
    if (game) sessionStorage.setItem(storageKey, JSON.stringify(game))
    else sessionStorage.removeItem(storageKey)
  } catch {
    // Zonder browseropslag blijft de code beschikbaar zolang deze pagina open is.
  }
}

function stopFollowing() {
  clearTimeout(timer)
  remember(null)
  verified.value = false
  error.value = ''
}

async function checkResult() {
  const game = session.value
  try {
    const status = await getGameStatus(game.id)
    if (disposed || session.value !== game) return
    verified.value = true
    error.value = ''
    if (status.status === 'finished') {
      stopFollowing()
      result.value = status.score
      emit('finished', game.id)
      return
    }
    if (Date.now() >= game.expires) {
      stopFollowing()
      error.value = 'De spelcode is verlopen. Start een nieuw potje.'
      return
    }
  } catch (e) {
    if (disposed || session.value !== game) return
    if (e.status === 401 || e.status === 404) {
      stopFollowing()
      if (e.status === 401) router.replace('/login')
      return
    }
    error.value = 'Geen verbinding. We proberen je score opnieuw op te halen.'
  }
  timer = setTimeout(checkResult, error.value ? 10000 : 3000)
}

async function play() {
  if (starting.value || session.value) return
  starting.value = true
  error.value = ''
  result.value = null
  try {
    const game = await startGame(selected.value)
    // De API levert de vervaltijd in UTC zonder tijdzone.
    remember({
      id: game.session_id,
      code: game.join_code,
      expires: Date.parse(game.expires_at + 'Z'),
    })
    if (disposed) return
    verified.value = true
    if (selected.value.length) emit('refresh-upgrades')
    selected.value = []
    timer = setTimeout(checkResult, 3000)
  } catch (e) {
    if (disposed) return
    if (e.status === 401) return router.replace('/login')
    if (e.status === 409) {
      selected.value = []
      emit('refresh-upgrades')
    }
    error.value = e.status ? e.message : 'Starten mislukt. Controleer je verbinding.'
  } finally {
    starting.value = false
  }
}

onMounted(() => {
  try {
    const saved = JSON.parse(sessionStorage.getItem(storageKey))
    if (!saved?.id || !saved.code || !saved.expires) return
    session.value = saved
    // Toon een bewaarde code pas als de API bevestigt dat dit potje van de speler is.
    checkResult()
  } catch {
    // Geen bruikbare sessie opgeslagen.
  }
})

onUnmounted(() => {
  disposed = true
  clearTimeout(timer)
})
</script>

<template>
  <section
    class="mx-auto my-2 w-[calc(88%_+_16px)] rounded-2xl border border-[#7543b8] bg-[linear-gradient(145deg,#241043,#120b26)] p-[18px] text-[#ddd6fe] shadow-[0_0_12px_#2a1359] max-[600px]:w-[90%]"
    aria-labelledby="play-heading"
  >
    <div class="flex flex-wrap items-center justify-between gap-4 text-left">
      <div>
        <h2 id="play-heading" class="text-xl font-bold text-white">
          <i class="fa-solid fa-gamepad mr-2 text-[#c084fc]" aria-hidden="true"></i>Coin Collector
        </h2>
        <p v-if="result" role="status" class="mt-1 text-emerald-300">
          Score opgeslagen · {{ result.score }} punten · +{{ result.coins_collected }} coins
        </p>
        <p v-else-if="session" role="status" class="mt-1 text-sm">
          {{ verified ? 'Je score verschijnt hier na het potje.' : 'Potje ophalen…' }}
        </p>
        <p v-else class="mt-1 text-sm">Open de game op je pc of gebruik de spelcode.</p>
      </div>
      <button
        v-if="!session"
        type="button"
        class="cursor-pointer rounded-xl bg-[linear-gradient(90deg,#6d28d9,#9333ea)] px-6 py-3 font-bold text-white shadow-[0_0_10px_#5b21b6] hover:shadow-[0_0_18px_#a855f7] disabled:cursor-wait disabled:opacity-60"
        :disabled="starting || loading"
        @click="play"
      >
        <i class="fa-solid fa-play mr-1" aria-hidden="true"></i>
        {{ starting ? 'Bezig met starten…' : result ? 'Nog een keer' : 'Speel' }}
      </button>
      <div v-else-if="verified" aria-live="polite">
        <p class="text-sm">Game niet geopend? Vul deze code één keer in.</p>
        <strong class="select-all font-mono text-3xl tracking-widest text-white">{{
          session.code
        }}</strong>
      </div>
    </div>
    <fieldset
      v-if="!session && boosts.length"
      class="mt-4 text-left text-sm"
      :disabled="starting || loading"
    >
      <legend>Elke aangevinkte boost kost bij de start één stuk uit je voorraad.</legend>
      <div class="mt-2 flex flex-wrap gap-2">
        <label
          v-for="{ upgrade, quantity } in boosts"
          :key="upgrade.code"
          class="flex cursor-pointer items-center gap-2 rounded-lg border border-[#7543b8] bg-[#130c24] px-3 py-2"
        >
          <input
            v-model="selected"
            type="checkbox"
            :value="upgrade.code"
            class="accent-purple-600"
          />
          {{ upgrade.name }} ({{ quantity }})
        </label>
      </div>
    </fieldset>
    <p v-if="error" role="alert" class="mt-3 text-red-300">{{ error }}</p>
    <button
      v-if="session"
      type="button"
      class="mt-3 cursor-pointer text-sm underline hover:text-white"
      @click="stopFollowing"
    >
      Dit potje niet meer volgen
    </button>
  </section>
</template>
