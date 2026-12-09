<script setup>
import { useRouter } from 'vue-router'
import { isLoggedIn, logout, player } from './stores/authStore'

const router = useRouter()

async function doLogout() {
  await logout()
  router.push('/login')
}
</script>

<template>
  <div class="app">
    <header>
      <nav aria-label="Hoofdnavigatie">
        <RouterLink to="/dashboard">Dashboard</RouterLink>
        <RouterLink to="/coin-shop">Coin Shop</RouterLink>
        <template v-if="isLoggedIn">
          <RouterLink to="/my-upgrades">My Upgrades</RouterLink>
          <RouterLink to="/my-account">My Account</RouterLink>
          <span class="nav-user">{{ player.username }} · {{ player.coins }} coins</span>
          <button type="button" class="link-button" @click="doLogout">Uitloggen</button>
        </template>
        <template v-else>
          <RouterLink to="/login">Login</RouterLink>
          <RouterLink to="/register">Register</RouterLink>
        </template>
      </nav>
    </header>

    <RouterView />
  </div>
</template>

<style>
body {
  margin: 0;
  color: #222;
  font-family: Arial, sans-serif;
  line-height: 1.5;
}

.app {
  margin: 0 auto;
  max-width: 960px;
  padding: 1rem;
}

nav {
  display: flex;
  flex-wrap: wrap;
  gap: 1rem;
  margin-bottom: 2rem;
}

nav a {
  color: #174ea6;
}

nav a.router-link-active {
  font-weight: bold;
}

section {
  margin-bottom: 1.5rem;
}

article {
  margin-top: 1rem;
}

label,
input {
  display: block;
  margin-bottom: 0.5rem;
}

input {
  max-width: 100%;
}

button {
  margin-top: 0.5rem;
}

.nav-user {
  margin-left: auto;
  color: #555;
}

.link-button {
  margin: 0;
  padding: 0;
  border: 0;
  background: none;
  color: #174ea6;
  text-decoration: underline;
  cursor: pointer;
  font: inherit;
}

.card img {
  max-width: 200px;
  height: auto;
}

.error {
  color: #b00020;
}

.success {
  color: #1b7a2b;
}

.hint {
  color: #666;
  font-size: 0.9rem;
}

.big {
  font-size: 1.8rem;
  font-weight: bold;
  margin: 0;
}

.code {
  font-family: monospace;
  font-size: 1.4rem;
  letter-spacing: 0.2rem;
}

table {
  border-collapse: collapse;
  width: 100%;
}

th,
td {
  border-bottom: 1px solid #ddd;
  padding: 0.3rem 0.5rem;
  text-align: left;
}

.bar-row {
  display: flex;
  align-items: center;
  gap: 0.5rem;
  margin-bottom: 0.3rem;
}

.bar-label {
  width: 8rem;
  overflow: hidden;
  text-overflow: ellipsis;
}

.bar {
  height: 1rem;
  min-width: 2px;
  background: #f2b705;
}

.bar-row .bar {
  flex: 0 1 auto;
  max-width: calc(100% - 13rem);
}
</style>
