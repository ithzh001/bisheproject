<template>
  <div class="form-container">
    <h2>注册</h2>
    <form @submit.prevent="handleRegister">
      <label>用户名：</label>
      <input v-model="username" type="text" required />
      <label>密码：</label>
      <input v-model="password" type="password" required />
      <button type="submit">注册</button>
    </form>
    <p v-if="msg" class="success">{{ msg }}</p>
    <p>已有账号？ <router-link to="/login">去登录</router-link></p>
  </div>
</template>

<script>
import api from '../api'

export default {
  data() {
    return {
      username: '',
      password: '',
      msg: ''
    }
  },
  methods: {
    async handleRegister() {
      this.msg = ''
      try {
        const res = await api.post('/auth/register', {
          username: this.username,
          password: this.password
        })
        this.msg = res.data.message
        // 1.5秒后跳转到登录页
        setTimeout(() => {
          this.$router.push('/login')
        }, 1500)
      } catch (err) {
        this.msg = err.response?.data?.detail || '注册失败'
      }
    }
  }
}
</script>

<style scoped>
/* 样式同 Login，可复制或提取公共 */
.form-container {
  width: 300px;
  margin: 50px auto;
  padding: 20px;
  border: 1px solid #ccc;
  border-radius: 5px;
}
label { display: block; margin-top: 10px; }
input { width: 100%; padding: 6px; margin-top: 5px; }
button { margin-top: 15px; width: 100%; padding: 8px; }
.success { color: green; }
</style>