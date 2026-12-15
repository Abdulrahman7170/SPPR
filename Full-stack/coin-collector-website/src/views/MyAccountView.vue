<script setup>
import { onMounted, ref } from 'vue'
import { getMyUpgrades } from '@/api'
import PlayGame from '../components/Player/PlayGame.vue'
import PlayerName from '../components/Player/PlayerName.vue'
import TotalCoinsPlayer from '../components/Player/TotalCoinsPlayer.vue'
import GameHistory from '../components/Player/GameHistory.vue'
import AchievedScores from '../components/Player/AchievedScores.vue'
import BoughtUpgrades from '../components/Player/BoughtUpgrades.vue'

const upgrades = ref([])
const loading = ref(true)
const error = ref('')
const lastGame = ref(null)

async function loadUpgrades() {
  loading.value = true
  error.value = ''
  try {
    upgrades.value = await getMyUpgrades()
  } catch (e) {
    upgrades.value = []
    error.value = e.message
  } finally {
    loading.value = false
  }
}

onMounted(loadUpgrades)
</script>

<template>
  <main class="rounded-[20px] border border-[#3b1d8a] bg-[#0f0a1c] p-[25px] text-center shadow-[0_0_30px_#1f0f45] max-[600px]:p-4">
    <h1 class="mb-[25px] mt-0 text-[38px] text-white [text-shadow:0_0_15px_#7c3aed] max-[600px]:text-[28px]">Mijn account</h1>
    <PlayGame
      :upgrades="upgrades"
      :loading="loading"
      @refresh-upgrades="loadUpgrades"
      @finished="lastGame = $event"
    />
    <PlayerName />
    <div :key="lastGame" class="contents">
      <TotalCoinsPlayer />
      <GameHistory />
      <AchievedScores />
    </div>
    <BoughtUpgrades :upgrades="upgrades" :loading="loading" :error="error" />
  </main>
</template>
