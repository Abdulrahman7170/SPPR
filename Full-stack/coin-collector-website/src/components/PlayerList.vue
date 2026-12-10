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
  <section class="m-2 inline-block min-h-[90px] w-[44%] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
    <h2 class="mt-0 text-xl text-[#c084fc]">Overzicht van spelers</h2>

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