<script setup>
import { onMounted, ref } from 'vue'
import { getMyUpgrades } from '@/api'

const upgrades = ref([])
const loading = ref(true)
const error = ref(null)

onMounted(async () => {
  try {
    upgrades.value = await getMyUpgrades()
  } catch (e) {
    console.error('Fout bij ophalen upgrades:', e)
    error.value = e.message
  } finally {
    loading.value = false
  }
})
</script>

<template>
  <section class="m-2 inline-block min-h-[90px] w-[calc(88%_+_20px)] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
    <h2 class="mt-0 mb-3 text-xl text-[#c084fc]">
      <i class="las la-shopping-cart mr-2" aria-hidden="true"></i>
      Gekochte upgrades
    </h2>
    <p v-if="loading">Laden...</p>
    <p v-else-if="error">Er ging iets mis: {{ error }}</p>
    <p v-else-if="upgrades.length === 0">Nog geen upgrades gekocht.</p>
    <div v-else class="grid gap-3 sm:grid-cols-2">
      <article v-for="item in upgrades" :key="item.upgrade.code" class="rounded-xl border border-[#2a1359] bg-[#0c0818] p-3 text-left">
        <h3 class="m-0 text-base text-white">{{ item.upgrade.name }}</h3>
        <p class="mt-2 mb-0 text-sm text-[#b9adca]">{{ item.upgrade.description }}</p>
        <p class="mt-2 mb-0 text-sm text-[#c084fc]">Aantal: {{ item.quantity }}</p>
      </article>
    </div>
  </section>
</template>