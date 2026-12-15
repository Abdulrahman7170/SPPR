<script setup>
import { ref } from 'vue'
import { buyUpgrade } from '@/api'
import { useUpgradeStore } from '../stores/upgradeStore'

const { items, coins, loading, error, refresh, reportError } = useUpgradeStore('shop')
const buying = ref('')
const message = ref('')
const failed = ref(false)

function buyLabel(item) {
  if (buying.value === item.code) return 'Bezig met kopen…'
  if (item.quantity >= item.max_quantity) return item.consumable ? 'Voorraad vol' : 'In bezit'
  if (coins.value < item.price) return 'Te weinig coins'
  return item.category === 'character' ? 'Koop personage' : 'Koop één stuk'
}

async function buy(item) {
  if (
    buying.value ||
    loading.value ||
    item.quantity >= item.max_quantity ||
    coins.value < item.price
  ) {
    return
  }
  buying.value = item.code
  message.value = ''
  try {
    const receipt = await buyUpgrade(item.code)
    coins.value = receipt.coins_left
    item.quantity = receipt.quantity_owned
    message.value = receipt.upgrade.name + ' gekocht voor ' + receipt.coins_spent + ' coins.'
    failed.value = false
  } catch (e) {
    failed.value = true
    message.value = reportError(e)
    // Bij een onderbroken antwoord kan de aankoop al verwerkt zijn.
    if (e.status !== 401) await refresh()
  } finally {
    buying.value = ''
  }
}
</script>

<template>
  <main class="coin-shop">
    <header class="shop-header">
      <p class="eyebrow">Upgrade jouw speler</p>
      <h1>Coin Shop</h1>
      <p class="shop-intro">
        Kies je personage bij <RouterLink to="/my-upgrades">My Upgrades</RouterLink>. Vink je boosts
        aan bij <RouterLink to="/my-account">Mijn account</RouterLink> voordat je speelt.
      </p>
    </header>

    <section class="balance-card" aria-label="Huidig aantal coins">
      <span class="balance-label">Huidig aantal coins</span>
      <strong>{{ loading || error ? '…' : coins }}</strong>
      <span>coins</span>
    </section>

    <p
      v-if="message"
      class="purchase-message"
      :class="failed ? 'purchase-message--error' : 'purchase-message--success'"
      role="status"
    >
      {{ message }}
    </p>

    <p v-if="loading" role="status">Shop ophalen…</p>
    <p v-else-if="error" class="purchase-message purchase-message--error" role="alert">
      {{ error }}
      <button class="cursor-pointer underline" type="button" @click="refresh">Opnieuw laden</button>
    </p>
    <section v-else class="upgrades-section" aria-labelledby="upgrades-title">
      <div class="section-heading">
        <h2 id="upgrades-title">Beschikbare upgrades</h2>
        <p>Elke gekozen boost kost één exemplaar per potje.</p>
      </div>
      <p v-if="!items.length">Er zijn nog geen upgrades te koop.</p>
      <div class="upgrade-grid">
        <article v-for="item in items" :key="item.code" class="upgrade-card">
          <div class="image-wrap" aria-hidden="true">
            <img v-if="item.image" :src="item.image" alt="" />
            <i v-else class="fa-solid" :class="item.icon"></i>
          </div>
          <div class="upgrade-content">
            <div class="upgrade-heading">
              <h3>{{ item.name }}</h3>
              <span class="quantity-badge">
                {{ item.consumable ? 'Voorraad ' + item.quantity : 'Blijvend' }}
              </span>
            </div>

            <p class="description">{{ item.description }}</p>

            <div class="upgrade-details">
              <span>Prijs per stuk</span>
              <strong>{{ item.price }} coins</strong>
            </div>

            <button
              type="button"
              class="buy-button"
              :disabled="!!buying || item.quantity >= item.max_quantity || coins < item.price"
              @click="buy(item)"
            >
              {{ buyLabel(item) }}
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

.shop-intro a {
  color: #ddd6fe;
  text-decoration: underline;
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
  display: grid;
  place-items: center;
  aspect-ratio: 16 / 10;
  overflow: hidden;
  background: radial-gradient(circle, #482490, #17102d);
  color: #ead7ff;
  font-size: 4rem;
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
  overflow-wrap: anywhere;
}

.quantity-badge {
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

  .upgrade-card:last-child:nth-child(odd) {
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

  .upgrade-card:last-child:nth-child(odd) {
    grid-column: auto;
    width: 100%;
  }
}
</style>
