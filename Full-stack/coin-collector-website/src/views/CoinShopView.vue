<script setup>
import { ref } from 'vue'
import { buyUpgrade } from '@/api'
import { useUpgradeStore } from '../stores/upgradeStore'

const { items, coins, loading, error, refresh, reportError } = useUpgradeStore('shop')
const buying = ref('')
const message = ref('')
const failed = ref(false)

function buyLabel(item) {
  // Geef de knoptekst op basis van de huidige aankoopstatus.
  if (buying.value === item.code) return 'Bezig met kopen…'
  if (item.quantity >= item.max_quantity) return item.consumable ? 'Voorraad vol' : 'In bezit'
  if (coins.value < item.price) return 'Te weinig coins'
  return item.category === 'character' ? 'Koop personage' : 'Koop één stuk'
}

async function buy(item) {
  // Stop wanneer er al een aankoop loopt of wanneer de upgrade niet beschikbaar is.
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
    // Werk het saldo en de voorraad bij met het antwoord van de server.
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
  <!-- Hoofdweergave van de Coin Shop en het huidige saldo. -->
  <main
    class="box-border w-full min-h-full p-[25px] text-center text-[#f8fafc] border border-[#3b1d8a] rounded-[20px] bg-[#0f0a1c] shadow-[0_0_30px_#1f0f45] max-[620px]:p-4"
  >
    <header class="mb-[22px]">
      <p class="m-0 mb-[6px] text-[#c084fc] text-[0.78rem] font-bold tracking-[0.14em] uppercase">
        Upgrade jouw speler
      </p>
      <h1
        class="m-0 text-white text-[38px] leading-[1.2] [text-shadow:0_0_15px_#7c3aed] max-[620px]:text-[28px]"
      >
        Coin Shop
      </h1>
      <p class="mt-2 mx-0 mb-0 text-[#b9adca]">
        Kies je personage bij
        <RouterLink class="text-[#ddd6fe] underline" to="/my-upgrades">My Upgrades</RouterLink>.
        Vink je boosts aan bij
        <RouterLink class="text-[#ddd6fe] underline" to="/my-account">Mijn account</RouterLink>
        voordat je speelt.
      </p>
    </header>

    <!-- Toon het aantal beschikbare coins voordat de upgrades worden geladen. -->
    <section
      class="box-border flex items-baseline justify-center gap-2 w-[min(100%,430px)] min-h-[78px] mt-0 mx-auto mb-[18px] py-4 px-5 border border-[#3b1d8a] rounded-[16px] bg-[linear-gradient(145deg,#1f1340,#120b26)] shadow-[0_0_12px_#2a1359] text-[#b9adca] max-[620px]:flex-wrap"
      aria-label="Huidig aantal coins"
    >
      <span class="mr-auto text-[#c084fc] text-base font-bold max-[620px]:w-full max-[620px]:mr-0">
        Huidig aantal coins
      </span>
      <strong class="text-white text-[2rem] leading-none">
        {{ loading || error ? '…' : coins }}
      </strong>
      <span>coins</span>
    </section>

    <p
      v-if="message"
      class="box-border w-[min(100%,760px)] mt-0 mx-auto mb-[18px] py-3 px-4 border border-solid rounded-[12px] font-bold"
      :class="
        failed
          ? 'border-[#a84464] bg-[rgba(190,24,93,0.13)] text-[#fecdd3]'
          : 'border-[#6d28d9] bg-[rgba(124,58,237,0.16)] text-[#ddd6fe]'
      "
      role="status"
    >
      {{ message }}
    </p>

    <p v-if="loading" role="status">Shop ophalen…</p>
    <p
      v-else-if="error"
      class="box-border w-[min(100%,760px)] mt-0 mx-auto mb-[18px] py-3 px-4 border border-solid border-[#a84464] rounded-[12px] bg-[rgba(190,24,93,0.13)] text-[#fecdd3] font-bold"
      role="alert"
    >
      {{ error }}
      <button class="cursor-pointer underline" type="button" @click="refresh">Opnieuw laden</button>
    </p>
    <!-- De upgradekaarten worden pas weergegeven nadat de shopstatus is verwerkt. -->
    <section
      v-else
      class="box-border w-full p-5 border border-[#3b1d8a] rounded-[16px] bg-[linear-gradient(145deg,#1f1340,#120b26)] shadow-[0_0_12px_#2a1359] max-[620px]:p-[14px]"
      aria-labelledby="upgrades-title"
    >
      <div
        class="flex items-baseline justify-between gap-4 mb-[18px] text-left max-[620px]:items-start max-[620px]:flex-col max-[620px]:gap-1"
      >
        <h2 id="upgrades-title" class="m-0 text-[#c084fc] text-[1.35rem]">Beschikbare upgrades</h2>
        <p class="m-0 text-[#8f829f] text-[0.9rem]">
          Elke gekozen boost kost één exemplaar per potje.
        </p>
      </div>
      <p v-if="!items.length">Er zijn nog geen upgrades te koop.</p>
      <div class="grid grid-cols-3 gap-4 max-[900px]:grid-cols-2 max-[620px]:grid-cols-1">
        <!-- Elke kaart toont een upgrade, de prijs en de beschikbare voorraad. -->
        <article
          v-for="item in items"
          :key="item.code"
          class="flex min-w-0 overflow-hidden flex-col border border-[#2e1a5c] border-t-4 border-t-[#a855f7] rounded-[14px] bg-[#0c0818] text-left transition-[transform,border-color,box-shadow] duration-[180ms] ease-in-out hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_10px_24px_rgba(124,58,237,0.18)] max-[900px]:[&:last-child:nth-child(odd)]:col-span-2 max-[900px]:[&:last-child:nth-child(odd)]:w-[calc(50%_-_8px)] max-[900px]:[&:last-child:nth-child(odd)]:justify-self-center max-[620px]:[&:last-child:nth-child(odd)]:col-auto max-[620px]:[&:last-child:nth-child(odd)]:w-full"
        >
          <div
            class="grid place-items-center aspect-[16/10] overflow-hidden bg-[radial-gradient(circle,#482490,#17102d)] text-[#ead7ff] text-[4rem]"
            aria-hidden="true"
          >
            <img
              v-if="item.image"
              class="w-full h-full block object-cover"
              :src="item.image"
              alt=""
            />
            <i v-else class="fa-solid" :class="item.icon"></i>
          </div>
          <div class="flex flex-1 flex-col p-4">
            <div class="flex items-center justify-between gap-[10px]">
              <h3 class="m-0 text-white text-[1.25rem] [overflow-wrap:anywhere]">
                {{ item.name }}
              </h3>
              <span
                class="shrink-0 py-[5px] px-[9px] border border-[#5b21b6] rounded-full bg-[rgba(124,58,237,0.16)] text-[#ddd6fe] text-[0.78rem] font-bold"
              >
                {{ item.consumable ? 'Voorraad ' + item.quantity : 'Blijvend' }}
              </span>
            </div>

            <p class="min-h-[3em] mt-[14px] mb-[18px] mx-0 text-[#b9adca] leading-[1.5]">
              {{ item.description }}
            </p>

            <div
              class="flex items-center justify-between gap-3 mt-auto py-3 px-3 rounded-[10px] bg-[#150d2b] text-[#b9adca] text-[0.9rem]"
            >
              <span>Prijs per stuk</span>
              <strong class="text-white text-right">{{ item.price }} coins</strong>
            </div>

            <button
              type="button"
              class="w-full mt-[14px] py-[11px] px-4 cursor-pointer border-0 rounded-[10px] bg-[linear-gradient(90deg,#7c3aed,#a855f7)] shadow-[0_0_10px_#5b21b6] text-white font-inherit font-bold transition-[transform,box-shadow,filter] duration-[180ms] ease-in-out hover:not-disabled:-translate-y-0.5 hover:not-disabled:shadow-[0_0_20px_#a855f7] hover:not-disabled:brightness-[1.08] focus-visible:outline-3 focus-visible:outline-[#ddd6fe] focus-visible:outline-offset-3 disabled:cursor-not-allowed disabled:bg-[#312e3d] disabled:shadow-none disabled:text-[#91899d]"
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
