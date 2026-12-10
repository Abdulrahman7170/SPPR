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
  <main class="rounded-[20px] border border-[#3b1d8a] bg-[#0f0a1c] p-[25px] text-center shadow-[0_0_30px_#1f0f45] max-[600px]:p-4">
    <h1 class="mb-[25px] mt-0 text-[38px] text-white [text-shadow:0_0_15px_#7c3aed] max-[600px]:text-[28px]">Inloggen</h1>

    <form
      class="mx-auto max-w-[400px] rounded-[20px] border border-[#3b1d8a] bg-[linear-gradient(145deg,#1f1340,#120b26)] p-[25px] text-left shadow-[0_0_25px_#2a1359]"
      @submit.prevent="inloggen"
    >
      <label for="username" class="mb-1.5 mt-[14px] block text-[14px] text-[#b9a8e0]">Gebruikersnaam</label>
      <input id="username" name="username" type="text" v-model="username" class="w-full rounded-[10px] border border-[#3b1d8a] bg-[#0a0612] p-[11px] text-white transition focus:border-[#a855f7] focus:outline-none focus:shadow-[0_0_10px_#7c3aed]" />

      <label for="password" class="mb-1.5 mt-[14px] block text-[14px] text-[#b9a8e0]">Wachtwoord</label>
      <input id="password" name="password" type="password" v-model="password" class="w-full rounded-[10px] border border-[#3b1d8a] bg-[#0a0612] p-[11px] text-white transition focus:border-[#a855f7] focus:outline-none focus:shadow-[0_0_10px_#7c3aed]" />

      <p class="font-bold text-red-500">{{ fout }}</p>

      <p>Nog geen account? <RouterLink to="/register" class="text-[#b9a8e0] underline hover:text-white">Registreren</RouterLink></p>

      <button type="submit" class="mt-[18px] cursor-pointer rounded-[10px] border-0 bg-[linear-gradient(90deg,#7c3aed,#a855f7)] px-[22px] py-[11px] font-bold text-white shadow-[0_0_10px_#5b21b6] transition duration-300 hover:-translate-y-0.5 hover:shadow-[0_0_20px_#a855f7] disabled:cursor-not-allowed disabled:opacity-60">Inloggen</button>

    </form>
  </main>
</template>