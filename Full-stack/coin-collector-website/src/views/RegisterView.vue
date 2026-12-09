<script setup>
import { ref } from "vue";
import { useRouter } from "vue-router";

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

  const response = await fetch("http://127.0.0.1:8000/auth/register", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({
      username: username.value,
      email: email.value,
      password: password.value,
    }),
  });

  const data = await response.json();
  console.log(data);

  if (response.ok) {
    router.push("/login");
  } else {
    fout.value = "Registreren is niet gelukt";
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