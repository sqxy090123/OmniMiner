#ifndef CPU_MINER_H
#define CPU_MINER_H

#include <stdbool.h>

// 初始化CPU挖矿（RandomX）
bool cpu_miner_init(int threads, const char* pool_url, const char* wallet, const char* worker);

// 开始挖矿（阻塞或另起线程）
void cpu_miner_start(void);

// 停止挖矿
void cpu_miner_stop(void);

// 设置CPU性能模式
void cpu_miner_set_performance(bool max);

#endif