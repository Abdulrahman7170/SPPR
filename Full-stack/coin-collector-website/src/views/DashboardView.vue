<script setup>
import TotalPlayers from '../components/TotalPlayers.vue'
import TotalCoins from '../components/TotalCoins.vue'
import PlayerList from '../components/PlayerList.vue'
import TopPlayers from '../components/TopPlayers.vue'
import ScoreChart from '../components/ScoreChart.vue'
</script>

<template>
  <main>
    <h1 >Dashboard</h1>

    <TotalPlayers />
    <TotalCoins />
    <PlayerList />
    <TopPlayers />
    <ScoreChart />
  </main>
</template>