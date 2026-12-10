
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
  <main class="rounded-[20px] border border-[#3b1d8a] bg-[#0f0a1c] p-[25px] text-center shadow-[0_0_30px_#1f0f45] max-[600px]:p-4">
    <h1 class="mb-[25px] mt-0 text-[38px] text-white [text-shadow:0_0_15px_#7c3aed] max-[600px]:text-[28px]">Coin Shop</h1>

    <section class="m-2 inline-block min-h-[90px] w-[44%] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
      <h2 class="mt-0 text-xl text-[#c084fc]">Huidig aantal coins</h2>
      <p>{{ coins }} coins</p>
    </section>

    <!-- Toon een melding na een aankoop. -->
    <p v-if="message">{{ message }}</p>

    <section class="m-2 inline-block min-h-[90px] w-[44%] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
      <h2 class="mt-0 text-xl text-[#c084fc]">Beschikbare upgrades</h2>

      <article
        v-for="upgrade in upgrades"
        :key="upgrade.id"
        class="mt-[14px] rounded-xl border border-[#2e1a5c] border-l-4 border-l-[#a855f7] bg-[#0c0818] p-[15px] text-left transition duration-300 hover:bg-[#150d2b]"
      >
        <h3>{{ upgrade.name }}</h3>

        <img
          :src="upgrade.image"
          :alt="'Afbeelding van ' + upgrade.name"
          class="mx-auto my-3 block max-h-[180px] max-w-full rounded-[10px] shadow-[0_0_10px_#2a1359]"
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
          class="mt-[18px] cursor-pointer rounded-[10px] border-0 bg-[linear-gradient(90deg,#7c3aed,#a855f7)] px-[22px] py-[11px] font-bold text-white shadow-[0_0_10px_#5b21b6] transition duration-300 hover:-translate-y-0.5 hover:shadow-[0_0_20px_#a855f7] disabled:cursor-not-allowed disabled:opacity-60"
          :disabled="getLevel(upgrade) >= 3"
          @click="buyUpgrade(upgrade)"
        >
          {{ getLevel(upgrade) >= 3 ? 'Max level' : 'Kopen' }}
        </button>
      </article>
    </section>
  </main>
</template>
