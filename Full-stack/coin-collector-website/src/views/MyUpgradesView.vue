<script setup>
import { ref } from 'vue'
import { selectCharacter } from '@/api'
import { useUpgradeStore } from '../stores/upgradeStore'

const { items, character, loading, error, refresh, reportError } = useUpgradeStore('collection')
const saving = ref('')
const selectionError = ref('')

async function choose(item) {
  // Voorkom een dubbele selectie en laat de huidige keuze ongemoeid.
  if (saving.value || character.value === item.code) return
  saving.value = item.code
  selectionError.value = ''
  try { 
    const player = await selectCharacter(item.code)
    character.value = player.selected_character
  } catch (e) {
    selectionError.value = reportError(e)
    // Vernieuw de voorraad alleen wanneer de sessie nog geldig is.
    if (e.status !== 401) await refresh()
  } finally {
    saving.value = ''
  }
}
</script>

<template>
  <!-- Hoofdweergave van de verzameling en de beschikbare personages. -->
  <main
    class="box-border w-full min-h-full p-[25px] text-center text-[#f8fafc] border border-[#3b1d8a] rounded-[20px] bg-[#0f0a1c] shadow-[0_0_30px_#1f0f45] max-[620px]:p-4"
  >
    <header class="mb-[22px]">
      <p class="m-0 mb-[6px] text-[#c084fc] text-[0.78rem] font-bold tracking-[0.14em] uppercase">
        Jouw verzameling
      </p>
      <h1
        class="m-0 text-white text-[38px] leading-[1.2] [text-shadow:0_0_15px_#7c3aed] max-[620px]:text-[28px]"
      >
        My Upgrades
      </h1>
      <p class="mt-2 mx-0 mb-0 text-[#b9adca]">
        Kies je personage voor het volgende potje. Activeer boosts bij
        <RouterLink class="text-[#ddd6fe] underline" to="/my-account">Mijn account</RouterLink>
        voordat je speelt.
      </p>
    </header>

    <p v-if="selectionError" class="mb-4 text-red-300" role="alert">{{ selectionError }}</p>
    <p v-if="loading" role="status">Voorraad ophalen…</p>
    <p v-else-if="error" class="text-red-300" role="alert">
      {{ error }}
      <button class="cursor-pointer underline" type="button" @click="refresh">Opnieuw laden</button>
    </p>
    <!-- De kaarten worden pas weergegeven nadat de voorraadstatus is verwerkt. -->
    <section
      v-else
      class="box-border w-full border border-[#3b1d8a] rounded-[16px] bg-[linear-gradient(145deg,#1f1340,#120b26)] shadow-[0_0_12px_#2a1359] p-5 max-[620px]:p-[14px]"
      aria-labelledby="upgrades-title"
    >
      <div
        class="flex items-baseline justify-between gap-4 mb-[18px] text-left max-[620px]:items-start max-[620px]:flex-col max-[620px]:gap-1"
      >
        <h2 id="upgrades-title" class="m-0 text-[#c084fc] text-[1.35rem]">
          Je personages en boosts
        </h2>
        <RouterLink class="text-[#ddd6fe] underline" to="/coin-shop">Naar de Coin Shop</RouterLink>
      </div>
      <div class="grid grid-cols-3 gap-4 max-[900px]:grid-cols-2 max-[620px]:grid-cols-1">
        <!-- Elke kaart toont een personage of een boost met de bijbehorende voorraad. -->
        <article
          v-for="item in items"
          :key="item.code"
          class="flex min-w-0 overflow-hidden flex-col border border-[#2e1a5c] border-t-4 border-t-[#a855f7] rounded-[14px] bg-[#0c0818] text-left transition-[transform,border-color,box-shadow,opacity] duration-[180ms] ease-in-out hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_10px_24px_rgba(124,58,237,0.18)] max-[900px]:[&:last-child:nth-child(odd)]:col-span-2 max-[900px]:[&:last-child:nth-child(odd)]:w-[calc(50%_-_8px)] max-[900px]:[&:last-child:nth-child(odd)]:justify-self-center max-[620px]:[&:last-child:nth-child(odd)]:col-auto max-[620px]:[&:last-child:nth-child(odd)]:w-full"
          :class="
            item.category === 'character' && item.code !== character
              ? 'border-t-[#5e5669] opacity-[0.78]'
              : ''
          "
        >
          <div
            class="grid place-items-center relative aspect-[16/10] overflow-hidden bg-[radial-gradient(circle,#482490,#17102d)] text-[#ead7ff] text-[4rem]"
          >
            <img
              v-if="item.image"
              class="w-full h-full block object-cover"
              :src="item.image"
              alt=""
            />
            <i v-else class="fa-solid" :class="item.icon" aria-hidden="true"></i>
            <span
              class="absolute top-[10px] right-[10px] py-[5px] px-[9px] border border-[#6d28d9] rounded-full bg-[rgba(15,10,28,0.88)] text-[#ddd6fe] text-[0.78rem] font-bold"
            >
              {{ item.consumable ? 'Per potje' : 'Blijvend' }}
            </span>
          </div>

          <div class="flex flex-1 flex-col p-4">
            <div class="flex items-center justify-between gap-[10px]">
              <h3 class="m-0 text-white text-[1.25rem] [overflow-wrap:anywhere]">
                {{ item.name }}
              </h3>
              <span
                v-if="item.effect?.duration_seconds"
                class="shrink-0 py-[5px] px-[9px] border border-[#5b21b6] rounded-full bg-[rgba(124,58,237,0.16)] text-[#ddd6fe] text-[0.78rem] font-bold"
              >
                {{ item.effect.duration_seconds }} sec.
              </span>
            </div>

            <p class="min-h-[3em] mt-[14px] mb-[18px] mx-0 text-[#b9adca] leading-[1.5]">
              {{ item.description }}
            </p>

            <div v-if="item.category === 'character'" class="mt-auto">
              <button
                type="button"
                class="w-full mt-[14px] py-[11px] px-4 cursor-pointer rounded-[10px] font-inherit font-bold transition-[transform,box-shadow,background] duration-[180ms] ease-in-out disabled:cursor-default hover:not-disabled:-translate-y-0.5 hover:not-disabled:shadow-[0_0_20px_#a855f7] focus-visible:outline-3 focus-visible:outline-[#ddd6fe] focus-visible:outline-offset-3"
                :class="
                  item.code !== character
                    ? 'border-0 bg-[linear-gradient(90deg,#7c3aed,#a855f7)] shadow-[0_0_10px_#5b21b6] text-white'
                    : 'border border-[#6d28d9] bg-[#24143f] text-[#ddd6fe]'
                "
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
            <div
              v-else
              class="flex items-center justify-between gap-3 mt-auto py-3 px-3 rounded-[10px] bg-[#150d2b] text-[#b9adca] text-[0.9rem]"
            >
              <span>Op voorraad</span>
              <strong class="text-white text-right">{{ item.quantity }}</strong>
            </div>
          </div>
        </article>
      </div>
    </section>
  </main>
</template>
