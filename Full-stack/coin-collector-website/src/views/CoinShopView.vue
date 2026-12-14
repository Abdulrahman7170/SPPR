<script setup>
import { ref } from 'vue'

// De shop gebruikt dezelfde refs als My Upgrades, zodat levels en status
// overal direct beschikbaar blijven.
import { coins, purchasedUpgrades } from '../stores/upgradeStore'

const purchaseMessage = ref({
  text: '',
  type: 'success'
})

// De drie beschikbare upgrades. De basisprijs wordt voor elk volgend level
// vermenigvuldigd met het nieuwe level.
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

// Haalt de opgeslagen upgrade op. Het resultaat is undefined als deze nog
// niet is gekocht.
function getPurchasedUpgrade(upgrade) {
  return purchasedUpgrades.value.find(item => item.id === upgrade.id)
}

// Geeft 0 terug voor een nog niet gekochte upgrade.
function getLevel(upgrade) {
  return getPurchasedUpgrade(upgrade)?.level ?? 0
}

// Level 1 gebruikt de oorspronkelijke prijs, level 2 twee keer die prijs,
// en level 3 drie keer die prijs.
function getNextPrice(upgrade) {
  return upgrade.price * (getLevel(upgrade) + 1)
}

function showMessage(text, type = 'success') {
  purchaseMessage.value = { text, type }
}

// Voert alle aankoopcontroles uit voordat het saldo en de gedeelde store
// worden bijgewerkt.
function buyUpgrade(upgrade) {
  const currentLevel = getLevel(upgrade)

  if (currentLevel >= 3) {
    showMessage(`${upgrade.name} heeft al het maximale level.`, 'error')
    return
  }

  const nextLevel = currentLevel + 1
  const price = getNextPrice(upgrade)

  if (coins.value < price) {
    showMessage(
      `Je hebt niet genoeg coins voor ${upgrade.name} level ${nextLevel}.`,
      'error'
    )
    return
  }

  const purchased = getPurchasedUpgrade(upgrade)

  // Trek pas af nadat alle controles zijn geslaagd.
  coins.value -= price

  if (purchased) {
    // Behoud de bestaande actieve status wanneer een upgrade wordt verbeterd.
    purchased.level = nextLevel
  } else {
    // Een nieuwe upgrade begint standaard op level 1 en is actief.
    purchasedUpgrades.value.push({
      ...upgrade,
      level: 1,
      active: true
    })
  }

  showMessage(
    `${upgrade.name} is gekocht! Level ${nextLevel} is nu beschikbaar.`,
    'success'
  )
}
</script>

<template>
  <main class="coin-shop">
    <header class="shop-header">
      <p class="eyebrow">Upgrade jouw speler</p>
      <h1>Coin Shop</h1>
      <p class="shop-intro">
        Kies een upgrade en verbeter hem stap voor stap tot level 3.
      </p>
    </header>

    <section class="balance-card" aria-label="Huidig aantal coins">
      <span class="balance-label">Huidig aantal coins</span>
      <strong>{{ coins }}</strong>
      <span>coins</span>
    </section>

    <p
      v-if="purchaseMessage.text"
      class="purchase-message"
      :class="`purchase-message--${purchaseMessage.type}`"
      role="status"
      aria-live="polite"
    >
      {{ purchaseMessage.text }}
    </p>

    <section class="upgrades-section" aria-labelledby="upgrades-title">
      <div class="section-heading">
        <h2 id="upgrades-title">Beschikbare upgrades</h2>
        <p>Maximaal 3 levels per upgrade</p>
      </div>

      <div class="upgrade-grid">
        <article
          v-for="upgrade in upgrades"
          :key="upgrade.id"
          class="upgrade-card"
        >
          <div class="image-wrap">
            <img
              :src="upgrade.image"
              :alt="`Afbeelding van ${upgrade.name}`"
            />
          </div>

          <div class="upgrade-content">
            <div class="upgrade-heading">
              <h3>{{ upgrade.name }}</h3>
              <span class="level-badge">Level {{ getLevel(upgrade) }}/3</span>
            </div>

            <p class="description">{{ upgrade.description }}</p>

            <div class="upgrade-details">
              <span>Volgende prijs</span>
              <strong v-if="getLevel(upgrade) < 3">
                {{ getNextPrice(upgrade) }} coins
              </strong>
              <strong v-else>Maximaal level bereikt</strong>
            </div>

            <button
              type="button"
              class="buy-button"
              :disabled="getLevel(upgrade) >= 3"
              @click="buyUpgrade(upgrade)"
            >
              {{
                getLevel(upgrade) >= 3
                  ? 'Maximaal level'
                  : `Koop level ${getLevel(upgrade) + 1}`
              }}
            </button>
          </div>
        </article>
      </div>
    </section>
  </main>
</template>

<style scoped>
.coin-shop {
  box-sizing: border-box;
  width: 100%;
  min-height: 100%;
  padding: 25px;
  text-align: center;
  color: #f8fafc;
  border: 1px solid #3b1d8a;
  border-radius: 20px;
  background: #0f0a1c;
  box-shadow: 0 0 30px #1f0f45;
}

.shop-header {
  margin-bottom: 22px;
}

.eyebrow {
  margin: 0 0 6px;
  color: #c084fc;
  font-size: 0.78rem;
  font-weight: 700;
  letter-spacing: 0.14em;
  text-transform: uppercase;
}

.shop-header h1 {
  margin: 0;
  color: #fff;
  font-size: 38px;
  line-height: 1.2;
  text-shadow: 0 0 15px #7c3aed;
}

.shop-intro {
  margin: 8px 0 0;
  color: #b9adca;
}

.balance-card {
  display: flex;
  align-items: baseline;
  justify-content: center;
  gap: 8px;
  width: min(100%, 430px);
  min-height: 78px;
  margin: 0 auto 18px;
  padding: 16px 20px;
  box-sizing: border-box;
  border: 1px solid #3b1d8a;
  border-radius: 16px;
  background: linear-gradient(145deg, #1f1340, #120b26);
  box-shadow: 0 0 12px #2a1359;
  color: #b9adca;
}

.balance-card strong {
  color: #fff;
  font-size: 2rem;
  line-height: 1;
}

.balance-label {
  margin-right: auto;
  color: #c084fc;
  font-size: 1rem;
  font-weight: 700;
}

.purchase-message {
  width: min(100%, 760px);
  margin: 0 auto 18px;
  padding: 12px 16px;
  box-sizing: border-box;
  border: 1px solid;
  border-radius: 12px;
  font-weight: 700;
}

.purchase-message--success {
  border-color: #6d28d9;
  background: rgba(124, 58, 237, 0.16);
  color: #ddd6fe;
}

.purchase-message--error {
  border-color: #a84464;
  background: rgba(190, 24, 93, 0.13);
  color: #fecdd3;
}

.upgrades-section {
  width: 100%;
  padding: 20px;
  box-sizing: border-box;
  border: 1px solid #3b1d8a;
  border-radius: 16px;
  background: linear-gradient(145deg, #1f1340, #120b26);
  box-shadow: 0 0 12px #2a1359;
}

.section-heading {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  gap: 16px;
  margin-bottom: 18px;
  text-align: left;
}

.section-heading h2 {
  margin: 0;
  color: #c084fc;
  font-size: 1.35rem;
}

.section-heading p {
  margin: 0;
  color: #8f829f;
  font-size: 0.9rem;
}

.upgrade-grid {
  display: grid;
  grid-template-columns: repeat(3, minmax(0, 1fr));
  gap: 16px;
}

.upgrade-card {
  display: flex;
  min-width: 0;
  overflow: hidden;
  flex-direction: column;
  border: 1px solid #2e1a5c;
  border-top: 4px solid #a855f7;
  border-radius: 14px;
  background: #0c0818;
  text-align: left;
  transition:
    transform 180ms ease,
    border-color 180ms ease,
    box-shadow 180ms ease;
}

.upgrade-card:hover {
  transform: translateY(-4px);
  border-color: #a855f7;
  box-shadow: 0 10px 24px rgba(124, 58, 237, 0.18);
}

.image-wrap {
  aspect-ratio: 16 / 10;
  overflow: hidden;
  background: #17102d;
}

.image-wrap img {
  width: 100%;
  height: 100%;
  display: block;
  object-fit: cover;
}

.upgrade-content {
  display: flex;
  flex: 1;
  flex-direction: column;
  padding: 16px;
}

.upgrade-heading {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
}

.upgrade-heading h3 {
  margin: 0;
  color: #fff;
  font-size: 1.25rem;
}

.level-badge {
  flex-shrink: 0;
  padding: 5px 9px;
  border: 1px solid #5b21b6;
  border-radius: 999px;
  background: rgba(124, 58, 237, 0.16);
  color: #ddd6fe;
  font-size: 0.78rem;
  font-weight: 700;
}

.description {
  min-height: 3em;
  margin: 14px 0 18px;
  color: #b9adca;
  line-height: 1.5;
}

.upgrade-details {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-top: auto;
  padding: 12px;
  border-radius: 10px;
  background: #150d2b;
  color: #b9adca;
  font-size: 0.9rem;
}

.upgrade-details strong {
  color: #fff;
  text-align: right;
}

.buy-button {
  width: 100%;
  margin-top: 14px;
  padding: 11px 16px;
  cursor: pointer;
  border: 0;
  border-radius: 10px;
  background: linear-gradient(90deg, #7c3aed, #a855f7);
  box-shadow: 0 0 10px #5b21b6;
  color: #fff;
  font: inherit;
  font-weight: 700;
  transition:
    transform 180ms ease,
    box-shadow 180ms ease,
    filter 180ms ease;
}

.buy-button:hover:not(:disabled) {
  transform: translateY(-2px);
  box-shadow: 0 0 20px #a855f7;
  filter: brightness(1.08);
}

.buy-button:focus-visible {
  outline: 3px solid #ddd6fe;
  outline-offset: 3px;
}

.buy-button:disabled {
  cursor: not-allowed;
  background: #312e3d;
  box-shadow: none;
  color: #91899d;
}

@media (max-width: 900px) {
  .upgrade-grid {
    grid-template-columns: repeat(2, minmax(0, 1fr));
  }

  .upgrade-card:last-child {
    grid-column: 1 / -1;
    width: calc(50% - 8px);
    justify-self: center;
  }
}

@media (max-width: 620px) {
  .coin-shop {
    padding: 16px;
  }

  .shop-header h1 {
    font-size: 28px;
  }

  .balance-card {
    flex-wrap: wrap;
  }

  .balance-label {
    width: 100%;
    margin-right: 0;
  }

  .upgrades-section {
    padding: 14px;
  }

  .section-heading {
    align-items: flex-start;
    flex-direction: column;
    gap: 4px;
  }

  .upgrade-grid {
    grid-template-columns: 1fr;
  }

  .upgrade-card:last-child {
    grid-column: auto;
    width: 100%;
  }
}
</style>
