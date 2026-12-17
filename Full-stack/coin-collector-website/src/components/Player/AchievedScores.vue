<script setup>
import { computed, onMounted, ref } from 'vue'
import { getMyScores } from '@/api'

const scores = ref([])
const loading = ref(true)
const error = ref(null)

// Hoogste score (met bijbehorende coins)
const best = computed(() => {
  if (scores.value.length === 0) return null
  return scores.value.reduce((max, s) => (s.score > max.score ? s : max))
})

onMounted(async () => {
  try {
    const data = await getMyScores(100)
    scores.value = Array.isArray(data)
      ? data
      : data?.items ?? data?.scores ?? data?.results ?? []
  } catch (e) {
    console.error('Fout bij ophalen scores:', e)
    error.value = e.status === 401 ? 'Je bent niet ingelogd.' : e.message
  } finally {
    loading.value = false
  }
})
</script>

<template>
  <section class="m-2 inline-block min-h-[90px] w-[44%] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] text-white shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
    <h2 class="mt-0 mb-3 text-xl text-[#c084fc]">
      <i class="las la-trophy mr-2" aria-hidden="true"></i>
      Best behaalde score
    </h2>
    <p v-if="loading" class="text-gray-300">Laden...</p>
    <p v-else-if="error" class="text-red-300">Er ging iets mis: {{ error }}</p>
    <p v-else-if="!best" class="text-gray-300">Nog geen scores behaald.</p>
    <div v-else class="text-center">
      <p class="m-0 text-5xl font-bold text-white">{{ best.score }}</p>
      <p class="mt-2 mb-0 text-sm text-gray-300">
        {{ best.coins_collected }} coins verzameld
      </p>
    </div>
  </section>
</template>