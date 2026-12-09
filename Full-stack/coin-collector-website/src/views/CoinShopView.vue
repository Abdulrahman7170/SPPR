<script setup>
import { computed, onMounted, ref } from 'vue'
import { isLoggedIn } from '../stores/authStore'
import {
  buy,
  CATEGORY_NAMES,
  coins,
  imageFor,
  loadMyUpgrades,
  loadShop,
  ownedQuantity,
  shopItems,
} from '../stores/upgradeStore'

// Hier bewaren we meldingen voor de speler.
const message = ref('')
const error = ref('')
const loading = ref(true)

// De items per categorie (boosts, perks, personages).
const groups = computed(() =>
  Object.entries(CATEGORY_NAMES)
    .map(([category, title]) => ({
      category,
      title,
      items: shopItems.value.filter((item) => item.category === category),
    }))
    .filter((group) => group.items.length > 0),
)

onMounted(async () => {
  try {
    await loadShop()
    if (isLoggedIn.value) await loadMyUpgrades()
  } catch (err) {
    error.value = 'Kan de shop niet laden: ' + err.message
  } finally {
    loading.value = false
  }
})

// Kan de speler dit item (nog) kopen?
function canBuy(item) {
  return isLoggedIn.value && ownedQuantity(item.code) < item.max_quantity && coins.value >= item.price
}

function buttonText(item) {
  if (!isLoggedIn.value) return 'Log in om te kopen'
  if (ownedQuantity(item.code) >= item.max_quantity) return 'Gekocht'
  if (coins.value < item.price) return 'Niet genoeg coins'
  return 'Kopen'
}

// Deze functie wordt uitgevoerd wanneer de speler op Kopen klikt.
async function buyItem(item) {
  message.value = ''
  error.value = ''
  try {
    await buy(item.code)
    message.value = item.name + ' is succesvol gekocht!'
  } catch (err) {
    error.value = err.message
  }
}
</script>

<template>
  <main>
    <h1>Coin Shop</h1>

    <!-- Toon het huidige saldo van de speler. -->
    <section v-if="isLoggedIn">
      <h2>Huidig aantal coins</h2>
      <p>{{ coins }} coins</p>
    </section>
    <p v-else><RouterLink to="/login">Log in</RouterLink> om upgrades te kopen.</p>

    <!-- Toon een melding na een aankoop. -->
    <p v-if="message" class="success">{{ message }}</p>
    <p v-if="error" class="error">{{ error }}</p>
    <p v-if="loading">Laden...</p>

    <section v-for="group in groups" :key="group.category">
      <h2>{{ group.title }}</h2>

      <!-- Herhaal dit artikel voor iedere upgrade. -->
      <article v-for="item in group.items" :key="item.code" class="card">
        <h3>{{ item.name }}</h3>

        <img v-if="imageFor(item.code)" :src="imageFor(item.code)" :alt="'Afbeelding van ' + item.name" />

        <p>{{ item.description }}</p>
        <p>Prijs: {{ item.price }} coins</p>
        <p v-if="item.consumable" class="hint">Wordt verbruikt: 1 per potje.</p>
        <p v-if="isLoggedIn && ownedQuantity(item.code) > 0">Je hebt er: {{ ownedQuantity(item.code) }}</p>

        <button type="button" :disabled="!canBuy(item)" @click="buyItem(item)">
          {{ buttonText(item) }}
        </button>
      </article>
    </section>
  </main>
</template>
