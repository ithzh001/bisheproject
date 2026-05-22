#ifndef BOBHASH_H
#define BOBHASH_H

#include <cstdint>
#include <vector>

/**
 * BobHash 算法实现类
 * 适用于网络流量测量、Sketch 结构等高性能场景
 */
class BobHash {
public:
    // 初始化时传入一个种子 (seed)，不同的种子会产生完全不同的哈希映射
    BobHash(uint32_t seed) : prime_seed(seed) {}

    /**
     * 核心哈希函数：处理任意长度的内存块
     * @param key 指向要哈希的数据的指针
     * @param len 数据的字节长度
     */
    uint32_t run(const void* key, size_t len) const {
        const uint8_t* data = static_cast<const uint8_t*>(key);
        uint32_t a, b, c;
        
        // 初始混淆值，0xdeadbeef 是经典的魔数
        a = b = c = 0xdeadbeef + static_cast<uint32_t>(len) + prime_seed;

        // --- 阶段一：处理 12 字节的倍数部分 ---
        while (len > 12) {
            a += (data[0] + (static_cast<uint32_t>(data[1]) << 8) + (static_cast<uint32_t>(data[2]) << 16) + (static_cast<uint32_t>(data[3]) << 24));
            b += (data[4] + (static_cast<uint32_t>(data[5]) << 8) + (static_cast<uint32_t>(data[6]) << 16) + (static_cast<uint32_t>(data[7]) << 24));
            c += (data[8] + (static_cast<uint32_t>(data[9]) << 8) + (static_cast<uint32_t>(data[10]) << 16) + (static_cast<uint32_t>(data[11]) << 24));
            
            // 核心 Mix 混淆逻辑
            a -= c;  a ^= ((c << 4)  | (c >> 28));  c += b;
            b -= a;  b ^= ((a << 6)  | (a >> 26));  a += c;
            c -= b;  c ^= ((b << 8)  | (b >> 24));  b += a;
            a -= c;  a ^= ((c << 16) | (c >> 16));  c += b;
            b -= a;  b ^= ((a << 19) | (a >> 13));  a += c;
            c -= b;  c ^= ((b << 4)  | (b >> 28));  b += a;
            
            data += 12; len -= 12;
        }

        // --- 阶段二：处理剩余不足 12 字节的部分 ---
        switch (len) {
            case 12: c += (static_cast<uint32_t>(data[11]) << 24);
            case 11: c += (static_cast<uint32_t>(data[10]) << 16);
            case 10: c += (static_cast<uint32_t>(data[9]) << 8);
            case 9 : c += data[8];
            case 8 : b += (static_cast<uint32_t>(data[7]) << 24);
            case 7 : b += (static_cast<uint32_t>(data[6]) << 16);
            case 6 : b += (static_cast<uint32_t>(data[5]) << 8);
            case 5 : b += data[4];
            case 4 : a += (static_cast<uint32_t>(data[3]) << 24);
            case 3 : a += (static_cast<uint32_t>(data[2]) << 16);
            case 2 : a += (static_cast<uint32_t>(data[1]) << 8);
            case 1 : a += data[0]; break;
            case 0 : return c;
        }

        // 最后一轮混淆 (Final Mix)
        c ^= b; c -= ((b << 14) | (b >> 18));
        a ^= c; a -= ((c << 11) | (c >> 21));
        b ^= a; b -= ((a << 25) | (a >> 7));
        c ^= b; c -= ((b << 16) | (b >> 16));
        a ^= c; a -= ((c << 4)  | (c >> 28));
        b ^= a; b -= ((a << 14) | (a >> 18));
        c ^= b; c -= ((b << 24) | (b >> 8));

        return c;
    }

private:
    uint32_t prime_seed;
};

#endif