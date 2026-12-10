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
  <div class="mx-auto max-w-[1000px] p-5 max-[600px]:p-3">
    <nav
      v-if="menuTonen"
      class="mb-[30px] flex flex-wrap justify-center gap-[10px] rounded-2xl border border-[#3b1d8a] bg-[#130c24] p-3 shadow-[0_0_20px_#2a1359]"
    >
      <RouterLink
        v-if="ingelogd"
        to="/dashboard"
        class="rounded-[10px] px-4 py-2 text-[#b9a8e0] no-underline transition duration-300 hover:bg-[#2a1359] hover:text-white"
        active-class="bg-gradient-to-r from-[#7c3aed] to-[#a855f7] text-white shadow-[0_0_12px_#7c3aed]"
      >Dashboard</RouterLink>
      <RouterLink
        v-if="ingelogd"
        to="/coin-shop"
        class="rounded-[10px] px-4 py-2 text-[#b9a8e0] no-underline transition duration-300 hover:bg-[#2a1359] hover:text-white"
        active-class="bg-gradient-to-r from-[#7c3aed] to-[#a855f7] text-white shadow-[0_0_12px_#7c3aed]"
      >Coin Shop</RouterLink>
      <RouterLink
        v-if="ingelogd"
        to="/my-account"
        class="rounded-[10px] px-4 py-2 text-[#b9a8e0] no-underline transition duration-300 hover:bg-[#2a1359] hover:text-white"
        active-class="bg-gradient-to-r from-[#7c3aed] to-[#a855f7] text-white shadow-[0_0_12px_#7c3aed]"
      >My account</RouterLink>
      <RouterLink
        v-if="ingelogd"
        to="/my-upgrades"
        class="rounded-[10px] px-4 py-2 text-[#b9a8e0] no-underline transition duration-300 hover:bg-[#2a1359] hover:text-white"
        active-class="bg-gradient-to-r from-[#7c3aed] to-[#a855f7] text-white shadow-[0_0_12px_#7c3aed]"
      >My upgrades</RouterLink>
      <RouterLink
        v-if="!ingelogd"
        to="/login"
        class="rounded-[10px] px-4 py-2 text-[#b9a8e0] no-underline transition duration-300 hover:bg-[#2a1359] hover:text-white"
        active-class="bg-gradient-to-r from-[#7c3aed] to-[#a855f7] text-white shadow-[0_0_12px_#7c3aed]"
      >Inloggen</RouterLink>
      <RouterLink
        v-if="!ingelogd"
        to="/register"
        class="rounded-[10px] px-4 py-2 text-[#b9a8e0] no-underline transition duration-300 hover:bg-[#2a1359] hover:text-white"
        active-class="bg-gradient-to-r from-[#7c3aed] to-[#a855f7] text-white shadow-[0_0_12px_#7c3aed]"
      >Registreren</RouterLink>
      <a
        v-if="ingelogd"
        href="#"
        class="rounded-[10px] px-4 py-2 text-[#b9a8e0] no-underline transition duration-300 hover:bg-[#2a1359] hover:text-white"
        @click.prevent="uitloggen"
      >Uitloggen</a>
    </nav>
    <RouterView />
  </div>
</template>