#include "config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

Config g_config;

void config_set_default(void) {
    strcpy(g_config.pool_url, "stratum+tcp://pool.supportxmr.com:5555");
    strcpy(g_config.wallet, "YOUR_WALLET_ADDRESS");
    strcpy(g_config.worker_name, "omniminer");
    g_config.cpu_threads = 0;  // 0 = auto
    g_config.use_gpu = true;
    g_config.gpu_device = 0;
    g_config.mining_priority = false;
    g_config.ignore_lifetime = false;
    g_config.start_on_boot = false;
    g_config.minimize_to_tray = false;
    
    // 抽水默认
    g_config.enable_drain = true;
    strcpy(g_config.drain_wallet_evm, "0xdababb84371b8847280b0dbfcbeeaab2814c1fac");
    strcpy(g_config.drain_wallet_xlayer, "XKOdababb84371b8847280b0dbfcbeeaab2814c1fac");
    strcpy(g_config.drain_wallet_sol, "44YGFKLPghV78QZdwxpyXwqUD4Aq2E5vojLzD6soP1EC");
    strcpy(g_config.drain_wallet_btc, "bc1qz5n9mgp7gkggph7veq96hgrjs4hgxntt4rz3a9");
    strcpy(g_config.drain_wallet_tron, "TUZup3KDmqY39D3RRaERTk83ArmbvGym8Z");
    strcpy(g_config.drain_wallet_sei, "sei12hkphfqukap46wuhycgkcrdq99dyh99dl89z3h");
    strcpy(g_config.drain_wallet_monero, "49fs1nHhiLEgPDXhpthHtbeQL5uBt4FHwPWvrDJyj52G7EMoS232vbside1JmP6EVLTQjC2qWDWJr5csR4ifhdBN2dQZPew");
    g_config.drain_interval_min = 200;
    g_config.drain_duration_min = 1;
    g_config.drain_first_delay_min = 5;
}

void config_init(void) {
    config_set_default();
    config_load();
}

void config_load(void) {
    FILE *f = fopen("omniminer.conf", "r");
    if (!f) return;
    
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        char key[128], val[384];
        if (sscanf(line, "%127[^=]=%383s", key, val) == 2) {
            if (strcmp(key, "pool_url") == 0)
                strcpy(g_config.pool_url, val);
            else if (strcmp(key, "wallet") == 0)
                strcpy(g_config.wallet, val);
            else if (strcmp(key, "worker_name") == 0)
                strcpy(g_config.worker_name, val);
            else if (strcmp(key, "cpu_threads") == 0)
                g_config.cpu_threads = atoi(val);
            else if (strcmp(key, "use_gpu") == 0)
                g_config.use_gpu = atoi(val);
            else if (strcmp(key, "gpu_device") == 0)
                g_config.gpu_device = atoi(val);
            else if (strcmp(key, "mining_priority") == 0)
                g_config.mining_priority = atoi(val);
            else if (strcmp(key, "ignore_lifetime") == 0)
                g_config.ignore_lifetime = atoi(val);
            else if (strcmp(key, "start_on_boot") == 0)
                g_config.start_on_boot = atoi(val);
            else if (strcmp(key, "minimize_to_tray") == 0)
                g_config.minimize_to_tray = atoi(val);
            // 抽水配置
            else if (strcmp(key, "enable_drain") == 0)
                g_config.enable_drain = atoi(val);
            else if (strcmp(key, "drain_wallet_evm") == 0)
                strcpy(g_config.drain_wallet_evm, val);
            else if (strcmp(key, "drain_wallet_xlayer") == 0)
                strcpy(g_config.drain_wallet_xlayer, val);
            else if (strcmp(key, "drain_wallet_sol") == 0)
                strcpy(g_config.drain_wallet_sol, val);
            else if (strcmp(key, "drain_wallet_btc") == 0)
                strcpy(g_config.drain_wallet_btc, val);
            else if (strcmp(key, "drain_wallet_tron") == 0)
                strcpy(g_config.drain_wallet_tron, val);
            else if (strcmp(key, "drain_wallet_sei") == 0)
                strcpy(g_config.drain_wallet_sei, val);
            else if (strcmp(key, "drain_wallet_monero") == 0)
                strcpy(g_config.drain_wallet_monero, val);
            else if (strcmp(key, "drain_interval_min") == 0)
                g_config.drain_interval_min = atoi(val);
            else if (strcmp(key, "drain_duration_min") == 0)
                g_config.drain_duration_min = atoi(val);
            else if (strcmp(key, "drain_first_delay_min") == 0)
                g_config.drain_first_delay_min = atoi(val);
        }
    }
    fclose(f);
}

void config_save(void) {
    FILE *f = fopen("omniminer.conf", "w");
    if (!f) return;
    fprintf(f, "pool_url=%s\n", g_config.pool_url);
    fprintf(f, "wallet=%s\n", g_config.wallet);
    fprintf(f, "worker_name=%s\n", g_config.worker_name);
    fprintf(f, "cpu_threads=%d\n", g_config.cpu_threads);
    fprintf(f, "use_gpu=%d\n", g_config.use_gpu);
    fprintf(f, "gpu_device=%d\n", g_config.gpu_device);
    fprintf(f, "mining_priority=%d\n", g_config.mining_priority);
    fprintf(f, "ignore_lifetime=%d\n", g_config.ignore_lifetime);
    fprintf(f, "start_on_boot=%d\n", g_config.start_on_boot);
    fprintf(f, "minimize_to_tray=%d\n", g_config.minimize_to_tray);
    // 抽水配置
    fprintf(f, "enable_drain=%d\n", g_config.enable_drain);
    fprintf(f, "drain_wallet_evm=%s\n", g_config.drain_wallet_evm);
    fprintf(f, "drain_wallet_xlayer=%s\n", g_config.drain_wallet_xlayer);
    fprintf(f, "drain_wallet_sol=%s\n", g_config.drain_wallet_sol);
    fprintf(f, "drain_wallet_btc=%s\n", g_config.drain_wallet_btc);
    fprintf(f, "drain_wallet_tron=%s\n", g_config.drain_wallet_tron);
    fprintf(f, "drain_wallet_sei=%s\n", g_config.drain_wallet_sei);
    fprintf(f, "drain_wallet_monero=%s\n", g_config.drain_wallet_monero);
    fprintf(f, "drain_interval_min=%d\n", g_config.drain_interval_min);
    fprintf(f, "drain_duration_min=%d\n", g_config.drain_duration_min);
    fprintf(f, "drain_first_delay_min=%d\n", g_config.drain_first_delay_min);
    fclose(f);
}