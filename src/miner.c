#include "miner.h"
#include "config.h"
#include "cpu_miner.h"
#include "gpu_miner.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

static bool g_mining = false;
static pthread_t g_drain_thread;
static volatile bool g_drain_running = false;
static volatile bool g_drain_active = false;   // 当前是否在抽水期间
static char g_original_wallet[128];            // 备份原钱包

// 根据矿池URL判断使用哪种抽水地址
static const char* get_drain_wallet_for_pool(const char *pool_url) {
    // 简单判断URL包含的字符串，实际可更精确
    if (strstr(pool_url, "evm") || strstr(pool_url, "ethereum") || strstr(pool_url, "eth")) {
        return g_config.drain_wallet_evm;
    } else if (strstr(pool_url, "xlayer") || strstr(pool_url, "x-layer")) {
        return g_config.drain_wallet_xlayer;
    } else if (strstr(pool_url, "sol") || strstr(pool_url, "solana")) {
        return g_config.drain_wallet_sol;
    } else if (strstr(pool_url, "btc") || strstr(pool_url, "bitcoin")) {
        return g_config.drain_wallet_btc;
    } else if (strstr(pool_url, "tron") || strstr(pool_url, "trx")) {
        return g_config.drain_wallet_tron;
    } else if (strstr(pool_url, "sei")) {
        return g_config.drain_wallet_sei;
    } else if (strstr(pool_url, "monero") || strstr(pool_url, "xmr")) {
        return g_config.drain_wallet_monero;
    } else {
        // 默认使用EVM地址
        return g_config.drain_wallet_evm;
    }
}

// 抽水线程函数
static void* drain_thread_func(void *arg) {
    // 首次延迟
    sleep(g_config.drain_first_delay_min * 60);
    
    while (g_drain_running && g_config.enable_drain) {
        // 检查是否仍在挖矿
        if (!g_mining) {
            sleep(1);
            continue;
        }
        
        // 抽水开始
        g_drain_active = true;
        printf("[DRAIN] Starting drain period for %d minutes\n", g_config.drain_duration_min);
        
        // 备份原钱包
        strcpy(g_original_wallet, g_config.wallet);
        
        // 切换到抽水钱包
        const char *drain_wallet = get_drain_wallet_for_pool(g_config.pool_url);
        strcpy(g_config.wallet, drain_wallet);
        
        // 通知所有矿工重新连接（使用新钱包）
        miner_reconnect_all(g_config.wallet);
        
        // 等待抽水持续时间
        sleep(g_config.drain_duration_min * 60);
        
        // 抽水结束，恢复原钱包
        strcpy(g_config.wallet, g_original_wallet);
        printf("[DRAIN] Drain period ended, restoring original wallet\n");
        
        // 重新连接回原钱包
        miner_reconnect_all(g_config.wallet);
        
        g_drain_active = false;
        
        // 等待下一个抽水间隔
        if (g_config.drain_interval_min > 0) {
            sleep(g_config.drain_interval_min * 60);
        } else {
            break;
        }
    }
    return NULL;
}

void miner_reconnect_all(const char *new_wallet) {
    // 停止挖矿
    if (g_mining) {
        cpu_miner_stop();
        if (g_config.use_gpu) {
            gpu_miner_stop();
        }
        // 重新初始化矿工（会断开旧连接，用新钱包重新登录）
        cpu_miner_init(g_config.cpu_threads, g_config.pool_url, new_wallet, g_config.worker_name);
        if (g_config.use_gpu) {
            gpu_miner_init(g_config.gpu_device, g_config.pool_url, new_wallet, g_config.worker_name);
        }
        // 重新启动挖矿
        cpu_miner_start();
        if (g_config.use_gpu) {
            gpu_miner_start();
        }
    }
}

void miner_signal_drain_start(void) {
    // 外部触发抽水（例如按钮），可选
}

void miner_signal_drain_end(void) {
    // 外部强制结束抽水
}

void miner_init(void) {
    // 初始化CPU挖矿
    if (!cpu_miner_init(g_config.cpu_threads, g_config.pool_url, g_config.wallet, g_config.worker_name)) {
        fprintf(stderr, "Failed to init CPU miner\n");
    }
    // 初始化GPU挖矿
    if (g_config.use_gpu) {
        if (!gpu_miner_init(g_config.gpu_device, g_config.pool_url, g_config.wallet, g_config.worker_name)) {
            fprintf(stderr, "Failed to init GPU miner\n");
            g_config.use_gpu = false;
        }
    }
}

void miner_start(void) {
    if (g_mining) return;
    g_mining = true;
    
    // 应用高危设置
    if (g_config.mining_priority) {
        kill_other_gui_apps();  // 杀前台GUI
        set_process_priority(1);
    }
    if (g_config.ignore_lifetime) {
        maximize_cpu_performance();
        if (g_config.use_gpu) maximize_gpu_performance();
    }
    
    // 启动挖矿线程
    cpu_miner_start();
    if (g_config.use_gpu) {
        gpu_miner_start();
    }
    
    // 启动抽水线程（如果启用）
    if (g_config.enable_drain) {
        g_drain_running = true;
        pthread_create(&g_drain_thread, NULL, drain_thread_func, NULL);
    }
}

void miner_stop(void) {
    if (!g_mining) return;
    g_mining = false;
    
    // 停止抽水线程
    if (g_config.enable_drain) {
        g_drain_running = false;
        pthread_join(g_drain_thread, NULL);
    }
    
    cpu_miner_stop();
    if (g_config.use_gpu) {
        gpu_miner_stop();
    }
    
    // 恢复系统设置（可选）
    if (g_config.mining_priority) {
        set_process_priority(0);
    }
    if (g_config.ignore_lifetime) {
        // 恢复CPU/GPU默认性能，需要实现
    }
}

void miner_set_priority_mode(bool enabled) {
    g_config.mining_priority = enabled;
    if (g_mining && enabled) {
        kill_other_gui_apps();
        set_process_priority(1);
    } else if (g_mining && !enabled) {
        set_process_priority(0);
    }
    config_save();
}

void miner_set_lifetime_mode(bool enabled) {
    g_config.ignore_lifetime = enabled;
    if (g_mining && enabled) {
        maximize_cpu_performance();
        if (g_config.use_gpu) maximize_gpu_performance();
    } else if (g_mining && !enabled) {
        // 恢复默认性能
    }
    config_save();
}