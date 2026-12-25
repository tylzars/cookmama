#pragma once

#include "types.h"

struct TouchPoint;

struct TouchPoint {
    /* 0 */ u16 mX;
    /* 2 */ u16 mY;
    /* 4 */ u16 mPressed;
    /* 6 */ u8 pad_06[0x2];
};

void AdvanceStepSelect(void);
