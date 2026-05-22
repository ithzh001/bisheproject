//
//#include <iostream>
//#include <fstream>
//#include <string>
//#include <unordered_map>
//#include <iomanip>
//#include <cstring>
//#include <arpa/inet.h>
//#include <algorithm>
//#include <vector>
//
//// 强制 1 字节对齐
//#pragma pack(push, 1)
//struct Packet21B {
//    uint32_t src_ip;
//    uint32_t dst_ip;
//    uint16_t sport;
//    uint16_t dport;
//    uint8_t  proto;
//    double   ts;
//};
//#pragma pack(pop)
//
//// 模拟 Stage 2 溢出对象
//struct OverflowEvent {
//    std::string key;
//    uint32_t theta_l;
//    double t_start;
//    double t_end;
//};
//
//// 为每个流维护的精确状态
//struct FlowState {
//    uint32_t current_count = 0; // 计数器
//    double t_start = 0;         // 窗口起始时间
//    double c_rate = 0;          // 累积可信度分数
//    bool has_alerted = false;   // 报警标记
//    long long total_pkts = 0;   // 统计该流的总包数
//};
//
//// 辅助函数：解析二进制 ID
//std::string parse_flow_id(const std::string& bin) {
//    if (bin.size() < 13) return "";
//    const uint8_t* data = (const uint8_t*)bin.data();
//    uint32_t s_ip, d_ip;
//    uint16_t s_port, d_port;
//    memcpy(&s_ip, data, 4); memcpy(&d_ip, data + 4, 4);
//    memcpy(&s_port, data + 8, 2); memcpy(&d_port, data + 10, 2);
//    struct in_addr s_addr, d_addr;
//    s_addr.s_addr = s_ip; d_addr.s_addr = d_ip;
//    return std::string(inet_ntoa(s_addr)) + "-" + std::string(inet_ntoa(d_addr)) + "-" +
//           std::to_string(ntohs(s_port)) + "-" + std::to_string(ntohs(d_port)) + "-" + std::to_string((int)data[12]);
//}
//
//// 核心处理函数 (逻辑对齐 Stage3.cpp)
//bool processOverflowLogic(FlowState& state, const OverflowEvent& event, double R0, double ALPHA, double TAU) {
//    double delta_t = event.t_end - event.t_start;
//    if (delta_t <= 0) delta_t = 1e-9;
//
//    double r = (double)event.theta_l / delta_t;
//    double w_rate = (r - R0) / R0;
//
//    // 更新 c_rate: max(0, alpha * c_rate + w_rate)
//    state.c_rate = std::max(0.0, ALPHA * state.c_rate + w_rate);
//
//    if (state.c_rate >= TAU) {
//        state.c_rate = 0.0; // 报警后重置信用分
//        return true;
//    }
//    return false;
//}
//
////int main() {
//int main(int argc, char* argv[]) {
//
//    // 用法: ./overflowtruth <输入dat> <输出csv>
//    if (argc < 3) {
//        std::cerr << "用法: " << argv[0] << " <输入dat文件> <输出csv文件>" << std::endl;
//        return 1;
//    }
//    std::string dat_path = argv[1];
//    std::string csv_path = argv[2];
//
//    // --- 参数配置 ---
//    const uint32_t THETA = 128;         // 每 128 个包产生一次溢出
//    const double R0 = 1000.0;
//    const double ALPHA = 0.95;
//    const double TAU = 10.0;
//
////    std::string filepath = "/mnt/c/Users/10985/Desktop/overspeed_test/overspeed/testcaida.dat";
////    std::string outpath  = "/mnt/c/Users/10985/Desktop/overspeed_test/overspeed/testcaida.csv";
//
//    std::unordered_map<std::string, FlowState> flowMap;
//    std::ifstream inputFile(filepath, std::ios::binary);
//
//    if (!inputFile.is_open()) {
//        std::cerr << "[错误] 无法打开 dat 文件: " << dat_path << std::endl;
////        return -1;
//        return 1;
//    }
//
//    Packet21B p;
//    long long processed_pkts = 0;
//
//    std::cout << "[INFO] 开始全量统计（不跳过前 256 包）提取超速流..." << std::endl;
//
//    while (inputFile.read((char*)&p, sizeof(Packet21B))) {
//        processed_pkts++;
//        std::string flowID_bin((char*)&p, 13);
//        FlowState& state = flowMap[flowID_bin];
//
//        state.total_pkts++;
//
//        // 1. 初始化窗口起始时间 (每个周期的第一个包)
//        if (state.current_count == 0) {
//            state.t_start = p.ts;
//        }
//        state.current_count++;
//
//        // 2. 达到阈值，触发溢出事件
//        if (state.current_count >= THETA) {
//            OverflowEvent ev = {flowID_bin, THETA, state.t_start, p.ts};
//
//            // 3. 进入判定逻辑
//            if (processOverflowLogic(state, ev, R0, ALPHA, TAU)) {
//                state.has_alerted = true;
//            }
//
//            // 重置计数器进入下一个周期
//            state.current_count = 0;
//        }
//
//        if (processed_pkts % 10000000 == 0)
//            std::cout << ">>> 已处理 " << processed_pkts/1000000 << "M pkts" << std::endl;
//    }
//    inputFile.close();
//
//    // 写入 CSV
////    std::ofstream csvFile(outpath);
//    std::ofstream csvFile(csv_path);
//    csvFile << "FlowID,TotalPackets,HasAlerted" << std::endl;
//    long long count = 0;
//    for (auto const& [binID, state] : flowMap) {
//        if (state.has_alerted) {
//            count++;
//            csvFile << parse_flow_id(binID) << "," << state.total_pkts << ",YES" << std::endl;
//        }
//    }
//    csvFile.close();
//
//    std::cout << "\n[SUCCESS] 提取完成。总超速流数: " << count << std::endl;
////    std::cout << "结果已存入: " << outpath << std::endl;
//    std::cout << "真值文件已存入: " << csv_path << std::endl;
//
//    return 0;
//}




#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <iomanip>
#include <cstring>
#include <arpa/inet.h>
#include <algorithm>
#include <vector>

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

struct OverflowEvent {
    std::string key;
    uint32_t theta_l;
    double t_start;
    double t_end;
};

struct FlowState {
    uint32_t current_count = 0;
    double t_start = 0;
    double c_rate = 0;
    bool has_alerted = false;
    long long total_pkts = 0;
};

std::string parse_flow_id(const std::string& bin) {
    if (bin.size() < 13) return "";
    const uint8_t* data = (const uint8_t*)bin.data();
    uint32_t s_ip, d_ip;
    uint16_t s_port, d_port;
    memcpy(&s_ip, data, 4); memcpy(&d_ip, data + 4, 4);
    memcpy(&s_port, data + 8, 2); memcpy(&d_port, data + 10, 2);
    struct in_addr s_addr, d_addr;
    s_addr.s_addr = s_ip; d_addr.s_addr = d_ip;
    return std::string(inet_ntoa(s_addr)) + "-" + std::string(inet_ntoa(d_addr)) + "-" +
           std::to_string(ntohs(s_port)) + "-" + std::to_string(ntohs(d_port)) + "-" + std::to_string((int)data[12]);
}

bool processOverflowLogic(FlowState& state, const OverflowEvent& event, double R0, double ALPHA, double TAU) {
    double delta_t = event.t_end - event.t_start;
    if (delta_t <= 0) delta_t = 1e-9;
    double r = (double)event.theta_l / delta_t;
    double w_rate = (r - R0) / R0;
    state.c_rate = std::max(0.0, ALPHA * state.c_rate + w_rate);
    if (state.c_rate >= TAU) {
        state.c_rate = 0.0;
        return true;
    }
    return false;
}

int main(int argc, char* argv[]) {
    // 用法: ./overflowtruth <输入dat文件> <输出csv文件>
    if (argc < 3) {
        std::cerr << "用法: " << argv[0] << " <输入dat文件> <输出csv文件>" << std::endl;
        return 1;
    }
    std::string dat_path = argv[1];
    std::string csv_path = argv[2];

    const uint32_t THETA = 128;
    const double R0 = 1000.0;
    const double ALPHA = 0.95;
    const double TAU = 10.0;

    std::unordered_map<std::string, FlowState> flowMap;
    std::ifstream inputFile(dat_path, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "[错误] 无法打开 dat 文件: " << dat_path << std::endl;
        return 1;
    }

    Packet21B p;
    long long processed_pkts = 0;

    std::cout << "[INFO] 开始全量统计提取超速流真值..." << std::endl;
    while (inputFile.read((char*)&p, sizeof(Packet21B))) {
        processed_pkts++;
        std::string flowID_bin((char*)&p, 13);
        FlowState& state = flowMap[flowID_bin];
        state.total_pkts++;
        if (state.current_count == 0) {
            state.t_start = p.ts;
        }
        state.current_count++;
        if (state.current_count >= THETA) {
            OverflowEvent ev = {flowID_bin, THETA, state.t_start, p.ts};
            if (processOverflowLogic(state, ev, R0, ALPHA, TAU)) {
                state.has_alerted = true;
            }
            state.current_count = 0;
        }
        if (processed_pkts % 10000000 == 0)
            std::cout << ">>> 已处理 " << processed_pkts/1000000 << "M pkts" << std::endl;
    }
    inputFile.close();

    std::ofstream csvFile(csv_path);
    csvFile << "FlowID,TotalPackets,HasAlerted" << std::endl;
    long long count = 0;
    for (auto const& [binID, state] : flowMap) {
        if (state.has_alerted) {
            count++;
            csvFile << parse_flow_id(binID) << "," << state.total_pkts << ",YES" << std::endl;
        }
    }
    csvFile.close();

    std::cout << "\n[SUCCESS] 真值提取完成。总超速流数: " << count << std::endl;
    std::cout << "真值文件已存入: " << csv_path << std::endl;
    return 0;
}