<script setup>
import { ref } from "vue";
import { useRouter } from "vue-router";

const router = useRouter();

const username = ref("");
const password = ref("");
const fout = ref("");

async function inloggen() {
  const response = await fetch("http://127.0.0.1:8000/auth/login", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({
      username: username.value,
      password: password.value,
    }),
  });

  const data = await response.json();
  console.log(data);

  if (response.ok) {
    localStorage.setItem("token", data.access_token);
    router.push("/my-account");
  } else {
    fout.value = "Gebruikersnaam of wachtwoord klopt niet";
  }
}
</script>

<template>
  <main>
    <h1>Inloggen</h1>

    <form @submit.prevent="inloggen">
      <label for="username">Gebruikersnaam</label>
      <input id="username" name="username" type="text" v-model="username" />

      <label for="password">Wachtwoord</label>
      <input id="password" name="password" type="password" v-model="password" />

      <p class="slecht">{{ fout }}</p>

      <p>Nog geen account? <RouterLink to="/register">Registreren</RouterLink></p>

      <button type="submit">Inloggen</button>

    </form>
  </main>
</template>