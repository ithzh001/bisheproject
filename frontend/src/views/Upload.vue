<template>
  <div>
    <Layout />
    <div class="upload-container">
      <h2>上传 PCAP 文件进行分析</h2>
      <input type="file" accept=".pcap" @change="handleFileChange" />
      <button @click="upload" :disabled="!file">上传并分析</button>
      <p v-if="uploadMsg" :class="uploadStatus">{{ uploadMsg }}</p>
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
      file: null,
      uploadMsg: '',
      uploadStatus: ''
    }
  },
  methods: {
    handleFileChange(event) {
      this.file = event.target.files[0]
    },
    async upload() {
      if (!this.file) return
      this.uploadMsg = ''
      const formData = new FormData()
      formData.append('file', this.file)

      try {
        const res = await api.post('/analysis/upload', formData, {
          headers: { 'Content-Type': 'multipart/form-data' }
        })
        this.uploadMsg = res.data.message  // "文件上传成功，正在分析"
        this.uploadStatus = 'success'
        // 清空选择
        this.file = null
        // 可提示前往结果页面
        setTimeout(() => {
          this.$router.push('/results')
        }, 2000)
      } catch (err) {
        this.uploadMsg = err.response?.data?.detail || '上传失败'
        this.uploadStatus = 'error'
      }
    }
  }
}
</script>

<style scoped>
.upload-container {
  max-width: 500px;
  margin: 0 auto;
}
.success { color: green; }
.error { color: red; }
</style>