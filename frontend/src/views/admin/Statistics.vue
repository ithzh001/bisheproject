<!--<template>-->
<!--  <div>-->
<!--    <h2>统计概览</h2>-->
<!--    <div class="cards">-->
<!--      <div class="card">-->
<!--        <h3>用户总数</h3>-->
<!--        <p>{{ stats.total_users }}</p>-->
<!--      </div>-->
<!--      <div class="card">-->
<!--        <h3>分析总次数</h3>-->
<!--        <p>{{ stats.total_analyses }}</p>-->
<!--      </div>-->
<!--      <div class="card">-->
<!--        <h3>检测攻击次数</h3>-->
<!--        <p>{{ stats.total_attacks }}</p>-->
<!--      </div>-->
<!--    </div>-->

<!--    <div class="chart-container">-->
<!--      <h3>攻击检测分布</h3>-->
<!--      <div ref="pieChart" style="width: 400px; height: 300px;"></div>-->
<!--    </div>-->
<!--    <div class="chart-container">-->
<!--      <h3>流量分析 (示例)</h3>-->
<!--      <div ref="lineChart" style="width: 600px; height: 300px;"></div>-->
<!--    </div>-->
<!--  </div>-->
<!--</template>-->

<!--<script>-->
<!--import api from '../../api'-->
<!--import * as echarts from 'echarts'-->

<!--export default {-->
<!--  data() {-->
<!--    return {-->
<!--      stats: {-->
<!--        total_users: 0,-->
<!--        total_analyses: 0,-->
<!--        total_attacks: 0-->
<!--      }-->
<!--    }-->
<!--  },-->
<!--  mounted() {-->
<!--    this.fetchStats()-->
<!--  },-->
<!--  methods: {-->
<!--    async fetchStats() {-->
<!--      try {-->
<!--        const res = await api.get('/admin/statistics')-->
<!--        this.stats = res.data-->
<!--        this.$nextTick(() => {-->
<!--          this.initPieChart()-->
<!--          this.initLineChart()-->
<!--        })-->
<!--      } catch (err) {-->
<!--        console.error(err)-->
<!--      }-->
<!--    },-->
<!--    initPieChart() {-->
<!--      const chartDom = this.$refs.pieChart-->
<!--      if (!chartDom) return-->
<!--      const myChart = echarts.init(chartDom)-->
<!--      const option = {-->
<!--        tooltip: { trigger: 'item' },-->
<!--        legend: { orient: 'vertical', left: 'left' },-->
<!--        series: [-->
<!--          {-->
<!--            name: '检测结果',-->
<!--            type: 'pie',-->
<!--            radius: '50%',-->
<!--            data: [-->
<!--              { value: this.stats.total_analyses - this.stats.total_attacks, name: '正常' },-->
<!--              { value: this.stats.total_attacks, name: '攻击' }-->
<!--            ],-->
<!--            emphasis: {-->
<!--              itemStyle: {-->
<!--                shadowBlur: 10,-->
<!--                shadowOffsetX: 0,-->
<!--                shadowColor: 'rgba(0, 0, 0, 0.5)'-->
<!--              }-->
<!--            }-->
<!--          }-->
<!--        ]-->
<!--      }-->
<!--      myChart.setOption(option)-->
<!--    },-->
<!--    initLineChart() {-->
<!--      const chartDom = this.$refs.lineChart-->
<!--      if (!chartDom) return-->
<!--      const myChart = echarts.init(chartDom)-->
<!--      // 示例数据：未来可替换为从 API 获取的每日统计-->
<!--      const option = {-->
<!--        xAxis: { type: 'category', data: ['Mon', 'Tue', 'Wed', 'Thu', 'Fri', 'Sat', 'Sun'] },-->
<!--        yAxis: { type: 'value' },-->
<!--        series: [-->
<!--          {-->
<!--            data: [120, 200, 150, 80, 70, 110, 130],-->
<!--            type: 'line'-->
<!--          }-->
<!--        ]-->
<!--      }-->
<!--      myChart.setOption(option)-->
<!--    }-->
<!--  }-->
<!--}-->
<!--</script>-->

<!--<style scoped>-->
<!--.cards { display: flex; gap: 20px; margin-bottom: 20px; }-->
<!--.card { background: #42b983; color: white; padding: 20px; border-radius: 8px; flex: 1; text-align: center; }-->
<!--.card h3 { margin: 0 0 10px; }-->
<!--.card p { font-size: 2em; margin: 0; }-->
<!--.chart-container { margin-bottom: 30px; }-->
<!--</style>-->

<!--<template>-->
<!--  <div>-->
<!--    <h2>统计概览</h2>-->
<!--    <div class="cards">-->
<!--      <div class="card">-->
<!--        <h3>总分析次数</h3>-->
<!--        <p>{{ stats.total_analyses }}</p>-->
<!--      </div>-->
<!--      <div class="card">-->
<!--        <h3>超速流检测次数</h3>-->
<!--        <p>{{ stats.overspeed_detected }}</p>-->
<!--      </div>-->
<!--      <div class="card">-->
<!--        <h3>正常分析次数</h3>-->
<!--        <p>{{ stats.normal_count }}</p>-->
<!--      </div>-->
<!--    </div>-->

<!--    <div class="chart-container">-->
<!--      <h3>超速流检测分布</h3>-->
<!--      <div ref="pieChart" style="width: 400px; height: 300px;"></div>-->
<!--    </div>-->
<!--    <div class="chart-container">-->
<!--      <h3>流量分析（示意）</h3>-->
<!--      <div ref="lineChart" style="width: 600px; height: 300px;"></div>-->
<!--    </div>-->
<!--  </div>-->
<!--</template>-->

<!--<script>-->
<!--import api from '../../api'-->
<!--import * as echarts from 'echarts'-->

<!--export default {-->
<!--  data() {-->
<!--    return {-->
<!--      stats: {-->
<!--        total_analyses: 0,-->
<!--        overspeed_detected: 0,-->
<!--        normal_count: 0-->
<!--      }-->
<!--    }-->
<!--  },-->
<!--  mounted() {-->
<!--    this.fetchStats()-->
<!--  },-->
<!--  methods: {-->
<!--    async fetchStats() {-->
<!--      try {-->
<!--        const res = await api.get('/admin/statistics')-->
<!--        this.stats = res.data-->
<!--        this.$nextTick(() => {-->
<!--          this.initPieChart()-->
<!--          this.initLineChart()-->
<!--        })-->
<!--      } catch (err) {-->
<!--        console.error(err)-->
<!--      }-->
<!--    },-->
<!--    initPieChart() {-->
<!--      const chartDom = this.$refs.pieChart-->
<!--      if (!chartDom) return-->
<!--      const myChart = echarts.init(chartDom)-->
<!--      myChart.setOption({-->
<!--        tooltip: { trigger: 'item' },-->
<!--        legend: { orient: 'vertical', left: 'left' },-->
<!--        series: [-->
<!--          {-->
<!--            name: '检测结果',-->
<!--            type: 'pie',-->
<!--            radius: '50%',-->
<!--            data: [-->
<!--              { value: this.stats.normal_count, name: '正常' },-->
<!--              { value: this.stats.overspeed_detected, name: '超速流' }-->
<!--            ],-->
<!--            emphasis: {-->
<!--              itemStyle: {-->
<!--                shadowBlur: 10,-->
<!--                shadowOffsetX: 0,-->
<!--                shadowColor: 'rgba(0, 0, 0, 0.5)'-->
<!--              }-->
<!--            }-->
<!--          }-->
<!--        ]-->
<!--      })-->
<!--    },-->
<!--    initLineChart() {-->
<!--      const chartDom = this.$refs.lineChart-->
<!--      if (!chartDom) return-->
<!--      const myChart = echarts.init(chartDom)-->
<!--      // 示例数据，后续可以换成从接口获取-->
<!--      myChart.setOption({-->
<!--        xAxis: { type: 'category', data: ['Mon', 'Tue', 'Wed', 'Thu', 'Fri', 'Sat', 'Sun'] },-->
<!--        yAxis: { type: 'value' },-->
<!--        series: [-->
<!--          {-->
<!--            data: [82, 93, 90, 85, 78, 88, 95],-->
<!--            type: 'line',-->
<!--            smooth: true-->
<!--          }-->
<!--        ]-->
<!--      })-->
<!--    }-->
<!--  }-->
<!--}-->
<!--</script>-->

<!--<style scoped>-->
<!--.cards { display: flex; gap: 20px; margin-bottom: 20px; }-->
<!--.card { background: #409eff; color: white; padding: 20px; border-radius: 8px; flex: 1; text-align: center; }-->
<!--.card h3 { margin: 0 0 10px; }-->
<!--.card p { font-size: 2em; margin: 0; }-->
<!--.chart-container { margin-bottom: 30px; }-->
<!--</style>-->


<template>
  <div class="stats-page">
    <h2>统计概览</h2>

    <!-- 统计卡片 -->
    <div class="cards">
      <div class="card">
        <h3>总分析次数</h3>
        <p>{{ stats.total_analyses }}</p>
      </div>
      <div class="card">
        <h3>超速流检测次数</h3>
        <p>{{ stats.overspeed_detected }}</p>
      </div>
      <div class="card">
        <h3>正常分析次数</h3>
        <p>{{ stats.normal_count }}</p>
      </div>
    </div>

    <!-- 饼图 -->
    <div class="chart-box">
      <h3>超速流检测分布</h3>
      <div ref="pieChart" class="chart"></div>
    </div>

    <!-- 折线图（真实数据） -->
    <div class="chart-box">
      <h3>近 7 日分析趋势</h3>
      <div ref="lineChart" class="chart chart-large"></div>
    </div>
  </div>
</template>

<script>
import api from '../../api'
import * as echarts from 'echarts'

export default {
  data() {
    return {
      stats: { total_analyses: 0, overspeed_detected: 0, normal_count: 0 },
      dailyDates: [],
      dailyCounts: []
    }
  },
  mounted() {
    this.fetchStats()
    this.fetchDailyStats()
  },
  methods: {
    async fetchStats() {
      try {
        const res = await api.get('/admin/statistics')
        this.stats = res.data
        this.$nextTick(() => this.initPieChart())
      } catch (err) {
        console.error('获取统计数据失败', err)
      }
    },
    async fetchDailyStats() {
      try {
        const res = await api.get('/admin/statistics/daily')
        this.dailyDates = res.data.dates
        this.dailyCounts = res.data.counts
        this.$nextTick(() => this.initLineChart())
      } catch (err) {
        console.error('获取每日统计失败', err)
      }
    },
    initPieChart() {
      const dom = this.$refs.pieChart
      if (!dom) return
      const chart = echarts.init(dom)
      chart.setOption({
        tooltip: { trigger: 'item' },
        legend: { orient: 'vertical', left: 'left' },
        series: [{
          name: '检测结果',
          type: 'pie',
          radius: ['45%', '70%'],
          data: [
            { value: this.stats.normal_count, name: '正常' },
            { value: this.stats.overspeed_detected, name: '超速流' }
          ],
          emphasis: { itemStyle: { shadowBlur: 10, shadowColor: 'rgba(0,0,0,0.3)' } }
        }]
      })
    },
    initLineChart() {
      const dom = this.$refs.lineChart
      if (!dom) return
      const chart = echarts.init(dom)
      chart.setOption({
        tooltip: { trigger: 'axis' },
        xAxis: { type: 'category', data: this.dailyDates },
        yAxis: { type: 'value', minInterval: 1 },
        series: [{
          name: '分析次数',
          data: this.dailyCounts,
          type: 'line',
          smooth: true,
          areaStyle: { opacity: 0.3 }
        }]
      })
    }
  }
}
</script>

<style scoped>
.stats-page { max-width: 900px; margin: 0 auto; padding: 30px 20px; }
h2 { font-size: 22px; margin-bottom: 25px; }

.cards { display: flex; gap: 20px; margin-bottom: 30px; }
.card {
  flex: 1; padding: 22px; background: white;
  border-radius: 10px; box-shadow: 0 2px 8px rgba(0,0,0,0.08);
  text-align: center;
}
.card h3 { font-size: 13px; color: #666; margin-bottom: 8px; }
.card p { font-size: 30px; font-weight: 700; color: #333; }

.chart-box {
  background: white; padding: 24px; border-radius: 10px;
  box-shadow: 0 2px 8px rgba(0,0,0,0.08); margin-bottom: 24px;
}
.chart-box h3 { font-size: 15px; margin-bottom: 15px; color: #333; }
.chart { width: 100%; height: 280px; }
.chart-large { height: 340px; }
</style>