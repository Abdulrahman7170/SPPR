<script setup>
import { computed, onMounted, ref } from 'vue'
import { Line } from 'vue-chartjs'
import {
  Chart as ChartJS,
  LineElement,
  PointElement,
  CategoryScale,
  LinearScale,
  Filler,
  Tooltip,
  Legend,
} from 'chart.js'
import { getPlayers, getPlayerScores } from '@/api'

ChartJS.register(LineElement, PointElement, CategoryScale, LinearScale, Filler, Tooltip, Legend)

const scores = ref([])
const loading = ref(true)
const error = ref(null)

const alsLijst = (data) =>
  Array.isArray(data) ? data : data?.items ?? data?.scores ?? data?.players ?? []

onMounted(async () => {
  try {
    const players = alsLijst(await getPlayers())
    const perSpeler = await Promise.all(players.map((p) => getPlayerScores(p.id)))
    scores.value = perSpeler.flatMap(alsLijst)
    console.log('Alle scores:', scores.value)
  } catch (e) {
    console.error('Fout bij ophalen scores:', e)
    error.value = e.message
  } finally {
    loading.value = false
  }
})

// Pas aan als jouw API een ander datumveld gebruikt
const datumVan = (s) => s.created_at ?? s.played_at ?? s.date ?? null

// Per dag optellen: { '2026-12-16': 450, '2026-12-17': 300, ... }
const perDag = computed(() => {
  const dagen = {}
  for (const s of scores.value) {
    const d = datumVan(s)
    if (!d) continue
    const dag = new Date(d).toISOString().slice(0, 10)
    dagen[dag] = (dagen[dag] ?? 0) + Number(s.score ?? 0)
  }
  return Object.entries(dagen).sort(([a], [b]) => a.localeCompare(b))
})

const totaal = computed(() => perDag.value.reduce((som, [, n]) => som + n, 0))

const chartData = computed(() => ({
  labels: perDag.value.map(([dag]) => new Date(dag).toLocaleDateString('nl-NL')),
  datasets: [
    {
      label: 'Score per dag (alle spelers)',
      data: perDag.value.map(([, n]) => n),
      borderColor: '#a855f7',
      backgroundColor: 'rgba(168, 85, 247, 0.2)',
      fill: true,
      tension: 0.3,
      pointRadius: 3,
    },
  ],
}))

const chartOptions = {
  responsive: true,
  maintainAspectRatio: false,
  plugins: { legend: { labels: { color: '#e5e7eb' } } },
  scales: {
    x: { ticks: { color: '#b9adca', maxTicksLimit: 8 }, grid: { color: '#2a1359' } },
    y: { ticks: { color: '#b9adca' }, grid: { color: '#2a1359' }, beginAtZero: true },
  },
}
</script>

<template>
  <section class="m-2 inline-block min-h-[90px] w-[calc(88%_+_20px)] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] text-white shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
    <h2 class="mt-0 mb-3 text-xl text-[#c084fc]">Score per dag van alle spelers</h2>
    <p v-if="loading" class="text-gray-300">Laden...</p>
    <p v-else-if="error" class="text-red-300">Er ging iets mis: {{ error }}</p>
    <p v-else-if="perDag.length === 0" class="text-gray-300">
      Nog geen scores met een datum om te tonen.
    </p>
    <div v-else>
      <p class="m-0 text-4xl font-bold">{{ totaal }}</p>
      <p class="mt-1 mb-3 text-sm text-gray-300">punten in totaal</p>
      <div class="h-64">
        <Line :data="chartData" :options="chartOptions" />
      </div>
    </div>
  </section>
</template>