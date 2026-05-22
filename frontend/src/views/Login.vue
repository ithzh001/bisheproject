<template>
  <div class="form-container">
    <h2>登录</h2>
    <form @submit.prevent="handleLogin">
      <label>用户名：</label>
      <input v-model="username" type="text" required />
      <label>密码：</label>
      <input v-model="password" type="password" required />
      <button type="submit">登录</button>
    </form>
    <p v-if="msg" :class="msgType">{{ msg }}</p>
    <p>没有账号？ <router-link to="/register">立即注册</router-link></p>
  </div>
</template>

<script>
import api from '../api'

export default {
  data() {
    return {
      username: '',
      password: '',
      msg: '',
      msgType: 'error'
    }
  },
  methods: {
    async handleLogin() {
      this.msg = ''
      try {
        const res = await api.post('/auth/login', {
          username: this.username,
          password: this.password
        })
        const { access_token, role } = res.data
        localStorage.setItem('token', access_token)
        localStorage.setItem('role', role)
        if (role === 'admin') {
          this.$router.push('/admin')
        } else {
          this.$router.push('/upload')
        }  // 登录后跳转到上传页
      } catch (err) {
        this.msg = err.response?.data?.detail || '登录失败'
        this.msgType = 'error'
      }
    }
  }
}
</script>

<style scoped>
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
.error { color: red; }
</style>