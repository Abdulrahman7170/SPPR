<script setup>
import { ref, watch, computed } from "vue";
import { RouterLink, RouterView, useRoute, useRouter } from "vue-router";

const route = useRoute();
const router = useRouter();

// Checkt of de token er nog is
const ingelogd = ref(localStorage.getItem("token") != null);

// menu verbergen op de login en register pagina
const menuTonen = computed(() => {
  return route.path != "/login" && route.path != "/register";
});

watch(
  () => route.path,
  () => {
    ingelogd.value = localStorage.getItem("token") != null;
  }
);

async function uitloggen() {
  const token = localStorage.getItem("token");

  // API aangeven dat de token weg moet
  await fetch("http://127.0.0.1:8000/auth/logout", {
    method: "POST",
    headers: { Authorization: "Bearer " + token },
  });

  // token weghalen
  localStorage.removeItem("token");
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