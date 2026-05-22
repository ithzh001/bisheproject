<template>
  <div>
    <nav>
      <router-link to="/upload">上传文件</router-link> |
      <router-link to="/results">分析结果</router-link> |
      <router-link to="/profile">个人中心</router-link> |
      <a href="#" @click.prevent="logout">退出</a>
    </nav>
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
  background: #f5f5f5;
  padding: 10px;
  margin-bottom: 20px;
}
nav a {
  margin-right: 15px;
  text-decoration: none;
  color: #42b983;
}
nav a:hover {
  text-decoration: underline;
}
</style>