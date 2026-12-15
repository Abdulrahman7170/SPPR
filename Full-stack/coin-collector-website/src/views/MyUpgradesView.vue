<script setup>
import { ref } from 'vue'
import { selectCharacter } from '@/api'
import { useUpgradeStore } from '../stores/upgradeStore'

const { items, character, loading, error, refresh, reportError } = useUpgradeStore('collection')
const saving = ref('')
const selectionError = ref('')

async function choose(item) {
  if (saving.value || character.value === item.code) return
  saving.value = item.code
  selectionError.value = ''
  try {
    const player = await selectCharacter(item.code)
    character.value = player.selected_character
  } catch (e) {
    selectionError.value = reportError(e)
    if (e.status !== 401) await refresh()
  } finally {
    saving.value = ''
  }
}
</script>

<template>
  <main class="my-upgrades">
    <header class="page-header">
      <p class="eyebrow">Jouw verzameling</p>
      <h1>My Upgrades</h1>
      <p class="page-intro">
        Kies je personage voor het volgende potje. Activeer boosts bij
        <RouterLink to="/my-account">Mijn account</RouterLink> voordat je speelt.
      </p>
    </header>

    <p v-if="selectionError" class="mb-4 text-red-300" role="alert">{{ selectionError }}</p>
    <p v-if="loading" role="status">Voorraad ophalen…</p>
    <p v-else-if="error" class="text-red-300" role="alert">
      {{ error }}
      <button class="cursor-pointer underline" type="button" @click="refresh">Opnieuw laden</button>
    </p>
    <section v-else class="upgrades-panel" aria-labelledby="upgrades-title">
      <div class="section-heading">
        <h2 id="upgrades-title">Je personages en boosts</h2>
        <RouterLink to="/coin-shop">Naar de Coin Shop</RouterLink>
      </div>
      <div class="upgrade-grid">
        <article
          v-for="item in items"
          :key="item.code"
          class="upgrade-card"
          :class="{
            'upgrade-card--inactive': item.category === 'character' && item.code !== character,
          }"
        >
          <div class="image-wrap">
            <img v-if="item.image" :src="item.image" alt="" />
            <i v-else class="fa-solid" :class="item.icon" aria-hidden="true"></i>
            <span class="status-badge">{{ item.consumable ? 'Per potje' : 'Blijvend' }}</span>
          </div>

          <div class="upgrade-content">
            <div class="upgrade-heading">
              <h3>{{ item.name }}</h3>
              <span v-if="item.effect?.duration_seconds" class="duration-badge">
                {{ item.effect.duration_seconds }} sec.
              </span>
            </div>

            <p class="description">{{ item.description }}</p>

            <div v-if="item.category === 'character'" class="mt-auto">
              <button
                type="button"
                class="toggle-button"
                :class="{ 'toggle-button--activate': item.code !== character }"
                :disabled="!!saving || item.code === character"
                :aria-pressed="item.code === character"
                @click="choose(item)"
              >
                {{
                  saving === item.code
                    ? 'Opslaan…'
                    : item.code === character
                      ? 'Gekozen'
                      : 'Kies dit personage'
                }}
              </button>
            </div>
            <div v-else class="upgrade-details">
              <span>Op voorraad</span>
              <strong>{{ item.quantity }}</strong>
            </div>
          </div>
        </article>
      </div>
    </section>
  </main>
</template>

<style scoped>
.my-upgrades {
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

.page-header {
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

.page-header h1 {
  margin: 0;
  color: #fff;
  font-size: 38px;
  line-height: 1.2;
  text-shadow: 0 0 15px #7c3aed;
}

.page-intro {
  margin: 8px 0 0;
  color: #b9adca;
}

a {
  color: #ddd6fe;
  text-decoration: underline;
}

.upgrades-panel {
  width: 100%;
  box-sizing: border-box;
  border: 1px solid #3b1d8a;
  border-radius: 16px;
  background: linear-gradient(145deg, #1f1340, #120b26);
  box-shadow: 0 0 12px #2a1359;
  padding: 20px;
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
    box-shadow 180ms ease,
    opacity 180ms ease;
}

.upgrade-card:hover {
  transform: translateY(-4px);
  border-color: #a855f7;
  box-shadow: 0 10px 24px rgba(124, 58, 237, 0.18);
}

.upgrade-card--inactive {
  border-top-color: #5e5669;
  opacity: 0.78;
}

.image-wrap {
  display: grid;
  place-items: center;
  position: relative;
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

.status-badge {
  position: absolute;
  top: 10px;
  right: 10px;
  padding: 5px 9px;
  border: 1px solid #6d28d9;
  border-radius: 999px;
  background: rgba(15, 10, 28, 0.88);
  color: #ddd6fe;
  font-size: 0.78rem;
  font-weight: 700;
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

.duration-badge {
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

.toggle-button {
  width: 100%;
  margin-top: 14px;
  padding: 11px 16px;
  cursor: pointer;
  border: 1px solid #6d28d9;
  border-radius: 10px;
  background: #24143f;
  color: #ddd6fe;
  font: inherit;
  font-weight: 700;
  transition:
    transform 180ms ease,
    box-shadow 180ms ease,
    background 180ms ease;
}

.toggle-button--activate {
  border: 0;
  background: linear-gradient(90deg, #7c3aed, #a855f7);
  box-shadow: 0 0 10px #5b21b6;
  color: #fff;
}

.toggle-button:disabled {
  cursor: default;
}

.toggle-button:hover:not(:disabled) {
  transform: translateY(-2px);
  box-shadow: 0 0 20px #a855f7;
}

.toggle-button:focus-visible {
  outline: 3px solid #ddd6fe;
  outline-offset: 3px;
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
  .my-upgrades {
    padding: 16px;
  }

  .page-header h1 {
    font-size: 28px;
  }

  .upgrades-panel {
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
