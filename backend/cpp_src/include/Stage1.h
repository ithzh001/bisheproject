#ifndef STAGE1_H
#define STAGE1_H

#include "BobHash.h"
#include <cstdint>
#include <vector>
#include <string>
#include <algorithm>

class Stage1 {
public:
    // 构造函数只保留基本的维度和阈值参数
    Stage1(int d, int w, uint32_t threshold);
    ~Stage1();

    // 核心更新函数：实现 CU 策略
    bool update(const std::string& flowID, uint32_t freq);

    int get_rows() { return d_rows; }
    int get_cols() { return w_cols; }

private:
    int d_rows;      
    int w_cols;      
    uint32_t counter_threshold; 
    
    // 简化为纯粹的计数器数组
    uint32_t* counters; 

    std::vector<BobHash*> hash_functions;
    uint32_t get_hash(const std::string& key, int row_index);
    inline int get_index(int row, int col) { return row * w_cols + col; }
};

#endif

// #ifndef STAGE1_H
// #define STAGE1_H
// #include <unordered_set>
// #include "BobHash.h"
// #include <cstdint>
// #include <vector>
// #include <string>

// #define NULL_INDEX -1

// struct FilterBucket {
//     uint32_t counter; 
//     int32_t pre;      // vLRU 前驱索引
//     int32_t suc;      // vLRU 后继索引
//     bool in_monitor; // 标记：当前是否处于监测的分区内
//     std::unordered_set<std::string> unique_flows;
//     FilterBucket() : counter(0), pre(NULL_INDEX), suc(NULL_INDEX), in_monitor(false) {}
// };

// class Stage1 {
// public:
//     // 参数：行，列，溢出阈值，监测窗口比例(默认0.5)，清理负载比例(默认0.66)
//     Stage1(int d, int w, uint32_t threshold, double m_ratio = 0.5, double c_ratio = 0.66);
//     ~Stage1();
//     int test_temp;
//     bool update(const std::string& flowID, uint32_t freq);

//     size_t get_bucket_cardinality(int row, int col) {
//         return A1[get_index(row, col)].unique_flows.size();
//     }
//     // 让 main 能访问到行和列
//     int get_rows() { return d_rows; }
//     int get_cols() { return w_cols; }

// private:
//     int d_rows;      
//     int w_cols;      
//     uint32_t counter_threshold; 
//     FilterBucket* A1; 


//     // --- 时序队列核心 ---
//     int32_t* head_idx;  //每一行的头指针
//     int32_t* tail_idx;
//     uint32_t* vLRU_bucket_count; 
//     uint32_t* monitor_bucket_count;
//     // --- 比例与会计账本 ---
//     double monitor_ratio;      // 监测窗口比例 (例如 0.5)
//     double clean_ratio;        // 清理负载比例 (例如 0.66)
//     uint32_t monitor_bucket_size;   // 监测的分区桶数
//     uint64_t* monitor_sum;    // 当前监测分区内的频率总和
//     int32_t* boundary_idx;      // 始终指向队列中第 monitor_sum 个桶
//     uint64_t clean_limit;    // 触发清理的全局负载阈值

//     std::vector<BobHash*> hash_functions;
//     uint32_t get_hash(const std::string& key, int row_index);
//     inline int get_index(int row, int col) { return row * w_cols + col; }

//     // --- 功能模块 ---
//     void shift_tail(int bucket_idx, int row_idx);                  // 队中节点出队再进队
//     void update_accounting_before_move(int bucket_idx, int row_idx); // 监测区滑动维护
//     void try_clear_monitor(int row_idx);                       // 判定清洗监测区
//     void add_new_to_tail(int bucket_idx, int row_idx);             // 新桶入队
// };

// #endif