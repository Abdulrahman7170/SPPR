<script setup>
import { onMounted, ref } from 'vue'
import { getMe, updateMe } from '@/api'

const player = ref(null)
const loading = ref(true)
const error = ref(null)
const editing = ref(false)
const newUsername = ref('')
const saving = ref(false)
const updateError = ref('')

async function startEditing() {
  newUsername.value = player.value.username
  updateError.value = ''
  editing.value = true
}

function cancelEditing() {
  editing.value = false
  updateError.value = ''
}

async function saveUsername() {
  saving.value = true
  updateError.value = ''

  try 
  {
    player.value = await updateMe({ username: newUsername.value })
    editing.value = false
  } 
  catch (e) 
  {
    updateError.value = e.message
  } 
  finally 
  {
    saving.value = false
  }
}

onMounted(async () => {
  try 
  {
    player.value = await getMe()
  } 
  catch (e) {
    console.error('Fout bij ophalen account:', e)
    error.value = e.message
  } 
  finally 
  {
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
        v-if="!loading && !error"
        type="button"
        class="ml-2 inline-grid cursor-pointer place-items-center border-0 bg-transparent text-[#c084fc] transition hover:text-white"
        aria-label="Gebruikersnaam wijzigen"
        @click="startEditing"
      >
        <i class="fa-solid fa-pen" aria-hidden="true"></i>
      </button>
    </h2>
    <p v-if="loading">Laden...</p>
    <p v-else-if="error">Er ging iets mis: {{ error }}</p>
    <form v-else-if="editing" class="mt-3 flex flex-col gap-2" @submit.prevent="saveUsername">
      <input
        v-model="newUsername"
        type="text"
        minlength="3"
        maxlength="32"
        pattern="[A-Za-z0-9_.-]+"
        class="w-full rounded-lg border border-[#3b1d8a] bg-[#0a0612] px-3 py-2 text-center text-white outline-none focus:border-[#a855f7]"
      />
      <p v-if="updateError" class="m-0 text-sm font-bold text-red-400">{{ updateError }}</p>
      <div class="flex justify-center gap-2">
        <button type="submit" class="cursor-pointer rounded-lg border-0 bg-[#7c3aed] px-3 py-2 text-sm font-bold text-white" :disabled="saving">
          {{ saving ? 'Opslaan...' : 'Opslaan' }}
        </button>
        <button type="button" class="cursor-pointer rounded-lg border border-[#3b1d8a] bg-transparent px-3 py-2 text-sm text-[#c084fc]" @click="cancelEditing">
          Annuleren
        </button>
      </div>
    </form>
    <p v-else class="mt-2 text-2xl font-bold text-white">{{ player.username }}</p>
  </section>
</template>