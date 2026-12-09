<script setup>
import { computed, onMounted, ref } from 'vue'
import * as api from '../api'
import { isLoggedIn, loadPlayer, player } from '../stores/authStore'
import { activeBoosts, loadMyUpgrades, purchasedUpgrades } from '../stores/upgradeStore'

const stats = ref(null)
const players = ref([])
const top10 = ref([])
const error = ref('')

// Spelen
const joinCode = ref('')
const waiting = ref(false)
const lastResult = ref(null)
const playError = ref('')

// Hoogste score in de top 10, voor de breedte van de balken in de grafiek.
const maxScore = computed(() => Math.max(1, ...top10.value.map((p) => p.best_score)))

// Namen van de ingeschakelde boosts, om te laten zien wat er meegaat.
const activeBoostNames = computed(() =>
  purchasedUpgrades.value
    .filter((item) => activeBoosts.value.includes(item.upgrade.code))
    .map((item) => item.upgrade.name),
)

async function loadData() {
  error.value = ''
  try {
    ;[stats.value, players.value, top10.value] = await Promise.all([
      api.getStats(),
      api.getPlayers(),
      api.getLeaderboard(10),
    ])
  } catch (err) {
    error.value = 'Kan gegevens niet laden. Draait de API? (' + err.message + ')'
  }
}

onMounted(async () => {
  await loadData()
  if (isLoggedIn.value) await loadMyUpgrades()
})

// Start een potje: de API maakt een sessie, de game wordt geopend en wij wachten op de score.
async function play() {
  playError.value = ''
  lastResult.value = null
  try {
    const session = await api.startGame(activeBoosts.value)
    joinCode.value = session.join_code
    waiting.value = true
    await loadMyUpgrades() // ingezette boosts zijn nu 1 minder

    lastResult.value = await api.waitForGameResult(session.session_id)
    await Promise.all([loadPlayer(), loadData()])
  } catch (err) {
    playError.value = err.message
  } finally {
    waiting.value = false
    joinCode.value = ''
  }
}

function formatDate(value) {
  return new Date(value + 'Z').toLocaleDateString('nl-NL')
}
</script>

<template>
  <main>
    <h1>Dashboard</h1>

    <p v-if="error" class="error">{{ error }}</p>

    <!-- Game starten vanuit de website -->
    <section class="play">
      <h2>Spelen</h2>
      <template v-if="isLoggedIn">
        <p>
          Je speelt als <strong>{{ player.username }}</strong> met
          {{ activeBoostNames.length ? activeBoostNames.join(', ') : 'geen boosts' }}.
          <RouterLink to="/my-upgrades">Boosts aanpassen</RouterLink>
        </p>
        <button type="button" :disabled="waiting" @click="play">Speel Coin Collector</button>

        <div v-if="waiting">
          <p>De game wordt geopend... Wachten op je score.</p>
          <p>
            Start de game niet vanzelf? Open de game en typ deze code in:
            <strong class="code">{{ joinCode }}</strong>
          </p>
        </div>

        <div v-if="lastResult" class="success">
          <p>
            Je score: <strong>{{ lastResult.score }}</strong> – {{ lastResult.coins_collected }} coins verzameld
            ({{ lastResult.golden_coins_collected }} gouden)
          </p>
          <p>Nieuw saldo: {{ player.coins }} coins</p>
        </div>
        <p v-if="playError" class="error">{{ playError }}</p>
      </template>
      <p v-else><RouterLink to="/login">Log in</RouterLink> om te spelen.</p>
    </section>

    <section>
      <h2>Totaal aantal spelers</h2>
      <p class="big">{{ stats?.total_players ?? '–' }}</p>
    </section>

    <section>
      <h2>Totaal aantal verzamelde coins</h2>
      <p class="big">{{ stats?.total_coins_collected ?? '–' }}</p>
      <p v-if="stats" class="hint">In {{ stats.total_games }} potjes, hoogste score: {{ stats.highest_score }}</p>
    </section>

    <section>
      <h2>Overzicht van spelers</h2>
      <p v-if="players.length === 0">Nog geen spelers.</p>
      <table v-else>
        <thead>
          <tr>
            <th>Speler</th>
            <th>Beste score</th>
            <th>Potjes</th>
            <th>Lid sinds</th>
          </tr>
        </thead>
        <tbody>
          <tr v-for="p in players" :key="p.id">
            <td>{{ p.username }}</td>
            <td>{{ p.best_score }}</td>
            <td>{{ p.games_played }}</td>
            <td>{{ formatDate(p.created_at) }}</td>
          </tr>
        </tbody>
      </table>
    </section>

    <section>
      <h2>Top 10 beste spelers</h2>
      <p v-if="top10.length === 0">Er is nog niet gespeeld.</p>
      <ol v-else>
        <li v-for="entry in top10" :key="entry.player_id">
          <strong>{{ entry.username }}</strong> – {{ entry.best_score }} punten
        </li>
      </ol>
    </section>

    <section>
      <h2>Grafiek met spelersscores</h2>
      <div v-for="entry in top10" :key="entry.player_id" class="bar-row">
        <span class="bar-label">{{ entry.username }}</span>
        <span class="bar" :style="{ width: (entry.best_score / maxScore) * 100 + '%' }"></span>
        <span class="bar-value">{{ entry.best_score }}</span>
      </div>
    </section>
  </main>
</template>
