import { createRouter, createWebHistory } from 'vue-router'
import Login from '../views/Login.vue'
import Register from '../views/Register.vue'
import Upload from '../views/Upload.vue'
import Results from '../views/Results.vue'
import Profile from '../views/Profile.vue'

import AdminLayout from '../components/AdminLayout.vue'
import AdminUsers from '../views/admin/Users.vue'
import AdminLogs from '../views/admin/Logs.vue'
import AdminStatistics from '../views/admin/Statistics.vue'

const routes = [
  { path: '/', redirect: '/login' },
  { path: '/login', component: Login, meta: { guest: true } },
  { path: '/register', component: Register, meta: { guest: true } },
  { path: '/upload', component: Upload, meta: { requiresAuth: true } },
  { path: '/results', component: Results, meta: { requiresAuth: true } },
  { path: '/profile', component: Profile, meta: { requiresAuth: true } },
  {
    path: '/admin',
    component: AdminLayout,
    meta: { requiresAuth: true, requiresAdmin: true },
    children: [
      { path: '', redirect: '/admin/users' },
      { path: 'users', component: AdminUsers },
      { path: 'logs', component: AdminLogs },
      { path: 'statistics', component: AdminStatistics },
  ]
}
]

const router = createRouter({
  history: createWebHistory(),
  routes,
})

// 导航守卫：未登录不能访问需要 auth 的页面
router.beforeEach((to, from, next) => {
  const token = localStorage.getItem('token')
  const role = localStorage.getItem('role')
  if (to.meta.requiresAuth && !token) {
    next('/login')
  } else if (to.meta.requiresAdmin && role !== 'admin') {
    // 非管理员重定向到普通上传页
    next('/upload')
  } else if (to.meta.guest && token) {
    // 已登录用户，根据角色跳转
    if (role === 'admin') {
      next('/admin')
    } else {
      next('/upload')
    }
  } else {
    next()
  }
})

export default router