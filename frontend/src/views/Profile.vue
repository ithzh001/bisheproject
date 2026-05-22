<template>
  <div>
    <Layout />
    <div class="profile">
      <h2>个人中心</h2>
      <div v-if="user">
        <p><strong>用户名：</strong>{{ user.username }}</p>
        <p><strong>角色：</strong>{{ user.role === 'admin' ? '管理员' : '普通用户' }}</p>
        <p><strong>注册时间：</strong>{{ user.created_at }}</p>
      </div>
      <div v-else>
        <p>加载中...</p>
      </div>
    </div>
  </div>
</template>

<script>
import api from '../api'
import Layout from '../components/Layout.vue'

export default {
  components: { Layout },
  data() {
    return {
      user: null
    }
  },
  mounted() {
    this.fetchProfile()
  },
  methods: {
    async fetchProfile() {
      try {
        const res = await api.get('/user/me')
        this.user = res.data
      } catch (err) {
        console.error(err)
      }
    }
  }
}
</script>

<style scoped>
.profile {
  max-width: 400px;
  margin: 0 auto;
}
</style>