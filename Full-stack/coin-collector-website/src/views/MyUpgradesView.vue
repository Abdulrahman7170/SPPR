
<script setup>
// Haal de gekochte upgrades op uit dezelfde store als de Coin Shop.
import { purchasedUpgrades } from '../stores/upgradeStore'

// Deze functie verandert de status van een upgrade.
function toggleUpgrade(upgrade) {
  upgrade.active = !upgrade.active
}
</script>

<template>
  <main>
    <h1>My Upgrades</h1>

    <!-- Toon een bericht als de speler nog niets heeft gekocht. -->
    <p v-if="purchasedUpgrades.length === 0">
      Je hebt nog geen upgrades gekocht.
    </p>

    <!-- Toon alle upgrades die de speler heeft gekocht. -->
    <section v-else>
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

        <!-- Toon of de upgrade actief of inactief is. -->
        <p>
          Status:
          {{ upgrade.active ? 'Actief' : 'Inactief' }}
        </p>

        <!-- Hiermee kan de speler de upgrade aan- of uitzetten. -->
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
