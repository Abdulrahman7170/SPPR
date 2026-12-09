<script setup>
import { ref } from 'vue'
import { useRoute, useRouter } from 'vue-router'
import { login } from '../stores/authStore'

const route = useRoute()
const router = useRouter()

const username = ref('')
const password = ref('')
const error = ref('')
const busy = ref(false)

async function submit() {
  error.value = ''
  busy.value = true
  try {
    await login(username.value, password.value)
    // Terug naar de pagina waar je heen wilde, anders naar het dashboard.
    router.push(route.query.redirect || '/dashboard')
  } catch (err) {
    error.value = err.message
  } finally {
    busy.value = false
  }
}
</script>

<template>
  <main>
    <h1>Inloggen</h1>

    <form @submit.prevent="submit">
      <label for="username">Gebruikersnaam of e-mailadres</label>
      <input id="username" v-model="username" name="username" type="text" autocomplete="username" required />

      <label for="password">Wachtwoord</label>
      <input id="password" v-model="password" name="password" type="password" autocomplete="current-password" required />

      <p v-if="error" class="error">{{ error }}</p>

      <button type="submit" :disabled="busy">{{ busy ? 'Bezig...' : 'Inloggen' }}</button>
    </form>

    <p>Nog geen account? <RouterLink to="/register">Registreer hier</RouterLink>.</p>
  </main>
</template>
