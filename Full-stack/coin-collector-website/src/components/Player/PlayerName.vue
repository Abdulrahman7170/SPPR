<script setup>
import { nextTick, onMounted, ref } from 'vue'
import { getMe, updateMe } from '@/api'

const player = ref(null)
const loading = ref(true)
const error = ref(null)
const editing = ref(false)
const newUsername = ref('')
const saving = ref(false)
const updateError = ref('')
const saved = ref(false)
const usernameInput = ref(null)
const editButton = ref(null)

async function startEditing() {
  newUsername.value = player.value.username
  updateError.value = ''
  saved.value = false
  editing.value = true
  await nextTick()
  usernameInput.value?.select()
}

async function finishEditing() {
  editing.value = false
  await nextTick()
  editButton.value?.focus()
}

async function saveUsername() {
  if (saving.value) return
  const username = newUsername.value.trim()
  if (username === player.value.username) return finishEditing()
  if (!/^[A-Za-z0-9_.-]{3,32}$/.test(username)) {
    updateError.value = 'Vul een geldige gebruikersnaam in volgens de regels hierboven.'
    usernameInput.value?.focus()
    return
  }

  updateError.value = ''
  saving.value = true

  try {
    const updated = await updateMe({ username })
    if (updated?.username !== username) {
      updateError.value = 'Je naam is niet opgeslagen. Probeer het later opnieuw.'
      return
    }
    player.value = updated
    saved.value = true
    await finishEditing()
  } catch (e) {
    updateError.value = e.status === 401 ? 'Je sessie is verlopen. Log opnieuw in.' : e.message
  } finally {
    saving.value = false
  }
}

onMounted(async () => {
  try {
    player.value = await getMe()
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
})
</script>

<template>
  <section class="m-2 inline-block min-h-[90px] w-[44%] align-top rounded-2xl border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[18px] shadow-[0_0_12px_#2a1359] transition duration-300 hover:-translate-y-1 hover:border-[#a855f7] hover:shadow-[0_0_25px_#7c3aed] max-[600px]:w-[90%]">
    <h2 class="mt-0 text-xl text-[#c084fc]">
      <i class="las la-user mr-2" aria-hidden="true"></i>
      Spelersnaam
      <button
        v-if="player && !editing"
        ref="editButton"
        type="button"
        class="ml-2 inline-flex cursor-pointer items-center gap-1.5 rounded-lg border border-[#7543b8] px-2.5 py-1.5 align-middle text-sm text-[#e2c6ff] transition hover:bg-[#3b1d8a] focus-visible:outline-2"
        aria-label="Gebruikersnaam wijzigen"
        @click="startEditing"
      >
        <i class="fa-solid fa-pen" aria-hidden="true"></i> Wijzigen
      </button>
    </h2>
    <p v-if="loading">Laden...</p>
    <p v-else-if="error" role="alert">{{ error }}</p>
    <form
      v-else-if="editing"
      class="mt-3 flex flex-col gap-2"
      novalidate
      @submit.prevent="saveUsername"
      @keydown.esc="!saving && finishEditing()"
    >
      <input
        ref="usernameInput"
        v-model="newUsername"
        type="text"
        name="username"
        aria-label="Nieuwe gebruikersnaam"
        aria-describedby="username-help"
        :aria-invalid="!!updateError"
        :disabled="saving"
        autocapitalize="none"
        :spellcheck="false"
        required
        maxlength="32"
        class="w-full rounded-lg border border-[#3b1d8a] bg-[#0a0612] px-3 py-2 text-center text-white outline-none focus:border-[#a855f7]"
        @input="updateError = ''"
      />
      <p id="username-help" class="text-sm text-[#cbb9ee]">
        Gebruik 3 tot 32 tekens. Letters (a-z), cijfers, punten, streepjes en underscores zijn toegestaan.
      </p>
      <p v-if="updateError" role="alert" class="text-sm font-bold text-red-300">{{ updateError }}</p>
      <div class="flex flex-wrap justify-center gap-2">
        <button type="submit" class="cursor-pointer rounded-lg bg-[#7c3aed] px-3 py-2 text-sm font-bold text-white hover:bg-[#6d28d9] disabled:opacity-60" :disabled="saving">
          {{ saving ? 'Opslaan…' : 'Opslaan' }}
        </button>
        <button type="button" class="cursor-pointer rounded-lg border border-[#7543b8] px-3 py-2 text-sm text-[#e2c6ff] hover:bg-[#3b1d8a] disabled:opacity-60" :disabled="saving" @click="finishEditing">
          Annuleren
        </button>
      </div>
    </form>
    <p v-else class="mt-2 break-all text-2xl font-bold text-white">{{ player.username }}</p>
    <p v-if="saved" role="status" class="mt-1 text-sm text-emerald-300">Gebruikersnaam opgeslagen.</p>
  </section>
</template>
