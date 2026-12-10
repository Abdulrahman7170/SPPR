
<script setup>
// Haal de gekochte upgrades op uit de gedeelde store.
import { purchasedUpgrades } from '../stores/upgradeStore'

// Zet een upgrade aan of uit.
function toggleUpgrade(upgrade) {
  upgrade.active = !upgrade.active
}
</script>

<template>
  <main class="rounded-[20px] border border-[#3b1d8a] bg-[#0f0a1c] p-[25px] text-center shadow-[0_0_30px_#1f0f45] max-[600px]:p-4">
    <h1 class="mb-[25px] mt-0 text-[38px] text-white [text-shadow:0_0_15px_#7c3aed] max-[600px]:text-[28px]">My Upgrades</h1>

    <!-- Toon een bericht als er nog geen upgrades zijn gekocht. -->
    <p v-if="purchasedUpgrades.length === 0">
      Je hebt nog geen upgrades gekocht.
    </p>

    <section v-else class="m-2 inline-block min-h-[90px] w-[44%] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
      <!-- Toon alle gekochte upgrades. -->
      <article
        v-for="upgrade in purchasedUpgrades"
        :key="upgrade.id"
        class="mt-[14px] rounded-xl border border-[#2e1a5c] border-l-4 border-l-[#a855f7] bg-[#0c0818] p-[15px] text-left transition duration-300 hover:bg-[#150d2b]"
      >

        <h2 class="mt-0 text-xl text-[#c084fc]">{{ upgrade.name }}</h2>

        <img
          :src="upgrade.image"
          :alt="'Afbeelding van ' + upgrade.name"
          class="mx-auto my-3 block max-h-[180px] max-w-full rounded-[10px] shadow-[0_0_10px_#2a1359]"
        />

        <p>{{ upgrade.description }}</p>

        <!-- Toon het huidige level. -->
        <p>Level: {{ upgrade.level }}/3</p>

        <!-- Toon de actieve status. -->
        <p>
          Status: {{ upgrade.active ? 'Actief' : 'Inactief' }}
        </p>

        <button
          type="button"
          class="mt-[18px] cursor-pointer rounded-[10px] border-0 bg-[linear-gradient(90deg,#7c3aed,#a855f7)] px-[22px] py-[11px] font-bold text-white shadow-[0_0_10px_#5b21b6] transition duration-300 hover:-translate-y-0.5 hover:shadow-[0_0_20px_#a855f7] disabled:cursor-not-allowed disabled:opacity-60"
          @click="toggleUpgrade(upgrade)"
        >
          {{ upgrade.active ? 'Uitschakelen' : 'Inschakelen' }}
        </button>
      </article>
    </section>
  </main>
</template>
