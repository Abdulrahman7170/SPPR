<script setup>
import { ref, watch, computed } from "vue";
import { RouterLink, RouterView, useRoute, useRouter } from "vue-router";
import * as api from "@/api";

const route = useRoute();
const router = useRouter();

// Checkt of de token er nog is
const ingelogd = ref(api.getToken() != null);

// menu verbergen op de login en register pagina
const menuTonen = computed(() => {
  return route.path != "/login" && route.path != "/register";
});

watch(
  () => route.path,
  () => {
    ingelogd.value = api.getToken() != null;
  }
);

async function uitloggen() {
  // API aangeven dat de token weg moet en token weghalen
  await api.logout();
  ingelogd.value = false;
  router.push("/login");
}
</script>

<template>
  <div class="app">
    <nav v-if="menuTonen">
      <RouterLink v-if="ingelogd" to="/dashboard">Dashboard</RouterLink>
      <RouterLink v-if="ingelogd" to="/coin-shop">Coin Shop</RouterLink>
      <RouterLink v-if="ingelogd" to="/my-account">My account</RouterLink>
      <RouterLink v-if="ingelogd" to="/my-upgrades">My upgrades</RouterLink>
      <RouterLink v-if="!ingelogd" to="/login">Inloggen</RouterLink>
      <RouterLink v-if="!ingelogd" to="/register">Registreren</RouterLink>
      <a v-if="ingelogd" href="#" @click.prevent="uitloggen">Uitloggen</a>
    </nav>
    <RouterView />
  </div>
</template>