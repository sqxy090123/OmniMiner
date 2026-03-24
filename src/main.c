#include "gui.h"
#include "config.h"
#include "miner.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    int no_gui = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--no-gui") == 0) {
            no_gui = 1;
        }
    }
    
    config_init();
    
    if (no_gui) {
        printf("OmniMiner started in console mode\n");
        miner_init();
        miner_start();
        printf("Press Enter to stop...\n");
        getchar();
        miner_stop();
        return 0;
    } else {
        return gui_main(argc, argv);
    }
}