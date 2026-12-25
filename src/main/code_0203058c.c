#include "main/code_0203058c.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"

struct Unk0210b1cc data_0210b1cc;

s32 data_0210b1a0;

void func_020306d0(void) {
    s32 v5;
    s32 v6;
    s32 v4;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    struct Unk020306d0Z *v1;
    struct TouchState *v2;
    struct TouchPoint *v3;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    v3 = GetPressedTouch();
    v4 = v1->mUnk_24;
    v5 = 0;
    if ((v4 & 0x400) == 0) {
        return;
    }
    v6 = v2->mX;
    v7 = data_020b0234.mUnk_00;
    if (v7 <= v6 && v6 <= data_020b0234.mUnk_04) {
        v8 = v2->mY;
        if (data_020b0234.mUnk_02 <= v8 && v8 <= data_020b0234.mUnk_06 && v3->mPressed == 1) {
            v1->mUnk_3c = v3->mY;
            data_0210b1a0 = v5;
            v1->mUnk_24 = v1->mUnk_24 | 0x10;
            return;
        }
    }
    v9 = v4 & 0x10;
    if (v9 != 0 && v2->mTouch != 1) {
        v1->mUnk_24 = v1->mUnk_24 & 0xffef;
        return;
    }
    if (v7 <= v6 && v6 <= data_020b0234.mUnk_04) {
        v5 = 1;
    }
    if (v9 != 0 && v5 == 1 && data_0210b1a0 == 5) {
        if (v1->mUnk_3e < 4 && v2->mY >= v1->mUnk_3c + 0x32) {
            RecordStepResultWrapper(2);
            SetPictureAnim(data_0210b1cc.mUnk_00[0], (v1->mUnk_3e << 1) + 1);
            v1->mUnk_00 = func_0203058c;
            return;
        }
        v10 = v1->mUnk_3c + 3;
        v11 = v2->mY;
        if (v11 >= v10) {
            PlaySoundEffect(0x22);
            v1->mUnk_24 = v1->mUnk_24 & 0xffef;
            v1->mUnk_28 = v1->mUnk_28 | 0x100;
            v1->mUnk_3c = v2->mY;
            return;
        }
        data_0210b1a0 = 0;
    }
    data_0210b1a0 = data_0210b1a0 + 1;
}

void func_0203058c(void) {
    struct Unk020306d0Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct RandomState *v5;
    struct RandomState *v6;
    struct Unk0210bc6c *v7;
    s32 v8;

    v1 = GetCurrentTask();
    GetPressedTouch();
    v2 = v1->mUnk_24;
    if ((v2 & 4) == 0) {
        if ((v2 & 0x400) != 0) {
            for (v3 = 0; v3 <= 1; v3++) {
                v4 = v3 + 0x2e;
                if (IsPictureAnimFinished(data_0210b1cc.mUnk_00[v4]) != 0) {
                    v5 = GetRandomState();
                    v5->mValue = v5->mMultiplier * v5->mValue + v5->mIncrement;
                    if ((u16) ((u32) ((v5->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        if ((v1->mUnk_24 & 1) != 0) {
                            SetPictureAnim(data_0210b1cc.mUnk_00[v4], 6);
                        } else {
                            SetPictureAnim(data_0210b1cc.mUnk_00[v4], 7);
                        }
                        v6 = GetRandomState();
                        v6->mValue = v6->mMultiplier * v6->mValue + v6->mIncrement;
                        data_0210b1cc.mUnk_00[v4]->mX = (u16) ((u32) ((v6->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
    } else {
        v7 = data_0210b1cc.mUnk_00[0];
        v8 = v7->mY;
        if (v8 < 0xfa) {
            v7->mY = v8 + 2;
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}
