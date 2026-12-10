<script setup>
import { ref } from "vue";
import { useRouter } from "vue-router";
import * as api from "@/api";

const router = useRouter();

const username = ref("");
const password = ref("");
const fout = ref("");

async function inloggen() {
  try {
    await api.login(username.value, password.value);
    router.push("/my-account");
  } catch (e) {
    fout.value = e.message;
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