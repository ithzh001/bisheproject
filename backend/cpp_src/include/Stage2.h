#ifndef STAGE2_H
#define STAGE2_H

#include <vector>
#include <string>
#include <cstdint>
#include "BobHash.h"

// 阶段三上报的溢出事件结构
struct OverflowEvent {
    std::string key;
    uint32_t theta_l; // 对应层级的计数上限
    double t_start;
    double t_end;
};

// L 表中的槽位 (Slot)
struct SlotL {
    std::string key;
    int l; // 约定：l = 0 表示该槽位为空

    SlotL() : key(""), l(0) {}
};

// A2 表中的溢出事件提取器 (Extractor)
struct ExtractorA2 {
    uint32_t counter;
    double t_start;

    ExtractorA2() : counter(0), t_start(0.0) {}
};

class Stage2 {
public:
    Stage2(int d1, int w1, int d2, int w2, uint32_t base_theta);
    ~Stage2();

    int queryL(const std::string& key);
    
    // 接口保持一致，但在内部实现中填充 theta_l
    bool updateA2(const std::string& key, int l, double ts, OverflowEvent& event);

    bool insertIntoL(const std::string& key, int initial_l = 1);

private:
    int d1_buckets;
    int w1_slots;
    std::vector<std::vector<SlotL>> L; 

    int d2_rows;
    int w2_cols;
    std::vector<uint32_t> theta_levels; 
    ExtractorA2* A2; 

    BobHash* g1;
    BobHash* g2;

    inline int get_A2_index(int row, int col) { return row * w2_cols + col; }
};

#endif