import { createRouter, createWebHistory } from 'vue-router'
import * as api from '@/api'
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
      redirect: '/login',
    },
    {
      path: '/dashboard',
      name: 'dashboard',
      component: DashboardView,
      meta: { requiresAuth: true },
    },
    {
      path: '/coin-shop',
      name: 'coin-shop',
      component: CoinShopView,
      meta: { requiresAuth: true },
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

router.beforeEach((to) => {
  const token = api.getToken()
  const hasToken = token && token !== 'undefined' && token !== 'null'

  if (to.meta.requiresAuth && !hasToken) {
    return '/login'
  }
})

export default router