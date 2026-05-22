<template>
  <div>
    <nav>
      <router-link to="/admin/users">用户管理</router-link> |
      <router-link to="/admin/logs">使用日志</router-link> |
      <router-link to="/admin/statistics">统计分析</router-link> |
      <a href="#" @click.prevent="logout">退出</a>
    </nav>
    <router-view />
  </div>
</template>

<script>
export default {
  methods: {
    logout() {
      localStorage.removeItem('token')
      localStorage.removeItem('role')
      this.$router.push('/login')
    }
  }
}
</script>

<style scoped>
nav {
  background: #2c3e50;
  padding: 10px;
  margin-bottom: 20px;
}
nav a {
  color: white;
  margin-right: 15px;
  text-decoration: none;
}
nav a:hover {
  text-decoration: underline;
}
</style>