
<script setup>
// Haal de gekochte upgrades op uit de gedeelde store.
import { purchasedUpgrades } from '../stores/upgradeStore'

// Zet een upgrade aan of uit.
function toggleUpgrade(upgrade) {
  upgrade.active = !upgrade.active
}
</script>

<template>
  <main>
    <h1>My Upgrades</h1>

    <!-- Toon een bericht als er nog geen upgrades zijn gekocht. -->
    <p v-if="purchasedUpgrades.length === 0">
      Je hebt nog geen upgrades gekocht.
    </p>

    <section v-else>
      <!-- Toon alle gekochte upgrades. -->
      <article
        v-for="upgrade in purchasedUpgrades"
        :key="upgrade.id"
      >
        <h2>{{ upgrade.name }}</h2>

        <img
          :src="upgrade.image"
          :alt="'Afbeelding van ' + upgrade.name"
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
          @click="toggleUpgrade(upgrade)"
        >
          {{ upgrade.active ? 'Uitschakelen' : 'Inschakelen' }}
        </button>
      </article>
    </section>
  </main>
</template>
