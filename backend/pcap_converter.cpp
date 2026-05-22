

#include <iostream>
#include <fstream>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <cstring>

#pragma pack(push, 1)
struct Packet21B {
    uint32_t src_ip, dst_ip;
    uint16_t sport, dport;
    uint8_t  proto;
    double   ts;
};

struct Packet23B {
    uint32_t src_ip, dst_ip;
    uint16_t sport, dport;
    uint8_t  proto;
    uint16_t size;
    double   ts;
};

struct Packet16B {
    uint64_t ts_micro;
    uint64_t flow_id;
};
#pragma pack(pop)

// 稳定的 FNV-1a Hash，用于 16B 格式
uint64_t fnv1a_hash(const void* data, size_t len) {
    uint64_t hash = 14695981039346656037ULL;
    const uint8_t* p = (const uint8_t*)data;
    for (size_t i = 0; i < len; ++i) {
        hash ^= p[i];
        hash *= 1099511628211ULL;
    }
    return hash;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cout << "用法: ./converter <输入pcap> <输出dat> <格式:16/21/23>" << std::endl;
        return 1;
    }

    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t* handle = pcap_open_offline(argv[1], errbuf);
    if (!handle) {
        std::cerr << "打开 PCAP 失败: " << errbuf << std::endl;
        return 1;
    }

    // 自动检测链路层偏移量
    int link_type = pcap_datalink(handle);
    int offset = 0;
    if (link_type == DLT_EN10MB) offset = 14;      // 标准以太网
    else if (link_type == 113) offset = 16;       // Linux SLL
    else if (link_type == DLT_RAW || link_type == 101 || link_type == 12) offset = 0; // Raw IP
    
    std::cout << "[INFO] 链路类型: " << link_type << " -> 自动设置偏移量: " << offset << std::endl;

    std::ofstream out(argv[2], std::ios::binary);
    int target_format = std::stoi(argv[3]);
    
    struct pcap_pkthdr* header;
    const u_char* pkt_data;
    
    long long total_packets = 0;   // PCAP 里的每一个包
    long long written_packets = 0; // 成功写入 .dat 的 IPv4 包
    int skip_print_count = 0;      // 记录已经打印了几个跳过信息

    while (pcap_next_ex(handle, &header, &pkt_data) >= 0) {
        total_packets++;

        // 1. 定位 IP 头部并校验 IPv4
        struct ip* ip_hdr = (struct ip*)(pkt_data + offset);
        
        if (ip_hdr->ip_v != 4) {
            if (skip_print_count < 10) {
                std::cout << "[SKIP] 序号 " << total_packets << " 非 IPv4 报文 (版本: " << (int)ip_hdr->ip_v << ")" << std::endl;
                skip_print_count++;
                if (skip_print_count == 10) std::cout << "[INFO] 已打印 10 条跳过记录，后续跳过不再打印..." << std::endl;
            }
            continue;
        }

        // 2. 提取端口
        uint16_t sport = 0, dport = 0;
        int ip_hl = ip_hdr->ip_hl << 2;
        if (ip_hdr->ip_p == IPPROTO_TCP || ip_hdr->ip_p == IPPROTO_UDP) {
            uint16_t* ports = (uint16_t*)(pkt_data + offset + ip_hl);
            sport = ports[0]; // 网络序
            dport = ports[1];
        }

        double ts = (double)header->ts.tv_sec + (double)header->ts.tv_usec / 1000000.0;

        // 3. 封装并写入
        if (target_format == 21) {
            Packet21B p = {ip_hdr->ip_src.s_addr, ip_hdr->ip_dst.s_addr, sport, dport, ip_hdr->ip_p, ts};
            out.write((char*)&p, sizeof(p));
        } else if (target_format == 23) {
            Packet23B p = {ip_hdr->ip_src.s_addr, ip_hdr->ip_dst.s_addr, sport, dport, ip_hdr->ip_p, ip_hdr->ip_len, ts};
            out.write((char*)&p, sizeof(p));
        } else if (target_format == 16) {
            uint8_t tuple[13];
            memcpy(tuple, &ip_hdr->ip_src, 4); memcpy(tuple+4, &ip_hdr->ip_dst, 4);
            memcpy(tuple+8, &sport, 2); memcpy(tuple+10, &dport, 2); tuple[12] = ip_hdr->ip_p;
            Packet16B p = {(uint64_t)header->ts.tv_sec * 1000000 + header->ts.tv_usec, fnv1a_hash(tuple, 13)};
            out.write((char*)&p, sizeof(p));
        }

        written_packets++;
        if (written_packets % 1000000 == 0) {
            std::cout << ">>> 已写入 " << written_packets/1000000 << "M 个 IPv4 包..." << std::endl;
        }
    }

    std::cout << "\n========================================" << std::endl;
    std::cout << "  转换报告" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "  PCAP 原始总包数:   " << total_packets << std::endl;
    std::cout << "  成功提取 IPv4 数:  " << written_packets << std::endl;
    std::cout << "  过滤非 IPv4 数:    " << (total_packets - written_packets) << std::endl;
    std::cout << "  输出文件:          " << argv[2] << std::endl;
    std::cout << "========================================" << std::endl;

    pcap_close(handle);
    out.close();
    return 0;
}