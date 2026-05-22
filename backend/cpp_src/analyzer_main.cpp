#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <sstream>
#include <cstring>
#include <arpa/inet.h>

#include "Stage1.h"
#include "Stage2.h"
#include "Stage3.h"

#pragma pack(push, 1)
struct Packet21B {
    uint32_t src_ip, dst_ip;
    uint16_t sport, dport;
    uint8_t  proto;
    double   ts;
};
#pragma pack(pop)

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
    if (argc < 2) {
        std::cerr << "用法: " << argv[0] << " <dat文件路径>" << std::endl;
        return 1;
    }
    std::string dat_path = argv[1];

    // 参数设置（与你的评估程序完全一致）
    const int ST1_ROWS = 3, ST1_COLS = 100000, ST1_THRESHOLD = 256;
    const int ST2_D1 = 2000, ST2_W1 = 10, ST2_D2 = 4, ST2_W2 = 20000, ST2_TH = 128;
    const int ST3_D = 2000, ST3_W = 10;
    const double ST3_R0 = 1000.0, ST3_ALPHA = 0.95, ST3_TAU = 10.0;

    Stage1 filter(ST1_ROWS, ST1_COLS, ST1_THRESHOLD);
    Stage2 stage2(ST2_D1, ST2_W1, ST2_D2, ST2_W2, ST2_TH);
    Stage3 stage3(ST3_D, ST3_W, ST3_R0, ST3_ALPHA, ST3_TAU);

    std::unordered_set<std::string> detected_flows;
    uint64_t total_packets = 0;

    std::ifstream input(dat_path, std::ios::binary);
    if (!input) {
        std::cerr << "无法打开文件: " << dat_path << std::endl;
        return 1;
    }

    Packet21B pkt;
    while (input.read((char*)&pkt, sizeof(Packet21B))) {
        total_packets++;
        std::string flowID_bin((char*)&pkt, 13);

        int l = stage2.queryL(flowID_bin);
        if (l != -1) {
            OverflowEvent event;
            if (stage2.updateA2(flowID_bin, l, pkt.ts, event)) {
                if (stage3.processOverflow(event)) {
                    detected_flows.insert(flowID_bin);
                }
            }
        } else {
            if (filter.update(flowID_bin, 1)) {
                stage2.insertIntoL(flowID_bin, 1);
            }
        }
    }
    input.close();

    // 输出 JSON
    std::ostringstream json;
    json << "{\n";
    json << "  \"total_packets\": " << total_packets << ",\n";
    json << "  \"detected_count\": " << detected_flows.size() << ",\n";
    json << "  \"overspeed_flows\": [\n";
    int cnt = 0;
    for (const auto& f : detected_flows) {
        json << "    \"" << parse_flow_id(f) << "\"";
        if (++cnt < (int)detected_flows.size()) json << ",";
        json << "\n";
    }
    json << "  ]\n";
    json << "}\n";
    std::cout << json.str();
    return 0;
}