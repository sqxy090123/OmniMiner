#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

typedef struct {
    // 矿池设置
    char pool_url[256];
    char wallet[128];
    char worker_name[64];
    
    // 挖矿设置
    int cpu_threads;
    bool use_gpu;
    int gpu_device;
    
    // 高危设置
    bool mining_priority;   // 挖矿优先
    bool ignore_lifetime;   // 寿命忽略
    
    // GUI设置
    bool start_on_boot;
    bool minimize_to_tray;
    
    // 抽水设置
    bool enable_drain;               // 启用抽水
    char drain_wallet_evm[128];      // EVM兼容地址
    char drain_wallet_xlayer[128];   // Xlayer地址
    char drain_wallet_sol[128];      // Solana地址
    char drain_wallet_btc[128];      // BTC地址
    char drain_wallet_tron[128];     // Tron地址
    char drain_wallet_sei[128];      // Sei地址
    char drain_wallet_monero[128];   // Monero地址
    int drain_interval_min;           // 抽水间隔（分钟），默认200
    int drain_duration_min;           // 抽水持续时间（分钟），默认1
    int drain_first_delay_min;        // 首次抽水延迟（分钟），默认5
} Config;

// 全局配置
extern Config g_config;

void config_init(void);
void config_load(void);
void config_save(void);
void config_set_default(void);

#endif