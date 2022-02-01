#include <gem5/m5ops.h>
#define m5_roi() m5_fail(0, 3)
#include <stdlib.h>
#define signal_attack() system("pidof attack | xargs kill -USR1")