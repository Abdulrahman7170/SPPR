<script setup>
import { onMounted, ref } from 'vue'
import { useRouter } from 'vue-router'
import * as api from '../api'
import { logout, player } from '../stores/authStore'

const router = useRouter()

const dashboard = ref(null)
const scores = ref([])
const coinHistory = ref([])
const error = ref('')

// Wachtwoord wijzigen
const currentPassword = ref('')
const newPassword = ref('')
const passwordMessage = ref('')
const passwordError = ref('')

onMounted(async () => {
  try {
    ;[dashboard.value, scores.value, coinHistory.value] = await Promise.all([
      api.getDashboard(),
      api.getMyScores(50),
      api.getCoinHistory(),
    ])
    player.value = dashboard.value.player
  } catch (err) {
    error.value = err.message
  }
})

async function changePassword() {
  passwordMessage.value = ''
  passwordError.value = ''
  try {
    await api.updateMe({ password: newPassword.value, current_password: currentPassword.value })
    passwordMessage.value = 'Wachtwoord gewijzigd.'
    currentPassword.value = ''
    newPassword.value = ''
  } catch (err) {
    passwordError.value = err.message
  }
}

async function doLogout() {
  await logout()
  router.push('/login')
}

function formatDate(value) {
  return new Date(value + 'Z').toLocaleString('nl-NL', { dateStyle: 'short', timeStyle: 'short' })
}
</script>

<template>
  <main>
    <h1>Mijn account</h1>

    <p v-if="error" class="error">{{ error }}</p>

    <section>
      <h2>Spelersnaam</h2>
      <p>{{ player?.username }} <span class="hint">({{ player?.email }})</span></p>
    </section>

    <section>
      <h2>Huidig aantal coins</h2>
      <p class="big">{{ player?.coins }}</p>
      <p class="hint">Totaal ooit verzameld: {{ player?.total_coins_collected }}</p>
    </section>

    <section>
      <h2>Gamegeschiedenis</h2>
      <p v-if="scores.length === 0">Je hebt nog niet gespeeld.</p>
      <table v-else>
        <thead>
          <tr>
            <th>Datum</th>
            <th>Score</th>
            <th>Coins</th>
            <th>Gouden</th>
            <th>Level</th>
          </tr>
        </thead>
        <tbody>
          <tr v-for="s in scores" :key="s.id">
            <td>{{ formatDate(s.created_at) }}</td>
            <td>{{ s.score }}</td>
            <td>{{ s.coins_collected }}</td>
            <td>{{ s.golden_coins_collected }}</td>
            <td>{{ s.level }}</td>
          </tr>
        </tbody>
      </table>
    </section>

    <section>
      <h2>Behaalde scores</h2>
      <template v-if="dashboard">
        <p>Beste score: <strong>{{ dashboard.best_score }}</strong></p>
        <p>Aantal potjes: {{ dashboard.games_played }}</p>
        <p>Plek op de ranglijst: {{ dashboard.rank ?? 'nog niet gespeeld' }}</p>
      </template>
    </section>

    <section>
      <h2>Gekochte upgrades</h2>
      <p v-if="dashboard && dashboard.upgrades.length === 0">Nog geen upgrades gekocht.</p>
      <ul v-else-if="dashboard">
        <li v-for="item in dashboard.upgrades" :key="item.upgrade.code">
          {{ item.upgrade.name }} <span v-if="item.upgrade.consumable">({{ item.quantity }}x)</span>
        </li>
      </ul>
    </section>

    <section>
      <h2>Coin-geschiedenis</h2>
      <p v-if="coinHistory.length === 0">Nog geen coins verdiend of uitgegeven.</p>
      <ul v-else>
        <li v-for="t in coinHistory" :key="t.id">
          {{ formatDate(t.created_at) }}:
          <strong>{{ t.amount > 0 ? '+' : '' }}{{ t.amount }}</strong>
          {{ t.reason === 'game' ? 'uit een potje' : 'gekocht: ' + t.reference }}
          (saldo {{ t.balance_after }})
        </li>
      </ul>
    </section>

    <section>
      <h2>Wachtwoord wijzigen</h2>
      <form @submit.prevent="changePassword">
        <label for="current-password">Huidig wachtwoord</label>
        <input id="current-password" v-model="currentPassword" type="password" autocomplete="current-password" required />

        <label for="new-password">Nieuw wachtwoord (minstens 6 tekens)</label>
        <input id="new-password" v-model="newPassword" type="password" autocomplete="new-password" minlength="6" required />

        <p v-if="passwordMessage" class="success">{{ passwordMessage }}</p>
        <p v-if="passwordError" class="error">{{ passwordError }}</p>
        <button type="submit">Wachtwoord wijzigen</button>
      </form>
    </section>

    <button type="button" @click="doLogout">Uitloggen</button>
  </main>
</template>
