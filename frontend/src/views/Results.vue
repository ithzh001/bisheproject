<template>
  <div>
    <Layout />
    <div class="results-container">
      <h2>我的分析历史</h2>
      <table v-if="results.length" class="results-table">
        <thead>
          <tr>
            <th>ID</th>
            <th>文件名</th>
            <th>状态</th>
            <th>创建时间</th>
            <th>操作</th>
          </tr>
        </thead>
        <tbody>
          <tr v-for="item in results" :key="item.id">
            <td>{{ item.id }}</td>
            <td>{{ item.file_name }}</td>
            <td><StatusBadge :status="item.status" /></td>
            <td>{{ formatTime(item.created_at) }}</td>
            <td>
              <button @click="viewDetail(item.id)">查看详情</button>
            </td>
          </tr>
        </tbody>
      </table>
      <p v-else-if="loaded">暂无分析记录</p>
      <p v-else>加载中...</p>

      <!-- 详情弹窗 -->
      <div v-if="detail" class="detail-panel">
        <h3>分析详情 #{{ detail.id }}</h3>
        <div class="detail-section">
          <p><strong>文件名：</strong>{{ detail.file_name }}</p>
          <p><strong>状态：</strong><StatusBadge :status="detail.status" /></p>
          <p><strong>创建时间：</strong>{{ formatTime(detail.created_at) }}</p>
          <p><strong>更新时间：</strong>{{ formatTime(detail.updated_at) }}</p>
        </div>

        <!-- 如果已经完成且有分析结果 -->
        <div v-if="parsedResult && detail.status === 'completed'" class="result-block">
          <h4>分析结果</h4>
          <p><strong>报文总数：</strong>{{ parsedResult.total_packets || 0 }}</p>
          <p><strong>检测到的超速流数量：</strong>{{ parsedResult.detected_count || 0 }}</p>

          <!-- 评估指标 -->
          <div v-if="parsedResult.evaluation" class="evaluation">
            <h4>评估指标</h4>
            <table class="eval-table">
              <tbody>
                <tr><td>真值超速流总数 (GT)</td><td>{{ parsedResult.evaluation.total_gt }}</td></tr>
                <tr><td>算法报警流总数 (DET)</td><td>{{ parsedResult.evaluation.total_detected }}</td></tr>
                <tr><td>正确检测 (TP)</td><td>{{ parsedResult.evaluation.true_positives }}</td></tr>
                <tr><td>误报 (FP)</td><td>{{ parsedResult.evaluation.false_positives }}</td></tr>
                <tr><td>漏报 (FN)</td><td>{{ parsedResult.evaluation.false_negatives }}</td></tr>
                <tr class="highlight"><td><strong>召回率 (Recall)</strong></td><td><strong>{{ (parsedResult.evaluation.recall * 100).toFixed(2) }}%</strong></td></tr>
                <tr class="highlight"><td><strong>精确率 (Precision)</strong></td><td><strong>{{ (parsedResult.evaluation.precision * 100).toFixed(2) }}%</strong></td></tr>
                <tr class="highlight"><td><strong>F1 分数 (F1-Score)</strong></td><td><strong>{{ (parsedResult.evaluation.f1_score * 100).toFixed(2) }}%</strong></td></tr>
              </tbody>
            </table>
          </div>

          <!-- 超速流列表 -->
          <div v-if="parsedResult.overspeed_flows && parsedResult.overspeed_flows.length" class="flows-list">
            <h4>检测到的超速流 ({{ parsedResult.overspeed_flows.length }})</h4>
            <ul>
              <li v-for="(flow, idx) in parsedResult.overspeed_flows" :key="idx">{{ flow }}</li>
            </ul>
          </div>
          <p v-else>未检测到超速流。</p>
        </div>

        <!-- 如果失败，显示错误 -->
        <div v-if="detail.status === 'failed'" class="error-block">
          <p><strong>错误信息：</strong>{{ parsedResult?.error || '未知错误' }}</p>
        </div>

        <button @click="detail = null" class="close-btn">关闭</button>
      </div>
    </div>
  </div>
</template>

<script>
import api from '../api'
import Layout from '../components/Layout.vue'

// 状态徽章组件
const StatusBadge = {
  props: ['status'],
  template: `<span :class="'badge badge-' + status">{{ statusText }}</span>`,
  computed: {
    statusText() {
      const map = {
        pending: '等待中',
        converting: '转换中',
        generating_truth: '生成真值',
        analyzing: '分析中',
        evaluating: '评估中',
        completed: '已完成',
        failed: '失败'
      }
      return map[this.status] || this.status
    }
  }
}

export default {
  components: { Layout, StatusBadge },
  data() {
    return {
      results: [],
      detail: null,
      loaded: false
    }
  },
  computed: {
    parsedResult() {
      if (!this.detail?.result_json) return null
      try {
        return JSON.parse(this.detail.result_json)
      } catch (e) {
        return null
      }
    }
  },
  mounted() {
    this.fetchResults()
  },
  methods: {
    async fetchResults() {
      try {
        const res = await api.get('/analysis/results')
        this.results = res.data
      } catch (err) {
        console.error('获取分析历史失败', err)
      } finally {
        this.loaded = true
      }
    },
    async viewDetail(id) {
      try {
        const res = await api.get(`/analysis/results/${id}`)
        this.detail = res.data
      } catch (err) {
        alert('获取详情失败')
      }
    },
    formatTime(dateStr) {
      if (!dateStr) return ''
      const d = new Date(dateStr)
      return d.toLocaleString()
    }
  }
}
</script>

<style scoped>
.results-container {
  max-width: 1000px;
  margin: 0 auto;
  padding: 20px;
}

.results-table {
  width: 100%;
  border-collapse: collapse;
  margin-bottom: 20px;
}
.results-table th, .results-table td {
  padding: 8px;
  border-bottom: 1px solid #ddd;
  text-align: left;
}

.detail-panel {
  background: #f9f9f9;
  border: 1px solid #ccc;
  padding: 20px;
  margin-top: 20px;
  border-radius: 5px;
}

.detail-section {
  margin-bottom: 15px;
}

.result-block, .error-block {
  margin-top: 15px;
}

.eval-table {
  width: 100%;
  border-collapse: collapse;
  margin: 10px 0;
}
.eval-table td {
  padding: 5px;
  border-bottom: 1px solid #eee;
}
.eval-table .highlight {
  background: #e6f7ff;
}

.flows-list ul {
  max-height: 200px;
  overflow-y: auto;
  background: #fff;
  padding: 10px;
  border: 1px solid #ddd;
  border-radius: 3px;
}

.close-btn {
  margin-top: 15px;
  padding: 8px 16px;
}

/* 状态徽章样式 */
.badge {
  display: inline-block;
  padding: 2px 8px;
  border-radius: 10px;
  font-size: 12px;
  color: white;
  font-weight: bold;
}
.badge-pending { background: #999; }
.badge-converting, .badge-generating_truth, .badge-analyzing, .badge-evaluating { background: #1890ff; }
.badge-completed { background: #52c41a; }
.badge-failed { background: #ff4d4f; }
</style>