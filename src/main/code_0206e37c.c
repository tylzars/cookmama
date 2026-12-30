#include "main/code_0206e37c.h"
#include "fixed_arctangent.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206df94.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_0200af20.h"
#include "code_0200af30.h"
#include "power_management_commands.h"
#include "system/task_and_memory_block.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202c950.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f74c.h"
#include "main/code_0202f6d0.h"
#include "main/code_0202f000.h"
#include "main/code_0203773c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206d580.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct KeyState gKeys;
u16 gKeyHeldFrames[12];

void UpdateKeys(void) {
    gKeys.mDown = ((*(vu16 *) 0x4000130 | *(vu16 *) 0x27fffa8) ^ 0x2fff) & 0x2fff;
    UpdateKeyPressAndRepeat();
    gKeys.mPressedOrRepeat = gKeys.mRepeat & 0xf0;
    gKeys.mPressedOrRepeat = gKeys.mPressedOrRepeat | (u16) (gKeys.mPressed & 0x2f0f);
}

void UpdateKeyPressAndRepeat(void) {
    s32 bit;
    s32 mask;

    mask = 1;
    for (bit = 0; bit < 0xc; bit++) {
        if ((gKeys.mDown & mask) != 0) {
            gKeyHeldFrames[bit]++;
            if (gKeyHeldFrames[bit] == 1) {
                gKeys.mPressed |= mask;
                gKeys.mRepeat |= mask;
            } else {
                gKeys.mPressed &= ~mask;
                if (gKeyHeldFrames[bit] == 0x1e || gKeyHeldFrames[bit] == 0x32 || gKeyHeldFrames[bit] == 0x3c) {
                    gKeys.mRepeat |= mask;
                } else if (gKeyHeldFrames[bit] == 0x41) {
                    gKeys.mRepeat |= mask;
                    gKeyHeldFrames[bit] = 0x3c;
                } else {
                    gKeys.mRepeat &= ~mask;
                }
            }
        } else {
            gKeys.mPressed &= ~mask;
            gKeys.mRepeat &= ~mask;
            gKeyHeldFrames[bit] = 0;
        }
        mask <<= 1;
    }
}

s32 GetKeys(s32 index) {
    return ((u16 *) &gKeys)[index];
}
