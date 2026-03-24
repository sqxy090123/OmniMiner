#ifndef MINER_H
#define MINER_H

#include <stdbool.h>

void miner_init(void);
void miner_start(void);
void miner_stop(void);
void miner_set_priority_mode(bool enabled);
void miner_set_lifetime_mode(bool enabled);
void miner_reconnect_all(const char *new_wallet);  // 重新连接矿池，切换钱包
void miner_signal_drain_start(void);               // 抽水开始，由抽水线程调用
void miner_signal_drain_end(void);                 // 抽水结束

#endif