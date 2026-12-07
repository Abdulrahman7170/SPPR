
import { ref } from 'vue'

// Het tijdelijke saldo van de speler.
export const coins = ref(500)

// Hier bewaren we alle upgrades die de speler heeft gekocht.
export const purchasedUpgrades = ref([])