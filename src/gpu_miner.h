#ifndef GPU_MINER_H
#define GPU_MINER_H

#include <stdbool.h>

bool gpu_miner_init(int device_id, const char* pool_url, const char* wallet, const char* worker);
void gpu_miner_start(void);
void gpu_miner_stop(void);
void gpu_miner_set_performance(bool max);

#endif