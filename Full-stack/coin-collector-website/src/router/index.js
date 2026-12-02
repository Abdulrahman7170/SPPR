import { createRouter, createWebHistory } from 'vue-router'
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
    },
    {
      path: '/my-account',
      name: 'my-account',
      component: MyAccountView,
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

export default router
