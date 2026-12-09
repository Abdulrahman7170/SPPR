import { createRouter, createWebHistory } from 'vue-router'
import { isLoggedIn, loadPlayer } from '../stores/authStore'
import CoinShopView from '../views/CoinShopView.vue'
import DashboardView from '../views/DashboardView.vue'
import LoginView from '../views/LoginView.vue'
import MyAccountView from '../views/MyAccountView.vue'
import MyUpgradesView from '../views/MyUpgradesView.vue'
import RegisterView from '../views/RegisterView.vue'

const router = createRouter({
  history: createWebHistory(import.meta.env.BASE_URL),
  routes: [
    {
      path: '/',
      redirect: '/dashboard',
    },
    {
      path: '/dashboard',
      name: 'dashboard',
      component: DashboardView,
    },
    {
      path: '/coin-shop',
      name: 'coin-shop',
      component: CoinShopView,
    },
    {
      path: '/my-upgrades',
      name: 'my-upgrades',
      component: MyUpgradesView,
      meta: { requiresAuth: true },
    },
    {
      path: '/my-account',
      name: 'my-account',
      component: MyAccountView,
      meta: { requiresAuth: true },
    },
    {
      path: '/login',
      name: 'login',
      component: LoginView,
    },
    {
      path: '/register',
      name: 'register',
      component: RegisterView,
    },
  ],
})

// Bij het openen van de site één keer kijken of er nog iemand ingelogd is.
let playerLoaded = null

router.beforeEach(async (to) => {
  playerLoaded ??= loadPlayer()
  await playerLoaded

  // Pagina's met requiresAuth alleen als je ingelogd bent.
  if (to.meta.requiresAuth && !isLoggedIn.value) {
    return { name: 'login', query: { redirect: to.fullPath } }
  }
})

export default router
