#pragma once

#include "types.h"
#include "power_management_commands.h"

// Bits of the pressed keys; only the directions repeat while held.
#define KEY_MASK_DIRECTIONS 0xf0
#define KEY_MASK_BUTTONS 0x2f0f
#define KEY_MASK_ALL (KEY_MASK_DIRECTIONS | KEY_MASK_BUTTONS)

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
