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
      class="navigation-bar"
      aria-label="Hoofdnavigatie"
    >
      <RouterLink
        v-if="ingelogd"
        to="/dashboard"
        class="navigation-link"
        active-class="navigation-link--active"
      >Dashboard</RouterLink>
      <RouterLink
        v-if="ingelogd"
        to="/coin-shop"
        class="navigation-link"
        active-class="navigation-link--active"
      >Coin Shop</RouterLink>
      <RouterLink
        v-if="ingelogd"
        to="/my-upgrades"
        class="navigation-link"
        active-class="navigation-link--active"
      >My Upgrades</RouterLink>
      <RouterLink
        v-if="ingelogd"
        to="/my-account"
        class="navigation-link"
        active-class="navigation-link--active"
      >My Account</RouterLink>
      <RouterLink
        v-if="!ingelogd"
        to="/login"
        class="navigation-link"
        active-class="navigation-link--active"
      >Inloggen</RouterLink>
      <RouterLink
        v-if="!ingelogd"
        to="/register"
        class="navigation-link"
        active-class="navigation-link--active"
      >Registreren</RouterLink>
      <a
        v-if="ingelogd"
        href="#"
        class="navigation-link navigation-link--logout"
        @click.prevent="uitloggen"
      >Uitloggen</a>
    </nav>
    <RouterView />
  </div>
</template>

<style scoped>
.navigation-bar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  justify-content: center;
  gap: 10px;
  margin-bottom: 30px;
  padding: 12px;
  border: 1px solid #3b1d8a;
  border-radius: 16px;
  background: #130c24;
  box-shadow: 0 0 20px #2a1359;
}

.navigation-link {
  display: inline-flex;
  min-height: 40px;
  align-items: center;
  justify-content: center;
  padding: 8px 16px;
  border: 1px solid transparent;
  border-radius: 10px;
  color: #b9a8e0;
  font-weight: 600;
  text-decoration: none;
  transition:
    color 180ms ease,
    background-color 180ms ease,
    border-color 180ms ease,
    box-shadow 180ms ease,
    transform 180ms ease;
}

.navigation-link:hover {
  transform: translateY(-2px);
  border-color: #5b21b6;
  background: #2a1359;
  color: #fff;
  box-shadow: 0 0 12px rgba(124, 58, 237, 0.45);
}

.navigation-link:focus-visible {
  outline: 3px solid #ddd6fe;
  outline-offset: 2px;
}

.navigation-link--active {
  border-color: #a855f7;
  background: linear-gradient(90deg, #7c3aed, #a855f7);
  box-shadow: 0 0 12px #7c3aed;
  color: #fff;
}

.navigation-link--logout {
  margin-left: 4px;
  border-color: #52204b;
  color: #f1b6d9;
}

.navigation-link--logout:hover {
  border-color: #a84464;
  background: #4a1736;
  box-shadow: 0 0 12px rgba(168, 68, 100, 0.45);
  color: #fff;
}

@media (max-width: 620px) {
  .navigation-bar {
    gap: 8px;
    padding: 10px;
  }

  .navigation-link {
    flex: 1 1 calc(50% - 8px);
    padding-inline: 10px;
  }

  .navigation-link--logout {
    margin-left: 0;
  }
}
</style>