#ifndef STAGE3_H
#define STAGE3_H

#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iostream>
#include "BobHash.h"
#include "Stage2.h" // 引用之前的 OverflowEvent

struct Bucket_overspeed {
    std::string key;
    double c_rate;

    Bucket_overspeed() : key(""), c_rate(0.0) {}
};

class Stage3 {
public:
    // 参数: d_o(行), w_o(列), r0(基准速率), alpha(衰减因子), tau(可信度阈值)
    Stage3(int d_o, int w_o, double r0, double alpha, double tau);
    ~Stage3();

    // 核心处理函数：处理来自阶段二的溢出事件
    // 返回值: true 表示检测到超速行为
    bool processOverflow(const OverflowEvent& event);

private:
    int d_orows;
    int w_ocols;
    double r0;       // 基准速率
    double alpha_o;  // 衰减因子
    double tau_rate; // 可信度阈值

    Bucket_overspeed* AO;     // 二维桶数组 (扁平化)
    BobHash* ho;     // 哈希函数

    inline int get_index(int row, int col) { return row * w_ocols + col; }
};

#endif