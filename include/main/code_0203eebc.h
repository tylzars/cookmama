#pragma once

#include "types.h"
#define TOSS_PAN_SWITCHED_ON 1
#define TOSS_PAN_GROW_DONE 2
#define TOSS_PAN_FRIED 4
#define TOSS_PAN_SERVE_SLID 0x20
#define TOSS_PAN_SERVE_TIPPED 0x40
#define TOSS_PAN_ON_TARGET 0x100
#define TOSS_PAN_MISSED 0x200
#define TOSS_PAN_BURNT 0x800
#define TOSS_PAN_RAISED 0x1000
#define TOSS_PAN_DRAGGING 0x2000

void TossPanWaitEnd(void);
void TossPanDropFood(void);
void TossPanServe(void);
