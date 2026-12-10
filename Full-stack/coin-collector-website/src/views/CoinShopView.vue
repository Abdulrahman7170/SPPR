
<script setup>
import { ref } from 'vue'

// Haal het saldo en de gekochte upgrades uit de gedeelde store.
import { coins, purchasedUpgrades } from '../stores/upgradeStore'

const message = ref('')

// De drie beschikbare upgrades.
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

// Zoek het huidige level van een upgrade.
function getLevel(upgrade) {
  const purchased = purchasedUpgrades.value.find(
    item => item.id === upgrade.id
  )

  return purchased ? purchased.level : 0
}

// Bereken de prijs van het volgende level.
function getNextPrice(upgrade) {
  return upgrade.price * (getLevel(upgrade) + 1)
}

// Deze functie wordt uitgevoerd wanneer de speler op Kopen klikt.
function buyUpgrade(upgrade) {
  const currentLevel = getLevel(upgrade)

  // Controleer of het maximale level al bereikt is.
  if (currentLevel >= 3) {
    message.value = 'Je hebt het maximale level bereikt!'
    return
  }

  // Bereken de prijs van het volgende level.
  const price = getNextPrice(upgrade)

  // Controleer of de speler genoeg coins heeft.
  if (coins.value < price) {
    message.value = 'Je hebt niet genoeg coins!'
    return
  }

  // Trek de prijs af van het saldo.
  coins.value -= price

  // Zoek de upgrade in de lijst met gekochte upgrades.
  const purchased = purchasedUpgrades.value.find(
    item => item.id === upgrade.id
  )

  if (purchased) {
    // Verhoog het level als de upgrade al gekocht is.
    purchased.level++
  } else {
    // Voeg de upgrade toe als dit de eerste aankoop is.
    purchasedUpgrades.value.push({
      ...upgrade,
      level: 1,
      active: true
    })
  }

  message.value = upgrade.name + ' is gekocht! Level ' + (currentLevel + 1)
}
</script>

<template>
  <main>
    <h1>Coin Shop</h1>

    <section>
      <h2>Huidig aantal coins</h2>
      <p>{{ coins }} coins</p>
    </section>

    <!-- Toon een melding na een aankoop. -->
    <p v-if="message">{{ message }}</p>

    <section>
      <h2>Beschikbare upgrades</h2>

      <article v-for="upgrade in upgrades" :key="upgrade.id">
        <h3>{{ upgrade.name }}</h3>

        <img
          :src="upgrade.image"
          :alt="'Afbeelding van ' + upgrade.name"
        />

        <p>{{ upgrade.description }}</p>

        <!-- Toon het huidige level. -->
        <p>Level: {{ getLevel(upgrade) }}/3</p>

        <!-- Toon de prijs van het volgende level. -->
        <p v-if="getLevel(upgrade) < 3">
          Volgende level: {{ getNextPrice(upgrade) }} coins
        </p>

        <p v-else>
          Maximaal level bereikt!
        </p>

        <button
          type="button"
          :disabled="getLevel(upgrade) >= 3"
          @click="buyUpgrade(upgrade)"
        >
          {{ getLevel(upgrade) >= 3 ? 'Max level' : 'Kopen' }}
        </button>
      </article>
    </section>
  </main>
</template>
