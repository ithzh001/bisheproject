#include "Stage2.h"
#include <iostream>
#include <cmath>

Stage2::Stage2(int d1, int w1, int d2, int w2, uint32_t base_theta)
    : d1_buckets(d1), w1_slots(w1), d2_rows(d2), w2_cols(w2) {
    
    // 1. 初始化 L 表 (d1 个桶，每个桶 w1 个槽位)
    L.resize(d1_buckets, std::vector<SlotL>(w1_slots));

    // 2. 初始化 A2 表 (d2 行 w2 列)
    A2 = new ExtractorA2[d2_rows * w2_cols]();

    // 3. 计算每一层的阈值 theta^l = base_theta / 2^(l-1)
    // 第一行 (l=1) 上限为 base_theta，后续依次减半
    uint32_t current_theta = base_theta;
    for (int i = 0; i < d2_rows; ++i) {
        theta_levels.push_back(current_theta);
        if (current_theta > 1) current_theta /= 2;
        else current_theta = 1; 
    }

    // 4. 初始化哈希函数
    g1 = new BobHash(2000);
    g2 = new BobHash(3000);

    std::cout << "[Stage2] Initialized. L: " << d1 << "x" << w1 
              << ", A2: " << d2 << "x" << w2 << std::endl;
}

Stage2::~Stage2() {
    delete[] A2;
    delete g1;
    delete g2;
}

int Stage2::queryL(const std::string& key) {
    uint32_t bucket_idx = g1->run(key.c_str(), key.length()) % d1_buckets;
    
    for (int j = 0; j < w1_slots; ++j) {
        if (L[bucket_idx][j].key == key) {
            return L[bucket_idx][j].l;
        }
    }
    return -1; 
}
bool Stage2::insertIntoL(const std::string& key, int initial_l) {
    uint32_t bucket_idx = g1->run(key.c_str(), key.length()) % d1_buckets;
    
    // 1. 遍历桶，尝试找到一个空槽位
    for (int j = 0; j < w1_slots; ++j) {
        if (L[bucket_idx][j].l == 0) { // 空槽位
            L[bucket_idx][j].key = key;
            L[bucket_idx][j].l = initial_l;
            return true;
        }
    }

    // 2. 如果桶满，找到层级最低的槽位
    int min_level = L[bucket_idx][0].l; // 初始化为第一个槽位的层级
    std::vector<int> min_slots;        // 存储层级最低的槽位索引
    min_slots.push_back(0);

    for (int j = 1; j < w1_slots; ++j) {
        if (L[bucket_idx][j].l < min_level) {
            // 找到更低的层级，更新最小层级和槽位列表
            min_level = L[bucket_idx][j].l;
            min_slots.clear();
            min_slots.push_back(j);
        }  else if (L[bucket_idx][j].l == min_level) {
        // 如果层级相同，加入候选列表
        min_slots.push_back(j);
        }
    }

    // 3. 从层级最低的槽位中随机选择一个替换
    int replace_idx = min_slots[rand() % min_slots.size()]; // 随机选择一个槽位
    L[bucket_idx][replace_idx].key = key;                  // 替换 key
    L[bucket_idx][replace_idx].l = initial_l;              // 更新层级

    return true; // 替换成功
}

bool Stage2::updateA2(const std::string& key, int l, double ts, OverflowEvent& event) {
    int row = (l - 1) % d2_rows;
    uint32_t col = g2->run(key.c_str(), key.length()) % w2_cols;
    int idx = get_A2_index(row, col);

    uint32_t capacity = theta_levels[row];

    if (A2[idx].counter == 0) {
        A2[idx].counter = 1;
        A2[idx].t_start = ts;
        return false;
    }
    
    if (A2[idx].counter >= capacity) {
        // --- 核心修改：填充 theta_l ---
        event.key = key;
        event.theta_l = capacity; // 直接传递阈值
        event.t_start = A2[idx].t_start;
        event.t_end = ts;

        A2[idx].counter = 0;
        A2[idx].t_start = 0.0;
        return true; 
    }
    
    A2[idx].counter++;
    return false;
}