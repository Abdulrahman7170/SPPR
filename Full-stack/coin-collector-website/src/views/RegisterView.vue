<script setup>
import { ref } from "vue";
import { useRouter } from "vue-router";
import * as api from "@/api";

const router = useRouter();

const username = ref("");
const email = ref("");
const password = ref("");
const passwordConfirmation = ref("");
const fout = ref("");

async function registreren() {
  if (password.value != passwordConfirmation.value) {
    fout.value = "Wachtwoorden zijn niet hetzelfde";
    return;
  }

  try {
    await api.register(username.value, email.value, password.value);
    router.push("/my-account"); // na registreren ben je meteen ingelogd
  } catch (e) {
    fout.value = e.message;
  }
}
</script>

<template>
  <main>
    <h1>Registreren</h1>

    <form @submit.prevent="registreren">
      <label for="username">Gebruikersnaam</label>
      <input id="username" name="username" type="text" v-model="username" />

      <label for="email">E-mailadres</label>
      <input id="email" name="email" type="email" v-model="email" />

      <label for="password">Wachtwoord</label>
      <input id="password" name="password" type="password" v-model="password" />

      <label for="password-confirmation">Wachtwoord bevestigen</label>
      <input
        id="password-confirmation"
        name="password-confirmation"
        type="password"
        v-model="passwordConfirmation"/>

      <p class="slecht">{{ fout }}</p>

      <p>Al een account? <RouterLink to="/login">Inloggen</RouterLink></p>

      <button type="submit">Registreren</button>
    </form>
  </main>
</template>