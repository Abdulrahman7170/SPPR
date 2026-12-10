<script setup>
import { ref, onMounted } from 'vue'
import { getPlayers } from '@/api'

const players = ref([])
const loading = ref(true)
const error = ref(null)

onMounted(async () => {
  try {
    const data = await getPlayers()
    console.log('Spelers uit de API:', data)
    players.value = data
  } catch (e) {
    console.error('Fout bij ophalen spelers:', e)
    error.value = e.message
  } finally {
    loading.value = false
  }
})
</script>

<template>
  <section>
    <h2>Overzicht van spelers</h2>

    <p v-if="loading">Laden...</p>
    <p v-else-if="error">Er ging iets mis: {{ error }}</p>

    <table v-else>
      <thead>
        <tr>
          <th>Naam</th>
        </tr>
      </thead>
      <tbody>
        <tr v-for="player in players" :key="player.id">
          <td>{{ player.username }}</td>
        </tr>
      </tbody>
    </table>
  </section>
</template>