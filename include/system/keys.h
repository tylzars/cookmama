#pragma once

#include "types.h"
#include "power_management_commands.h"

struct KeyState {
    /* 0 */ u16 mDown;
    /* 2 */ u16 mPressed;
    /* 4 */ u16 mRepeat;
    /* 6 */ u16 mPressedOrRepeat;
};

extern struct KeyState gKeys;
extern u16 gKeyHeldFrames[];

void UpdateKeys(void);
void UpdateKeyPressAndRepeat(void);
s32 GetKeys(s32 index);
