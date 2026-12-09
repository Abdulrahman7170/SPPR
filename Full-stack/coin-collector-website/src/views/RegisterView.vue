<script setup>
import { ref } from 'vue'
import { useRouter } from 'vue-router'
import { register } from '../stores/authStore'

const router = useRouter()

const username = ref('')
const email = ref('')
const password = ref('')
const passwordConfirmation = ref('')
const error = ref('')
const busy = ref(false)

async function submit() {
  error.value = ''

  // Eerst zelf controleren, dan hoeft de speler niet op de API te wachten.
  if (!/^[A-Za-z0-9_.-]{3,32}$/.test(username.value)) {
    error.value = 'Gebruikersnaam: 3 tot 32 tekens, alleen letters, cijfers, _ . of -'
    return
  }
  if (password.value.length < 6) {
    error.value = 'Wachtwoord moet minstens 6 tekens zijn.'
    return
  }
  if (password.value !== passwordConfirmation.value) {
    error.value = 'De wachtwoorden zijn niet hetzelfde.'
    return
  }

  busy.value = true
  try {
    // Na registreren ben je meteen ingelogd.
    await register(username.value, email.value, password.value)
    router.push('/dashboard')
  } catch (err) {
    error.value = err.message
  } finally {
    busy.value = false
  }
}
</script>

<template>
  <main>
    <h1>Registreren</h1>

    <form @submit.prevent="submit">
      <label for="username">Gebruikersnaam</label>
      <input id="username" v-model="username" name="username" type="text" autocomplete="username" required />

      <label for="email">E-mailadres</label>
      <input id="email" v-model="email" name="email" type="email" autocomplete="email" required />

      <label for="password">Wachtwoord</label>
      <input id="password" v-model="password" name="password" type="password" autocomplete="new-password" required />

      <label for="password-confirmation">Wachtwoord bevestigen</label>
      <input
        id="password-confirmation"
        v-model="passwordConfirmation"
        name="password-confirmation"
        type="password"
        autocomplete="new-password"
        required
      />

      <p v-if="error" class="error">{{ error }}</p>

      <button type="submit" :disabled="busy">{{ busy ? 'Bezig...' : 'Registreren' }}</button>
    </form>

    <p>Al een account? <RouterLink to="/login">Log hier in</RouterLink>.</p>
  </main>
</template>
