<script setup>
import { computed, onMounted, ref } from 'vue'
import * as api from '../api'
import { player } from '../stores/authStore'
import {
  activeBoosts,
  imageFor,
  loadMyUpgrades,
  purchasedUpgrades,
  toggleBoost,
} from '../stores/upgradeStore'

const error = ref('')
const loading = ref(true)
const characters = ref([])

// Boosts en perks (verbruikbaar) apart van de personages.
const boosts = computed(() => purchasedUpgrades.value.filter((item) => item.upgrade.consumable))

onMounted(async () => {
  try {
    await loadMyUpgrades()
    characters.value = await api.getCharacters()
  } catch (err) {
    error.value = err.message
  } finally {
    loading.value = false
  }
})

// Personage kiezen: de game krijgt dit personage mee bij het volgende potje.
async function chooseCharacter(code) {
  error.value = ''
  try {
    player.value = await api.selectCharacter(code)
    characters.value = await api.getCharacters()
  } catch (err) {
    error.value = err.message
  }
}
</script>

<template>
  <main>
    <h1>My Upgrades</h1>

    <p v-if="error" class="error">{{ error }}</p>
    <p v-if="loading">Laden...</p>

    <section>
      <h2>Boosts</h2>
      <p class="hint">
        Ingeschakelde boosts gaan mee in je volgende potje (via "Speel" op het dashboard). Elke boost kost dan 1 uit je
        voorraad.
      </p>

      <!-- Toon een bericht als de speler nog niets heeft gekocht. -->
      <p v-if="!loading && boosts.length === 0">
        Je hebt nog geen boosts gekocht. <RouterLink to="/coin-shop">Naar de Coin Shop</RouterLink>
      </p>

      <!-- Toon alle boosts die de speler heeft gekocht. -->
      <article v-for="item in boosts" :key="item.upgrade.code" class="card">
        <h3>{{ item.upgrade.name }}</h3>

        <img
          v-if="imageFor(item.upgrade.code)"
          :src="imageFor(item.upgrade.code)"
          :alt="'Afbeelding van ' + item.upgrade.name"
        />

        <p>{{ item.upgrade.description }}</p>
        <p>Aantal: {{ item.quantity }}</p>

        <!-- Toon of de upgrade actief of inactief is. -->
        <p>
          Status:
          {{ activeBoosts.includes(item.upgrade.code) ? 'Actief' : 'Inactief' }}
        </p>

        <!-- Hiermee kan de speler de upgrade aan- of uitzetten. -->
        <button type="button" @click="toggleBoost(item.upgrade.code)">
          {{ activeBoosts.includes(item.upgrade.code) ? 'Uitschakelen' : 'Inschakelen' }}
        </button>
      </article>
    </section>

    <section>
      <h2>Personage</h2>

      <article v-for="character in characters" :key="character.code" class="card">
        <h3>{{ character.name }}</h3>
        <p>{{ character.description }}</p>

        <p v-if="character.selected"><strong>Gekozen</strong></p>
        <button v-else-if="character.owned" type="button" @click="chooseCharacter(character.code)">Kiezen</button>
        <p v-else class="hint">
          Nog niet gekocht ({{ character.price }} coins) – <RouterLink to="/coin-shop">Coin Shop</RouterLink>
        </p>
      </article>
    </section>
  </main>
</template>
