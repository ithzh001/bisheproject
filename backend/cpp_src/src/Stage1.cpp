
#include "Stage1.h"
#include <iostream>

Stage1::Stage1(int d, int w, uint32_t threshold) 
    : d_rows(d), w_cols(w), counter_threshold(threshold) {
    
    // 申请纯粹的计数器空间并初始化为 0
    counters = new uint32_t[d_rows * w_cols]();

    for (int i = 0; i < d_rows; ++i) {
        hash_functions.push_back(new BobHash(1000 + i)); 
    }

    std::cout << "[Stage1] Initialized as CU-Sketch. Size: " 
              << d_rows << "x" << w_cols << ", Threshold: " << counter_threshold << std::endl;
}

Stage1::~Stage1() {
    delete[] counters;
    for (auto h : hash_functions) delete h;
}

uint32_t Stage1::get_hash(const std::string& key, int row_index) {
    return hash_functions[row_index]->run(key.c_str(), key.length());
}

bool Stage1::update(const std::string& flowID, uint32_t freq) {
    int bucket_indices[d_rows];
    uint32_t min_val = 0xFFFFFFFF;

    // 1. 计算哈希索引并找到当前的最小值 (CM/CU 核心)
    for (int i = 0; i < d_rows; ++i) {
        int col = get_hash(flowID, i) % w_cols;
        int idx = get_index(i, col);
        bucket_indices[i] = idx;
        
        if (counters[idx] < min_val) {
            min_val = counters[idx];
        }
    }

    // 2. 执行 CU (Conservative Update) 策略
    // 只有当桶的值等于最小值时才进行更新，从而减少高估误差
    uint32_t new_val = min_val + freq;
    for (int i = 0; i < d_rows; ++i) {
        int idx = bucket_indices[i];
        if (counters[idx] < new_val) {
            counters[idx] = new_val;
        }
    }

    // 3. 溢出检查与提升逻辑
    // 如果更新后的最小值达到了阈值，认为是一个 Heavy Hitter (提升到 Stage 2)
    if (new_val >= counter_threshold) {
        // 提升后按照你之前的逻辑，减去阈值（实现类似循环计数的效果）
        for (int i = 0; i < d_rows; ++i) {
            counters[bucket_indices[i]] -= counter_threshold;
        }
        return true; 
    }

    return false;
}



// #include "Stage1.h"
// #include <iostream>

// Stage1::Stage1(int d, int w, uint32_t threshold)
//     : d_rows(d), w_cols(w), counter_threshold(threshold) {
    
//     // 申请纯粹的计数器矩阵空间并初始化为 0
//     counters = new uint32_t[d_rows * w_cols]();

//     for (int i = 0; i < d_rows; ++i) {
//         hash_functions.push_back(new BobHash(1000 + i)); 
//     }

//     std::cout << "[Stage1] Initialized as CM-Sketch (Normal Update)." << std::endl;
// }

// Stage1::~Stage1() {
//     delete[] counters;
//     for (auto h : hash_functions) delete h;
// }

// uint32_t Stage1::get_hash(const std::string& key, int row_index) {
//     return hash_functions[row_index]->run(key.c_str(), key.length());
// }

// bool Stage1::update(const std::string& flowID, uint32_t freq) {
//     int bucket_indices[d_rows];
//     uint32_t min_counter = 0xFFFFFFFF;

//     // --- 1. 正常更新 (CM 策略)：所有哈希到的桶全部直接累加 ---
//     for (int i = 0; i < d_rows; ++i) {
//         int col = get_hash(flowID, i) % w_cols;
//         int idx = get_index(i, col);
//         bucket_indices[i] = idx;

//         counters[idx] += freq; // 不做任何判断，直接加

//         // 同时维护最小值，用于判断是否达到提升阈值
//         if (counters[idx] < min_counter) {
//             min_counter = counters[idx];
//         }
//     }

//     // --- 2. 溢出检查与提升逻辑 ---
//     // 只有当所有行中的最小值都超过阈值，才认为该流是 Heavy Hitter
//     if (min_counter >= counter_threshold) {
//         // 按照你之前的逻辑，提升后减去阈值，防止该桶永久占据高位
//         for (int i = 0; i < d_rows; ++i) {
//             counters[bucket_indices[i]] -= counter_threshold;
//         }
//         return true; 
//     }

//     return false;
// }



