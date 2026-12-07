
<script setup>
// Haal het saldo en de gekochte upgrades op uit de gedeelde store.
import { coins, purchasedUpgrades } from '../stores/upgradeStore'

// Hier bewaren we meldingen voor de speler.
import { ref } from 'vue'
const message = ref('')

// De drie Must-have upgrades van ons spel.
const upgrades = [
  {
    id: 1,
    name: 'Speed',
    description: 'De speler kan sneller lopen.',
    price: 100,
    image: '/images/Speed.jpg'
  },
  {
    id: 2,
    name: 'Jump',
    description: 'De speler kan hoger springen.',
    price: 150,
    image: '/images/Jump.jpg'
  },
  {
    id: 3,
    name: 'Magnet',
    description: 'Trekt automatisch coins naar de speler.',
    price: 200,
    image: '/images/Magnet.jpg'
  }
]

// Deze functie wordt uitgevoerd wanneer de speler op Kopen klikt.
function buyUpgrade(upgrade) {

  // Controleer of de speler deze upgrade al heeft gekocht.
  const alreadyPurchased = purchasedUpgrades.value.some(
    item => item.id === upgrade.id
  )

  if (alreadyPurchased) {
    message.value = 'Je hebt deze upgrade al gekocht!'
    return
  }

  // Controleer of de speler genoeg coins heeft.
  if (coins.value < upgrade.price) {
    message.value = 'Je hebt niet genoeg coins!'
    return
  }

  // Trek de prijs af van het gedeelde saldo.
  coins.value -= upgrade.price

  // Bewaar de upgrade in de gedeelde lijst.
  purchasedUpgrades.value.push(upgrade)

  // Toon een bericht aan de speler.
  message.value = upgrade.name + ' is succesvol gekocht!'
}
</script>

<template>
  <main>
    <h1>Coin Shop</h1>

    <!-- Toon het huidige saldo van de speler. -->
    <section>
      <h2>Huidig aantal coins</h2>
      <p>{{ coins }} coins</p>
    </section>

    <!-- Toon een melding na een aankoop. -->
    <p v-if="message">{{ message }}</p>

    <section>
      <h2>Beschikbare upgrades</h2>

      <!-- Herhaal dit artikel voor iedere upgrade. -->
      <article v-for="upgrade in upgrades" :key="upgrade.id">
        <h3>{{ upgrade.name }}</h3>

        <img
          :src="upgrade.image"
          :alt="'Afbeelding van ' + upgrade.name"
        />

        <p>{{ upgrade.description }}</p>
        <p>Prijs: {{ upgrade.price }} coins</p>

        <!-- Schakel de knop uit als de upgrade al gekocht is. -->
        <button
          type="button"
          :disabled="purchasedUpgrades.some(item => item.id === upgrade.id)"
          @click="buyUpgrade(upgrade)"
        >
          {{
            purchasedUpgrades.some(item => item.id === upgrade.id)
              ? 'Gekocht'
              : 'Kopen'
          }}
        </button>
      </article>
    </section>
  </main>
</template>