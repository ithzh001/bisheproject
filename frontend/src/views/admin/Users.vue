<template>
  <div>
    <h2>用户列表</h2>
    <table border="1" v-if="users.length">
      <thead>
        <tr>
          <th>ID</th>
          <th>用户名</th>
          <th>角色</th>
          <th>注册时间</th>
        </tr>
      </thead>
      <tbody>
        <tr v-for="user in users" :key="user.id">
          <td>{{ user.id }}</td>
          <td>{{ user.username }}</td>
          <td>{{ user.role }}</td>
          <td>{{ user.created_at }}</td>
        </tr>
      </tbody>
    </table>
    <p v-else-if="loaded">暂无用户数据</p>
    <p v-else>加载中...</p>
  </div>
</template>

<script>
import api from '../../api'

export default {
  data() {
    return {
      users: [],
      loaded: false
    }
  },
  mounted() {
    this.fetchUsers()
  },
  methods: {
    async fetchUsers() {
      try {
        const res = await api.get('/admin/users')
        this.users = res.data
      } catch (err) {
        console.error(err)
      } finally {
        this.loaded = true
      }
    }
  }
}
</script>