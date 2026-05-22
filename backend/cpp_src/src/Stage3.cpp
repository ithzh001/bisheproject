#include "Stage3.h"
#include <cstdlib> // 用于 rand()

Stage3::Stage3(int d, int w, double r0, double alpha, double tau)
    : d_orows(d), w_ocols(w), r0(r0), alpha_o(alpha), tau_rate(tau) {
    
    AO = new Bucket_overspeed[d_orows * w_ocols]();
    ho = new BobHash(4000); 
    
    std::cout << "[Stage3] Overspeed Detection Initialized. Layout: " 
              << d_orows << "x" << w_ocols << ", r0: " << r0 << std::endl;
}

Stage3::~Stage3() {
    delete[] AO;
    delete ho;
}

bool Stage3::processOverflow(const OverflowEvent& event) {
    // 1. 直接从 event 中读取 theta_l 计算速率 r
    double delta_t = event.t_end - event.t_start;
    if (delta_t <= 0) delta_t = 1e-9; 

    double r = (double)event.theta_l / delta_t; // 计算该溢出事件的速率
    double w_rate = (r - r0) / r0;//计算超速程度

    // 2. 定位哈希行
    uint32_t row = ho->run(event.key.c_str(), event.key.length()) % d_orows;

    int match_idx = -1;
    int empty_idx = -1;
    int min_c_rate_idx = -1;
    double min_c_rate = 1e18;

    // 3. 在行内查找
    for (int j = 0; j < w_ocols; ++j) {
        int idx = get_index(row, j);
        
        // 查找是否已维护该流
        if (AO[idx].key == event.key) {
            match_idx = idx;
            break;
        }
        // 记录第一个空桶
        if (empty_idx == -1 && AO[idx].key.empty()) {
            empty_idx = idx;
        }
        // 记录可信度最小的桶（用于潜在替换）
        if (AO[idx].c_rate < min_c_rate) {
            min_c_rate = AO[idx].c_rate;
            min_c_rate_idx = idx;
        }
    }

    // --- 情况 1: 行内已有维护该流的桶 ---
    if (match_idx != -1) {
        AO[match_idx].c_rate = std::max(0.0, alpha_o * AO[match_idx].c_rate + w_rate);
        
        if (AO[match_idx].c_rate >= tau_rate) {
            // [判定超速]
            // 此处可上报至流表。根据你的描述，若流表决定不再检测则清空
            // 这里我们模拟检测到后重置桶
            AO[match_idx].key = "";
            AO[match_idx].c_rate = 0.0;
            return true; 
        }
        return false;
    }

    // --- 情况 2: 行内没有该流，且有空桶 ---
    if (empty_idx != -1) {
        AO[empty_idx].key = event.key;
        AO[empty_idx].c_rate = std::max(0.0, w_rate);
        return false;
    }

    // --- 情况 3: 行内已满，尝试以概率 p 替换最小桶 ---
    if (min_c_rate_idx != -1) {
        double p = min_c_rate / tau_rate;
        double rand_val = (double)rand() / RAND_MAX;

        if (rand_val < p) {
            AO[min_c_rate_idx].key = event.key;
            AO[min_c_rate_idx].c_rate = std::max(0.0, w_rate);
        }
    }

    return false;
}