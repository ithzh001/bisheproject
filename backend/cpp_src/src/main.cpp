

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <iomanip>
#include <chrono>
#include <sstream>
#include <cstring>
#include <arpa/inet.h>

#include "Stage1.h"
#include "Stage2.h"
#include "Stage3.h"



#pragma pack(push, 1)
struct Packet21B {
    uint32_t src_ip;
    uint32_t dst_ip;
    uint16_t sport;
    uint16_t dport;
    uint8_t  proto;
    double   ts;
};
#pragma pack(pop)

// 辅助函数：解析二进制 ID 为五元组字符串
std::string parse_flow_id(const std::string& bin) {
    if (bin.size() < 13) return "";
    const uint8_t* data = (const uint8_t*)bin.data();
    uint32_t s_ip, d_ip;
    uint16_t s_port, d_port;
    memcpy(&s_ip, data, 4); memcpy(&d_ip, data + 4, 4);
    memcpy(&s_port, data + 8, 2); memcpy(&d_port, data + 10, 2);
    uint8_t proto = data[12];
    struct in_addr s_addr, d_addr;
    s_addr.s_addr = s_ip; d_addr.s_addr = d_ip;
    return std::string(inet_ntoa(s_addr)) + "-" + std::string(inet_ntoa(d_addr)) + "-" + 
           std::to_string(ntohs(s_port)) + "-" + std::to_string(ntohs(d_port)) + "-" + std::to_string((int)proto);
}

int main(int argc, char* argv[]) {

    // Stage 1 (CU-Sketch) 参数
    int ST1_ROWS      = (argc > 1) ? std::stoi(argv[1]) : 3;
    int ST1_COLS      = (argc > 2) ? std::stoi(argv[2]) : 100000;
    int ST1_THRESHOLD = (argc > 3) ? std::stoi(argv[3]) : 256;

    // Stage 2 (L-Table & A2-Array) 参数
    int ST2_D1        = (argc > 4) ? std::stoi(argv[4]) : 2000;   // L表桶数
    int ST2_W1        = (argc > 5) ? std::stoi(argv[5]) : 10;      // L表槽位数
    int ST2_D2        = (argc > 6) ? std::stoi(argv[6]) : 4;      // A2行数
    int ST2_W2        = (argc > 7) ? std::stoi(argv[7]) : 20000;   // A2列数
    int ST2_TH        = (argc > 8) ? std::stoi(argv[8]) : 128;    // A2基础阈值(theta)

    // Stage 3 (Overspeed Detection) 参数
    int ST3_D         = (argc > 9) ? std::stoi(argv[9]) : 2000;   // AO行数
    int ST3_W         = (argc > 10) ? std::stoi(argv[10]) : 10;    // AO槽位数
    double ST3_R0     = (argc > 11) ? std::stod(argv[11]) : 1000.0; // 基准速率 r0
    double ST3_ALPHA  = (argc > 12) ? std::stod(argv[12]) : 0.95;   // 衰减因子 alpha
    double ST3_TAU    = (argc > 13) ? std::stod(argv[13]) : 10.0;   // 报警阈值 tau

    // 1. 路径配置
    std::string filepath = "/mnt/c/Users/10985/Desktop/overspeed_test/overspeed/testcaida.dat";
    std::string gt_path  = "/mnt/c/Users/10985/Desktop/overspeed_test/overspeed/testcaida.csv"; 

    // 2. 加载真值超速流 ID (只要在 CSV 里的就是真值报警流)
    std::unordered_set<std::string> groundTruthSet;
    std::ifstream gtFile(gt_path);
    std::string line;
    if (std::getline(gtFile, line)) { /* skip header */ }
    while (std::getline(gtFile, line)) {
        std::stringstream ss(line);
        std::string flowID;
        std::getline(ss, flowID, ','); // 第一列是 FlowID
        groundTruthSet.insert(flowID);
    }
    gtFile.close();

    // 3. 初始化算法参数
    Stage1 filter(ST1_ROWS, ST1_COLS, ST1_THRESHOLD);
    Stage2 stage2(ST2_D1, ST2_W1, ST2_D2, ST2_W2, ST2_TH);
    Stage3 stage3(ST3_D, ST3_W, ST3_R0, ST3_ALPHA, ST3_TAU);

    // 存储算法检测到的超速流 ID
    std::unordered_set<std::string> detectedSet;

    // 4. 处理 5000W 报文
    std::ifstream inputFile(filepath, std::ios::binary);
    if (!inputFile.is_open()) return -1;

    std::cout << "[INFO] 开始处理数据集并检测超速流..." << std::endl;
    Packet21B p;
    while (inputFile.read((char*)&p, sizeof(Packet21B))) {
        std::string flowID_bin((char*)&p, 13);


        int current_l = stage2.queryL(flowID_bin);

        if (current_l != -1) {
            OverflowEvent event;
            if (stage2.updateA2(flowID_bin, current_l, p.ts, event)) {
                // 仅当 Stage 3 明确报警时记录
                if (stage3.processOverflow(event)) {
                    detectedSet.insert(flowID_bin);
                }
            }
        } else {
            if (filter.update(flowID_bin, 1)) {
                stage2.insertIntoL(flowID_bin, 1);
            }
        }
    }
    inputFile.close();

    // 5. 计算总体指标
    int true_positives = 0;
    for (const std::string& binID : detectedSet) {
        if (groundTruthSet.count(parse_flow_id(binID))) {
            true_positives++;
        }
    }

    double recall = (groundTruthSet.size() > 0) ? (double)true_positives / groundTruthSet.size() * 100 : 0;
    double precision = (detectedSet.size() > 0) ? (double)true_positives / detectedSet.size() * 100 : 0;
    double f1 = (recall + precision > 0) ? 2 * recall * precision / (recall + precision) : 0;

    // 6. 输出实验结果
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "         SeamlessSketch 总体检测性能报告" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << " 统计概览:" << std::endl;
    std::cout << " - 真值超速流总数 (GT):   " << groundTruthSet.size() << std::endl;
    std::cout << " - 算法报警流总数 (DET):  " << detectedSet.size() << std::endl;
    std::cout << " - 成功捕获数量 (TP):     " << true_positives << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    std::cout << " 核心精度指标:" << std::endl;
    std::cout << " - 召回率 (Overall Recall):    " << recall << "%" << std::endl;
    std::cout << " - 精确率 (Overall Precision): " << precision << "%" << std::endl;
    std::cout << " - F1-Score:                  " << f1 / 100.0 << std::endl;
    std::cout << std::string(60, '=') << std::endl;

    return 0;
}