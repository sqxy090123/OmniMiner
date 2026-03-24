#ifndef GUI_H
#define GUI_H

#include <stdbool.h>

int gui_main(int argc, char **argv);
void gui_update_status(const char *status);
void gui_update_hashrate(double cpu_hs, double gpu_hs);

#endif