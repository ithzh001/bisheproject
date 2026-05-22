<template>
  <div>
    <h2>使用日志</h2>
    <table border="1" v-if="logs.length">
      <thead>
        <tr>
          <th>ID</th>
          <th>用户名</th>
          <th>文件名</th>
          <th>状态</th>
          <th>IP 地址</th>
          <th>创建时间</th>
          <th>操作</th>
        </tr>
      </thead>
      <tbody>
        <tr v-for="log in logs" :key="log.id">
          <td>{{ log.id }}</td>
          <td>{{ log.username }}</td>
          <td>{{ log.file_name }}</td>
          <td>{{ log.status }}</td>
          <td>{{ log.ip_address }}</td>
          <td>{{ log.created_at }}</td>
          <td>
            <button @click="viewDetail(log.id)">详情</button>
          </td>
        </tr>
      </tbody>
    </table>
    <p v-else-if="loaded">暂无使用记录</p>
    <p v-else>加载中...</p>

    <div v-if="detail" class="detail">
      <h3>日志详情</h3>
      <p><strong>ID：</strong>{{ detail.id }}</p>
      <p><strong>用户名：</strong>{{ detail.username }}</p>
      <p><strong>文件名：</strong>{{ detail.file_name }}</p>
      <p><strong>状态：</strong>{{ detail.status }}</p>
      <p><strong>IP：</strong>{{ detail.ip_address }}</p>
      <p><strong>创建时间：</strong>{{ detail.created_at }}</p>
      <p><strong>更新时间：</strong>{{ detail.updated_at }}</p>
      <div v-if="detail.result_json">
        <h4>检测结果：</h4>
        <ul>
          <li v-for="(value, key) in parseResult(detail.result_json)" :key="key">
            <strong>{{ key }}：</strong>{{ value }}
          </li>
        </ul>
      </div>
      <button @click="detail = null">关闭</button>
    </div>
  </div>
</template>

<script>
import api from '../../api'

export default {
  data() {
    return {
      logs: [],
      detail: null
    }
  },
  mounted() {
    this.fetchLogs()
  },
  methods: {
    async fetchLogs() {
      try {
        const res = await api.get('/admin/logs')
        this.logs = res.data
      } catch (err) {
        console.error(err)
      } finally {
        this.loaded = true
      }
    },
    async viewDetail(id) {
      // try {
      //   // 通过普通接口获取详情（或管理员专用接口）
      //   const res = await api.get(`/analysis/results/${id}`)
      //   const log = this.logs.find(l => l.id === id)
      //   this.detail = { ...res.data, username: log?.username || '' }
      // } catch (err) {
      //   alert('获取详情失败')
      // }

      try {
        const res = await api.get(`/admin/results/${id}`);
        this.detail = res.data;
      } catch (err) {
        alert('获取详情失败');
      }
    },
    parseResult(jsonStr) {
      try {
        return JSON.parse(jsonStr)
      } catch (e) {
        return {}
      }
    }
  }
}
</script>

<style scoped>
table { width: 100%; border-collapse: collapse; margin-bottom: 10px; }
th, td { padding: 6px; text-align: left; }
.detail { background: #f9f9f9; padding: 10px; margin-top: 10px; border: 1px solid #ddd; }
</style>