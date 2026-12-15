<script setup>
import TotalPlayers from '../components/Admin/TotalPlayers.vue'
import TotalCoins from '../components/Admin/TotalCoins.vue'
import PlayerList from '../components/Admin/PlayerList.vue'
import TopPlayers from '../components/Admin/TopPlayers.vue'
import ScoreChart from '../components/Admin/ScoreChart.vue'
</script>

<template>
  <main class="rounded-[20px] border border-[#3b1d8a] bg-[#0f0a1c] p-[25px] text-center shadow-[0_0_30px_#1f0f45] max-[600px]:p-4">
    <h1 class="mb-[25px] mt-0 text-[38px] text-white [text-shadow:0_0_15px_#7c3aed] max-[600px]:text-[28px]">Dashboard</h1>

    <TotalPlayers />
    <TotalCoins />
    <PlayerList />
    <TopPlayers />
    <ScoreChart />
  </main>
</template>