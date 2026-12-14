<script setup>
import { ref, computed, onMounted } from 'vue'
import { getPlayers } from '@/api'

const players = ref([])
const loading = ref(true)
const error = ref(null)

const topPlayers = computed(() =>
  [...players.value]
    .sort((a, b) => b.best_score - a.best_score)
    .slice(0, 10)
)

onMounted(async () => {
  try 
  {
    players.value = await getPlayers()
  } 
  catch (e) 
  {
    console.error('Fout bij ophalen spelers:', e)
    error.value = e.message
  } 
  finally 
  {
    loading.value = false
  }
})
</script>

<template>
  <section class="m-2 inline-block min-h-[90px] w-[44%] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
    <h2 class="mt-0 mb-3 text-xl text-[#c084fc]">Top 10 beste spelers</h2>

    <p v-if="loading">Laden...</p>
    <p v-else-if="error">Er ging iets mis: {{ error }}</p>

    <div v-else class="max-h-72 overflow-y-auto">
      <table class="w-full border-collapse text-left text-sm">
        <thead>
          <tr class="border-b border-[#3b1d8a] text-xs uppercase tracking-wide text-[#c084fc]">
            <th class="px-3 py-2">#</th>
            <th class="px-3 py-2">Naam</th>
            <th class="px-3 py-2 text-right">Score</th>
          </tr>
        </thead>
        <tbody>
          <tr
            v-for="(player, index) in topPlayers"
            :key="player.id"
            class="border-b border-[#2a1359] transition-colors last:border-b-0 hover:bg-[#2a1359]/60">
            <td class="px-3 py-2 text-gray-400">{{ index + 1 }}</td>
            <td class="px-3 py-2 font-medium text-white">{{ player.username }}</td>
            <td class="px-3 py-2 text-right text-gray-300">{{ player.best_score }}</td>
          </tr>
        </tbody>
      </table>
    </div>
  </section>
</template>