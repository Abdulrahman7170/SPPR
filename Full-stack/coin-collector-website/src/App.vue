<template>
  <div class="app">
    <header>
      <nav aria-label="Hoofdnavigatie">
        <RouterLink to="/dashboard">Dashboard</RouterLink>
        <RouterLink to="/coin-shop">Coin Shop</RouterLink>
        <RouterLink to="/my-upgrades">My Upgrades</RouterLink>
        <RouterLink to="/my-account">My Account</RouterLink>
        <RouterLink to="/login">Login</RouterLink>
        <RouterLink to="/register">Register</RouterLink>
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
</style>
