#include "main/code_02048438.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02037b8c.h"
#include "main/code_02047844.h"
#include "main/code_0206e6a4.h"

struct PictureFiles data_0210f708;
struct PictureFiles data_0210f770;

void func_02048bd4(void) {
    struct Unk02048438Y *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = GetCurrentTask();
    GetTouch();
    if ((v1->mUnk_24 & 1) == 0 && func_02038374() == 2) {
        v1->mUnk_00 = func_02048194;
        return;
    }
    if (IsPicturePressed(data_0210f608[0x39], 0) != 0) {
        data_0210f608[1]->mX = -0x32;
        v1->mUnk_24 = v1->mUnk_24 | 1;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    v2 = data_0210f608[0x39];
    v2->mX = v2->mX - 5;
    v3 = data_0210f608[0x39];
    v3->mY = v3->mY - 5;
    if (data_0210f608[0x39]->mX <= 0xa3) {
        v1->mUnk_24 = 0;
        v1->mUnk_00 = func_020489c8;
    }
}

void func_020489c8(void) {
    struct Unk02048438Y *v1;
    struct TouchState *v2;
    struct TouchPoint *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    v3 = GetPressedTouch();
    if (func_02038374() == 2) {
        v1->mUnk_00 = func_02048194;
        return;
    }
    v4 = v1->mUnk_2c;
    if (v4 > 0) {
        v1->mUnk_2c = v4 - 1;
    }
    if (v3->mPressed == 1 && IsPictureDown(data_0210f608[0x39], 0) != 0) {
        data_0210f608[1]->mX = -0x32;
        SetPictureCell(data_0210f608[0x39], 9);
        v1->mUnk_24 = v1->mUnk_24 | 1;
        if (v1->mUnk_2c == 0) {
            PlaySoundEffect(0x29);
            v1->mUnk_2c = 0x78;
        }
    }
    if (v2->mTouch == 1 && (v1->mUnk_24 & 1) != 0) {
        v1->mUnk_28 = v1->mUnk_28 + 1;
        v5 = v1->mUnk_28;
        if (v5 % 0xa != 0) {
            return;
        }
        SetPictureCell(data_0210f608[v1->mUnk_30 + 0x1d], v5 / 0xa + 2);
        v6 = v1->mUnk_28;
        if (v6 / 0xa < 4) {
            return;
        }
        SetPictureCell(data_0210f608[0x39], 8);
        v1->mUnk_32 = v1->mUnk_32 + 1;
        v1->mUnk_34[v1->mUnk_30] = 0;
        func_02048814();
        return;
    }
    v7 = v1->mUnk_24;
    if ((v7 & 1) != 0) {
        v1->mUnk_24 = v7 & 0xfffe;
    }
    SetPictureCell(data_0210f608[0x39], 8);
    v8 = data_0210f608[0x39];
    PlacePicture(data_0210f608[1], v8->mX, v8->mY - 0x28, 1);
    v9 = v1->mUnk_28;
    if (v9 / 0xa != 3) {
        return;
    }
    v1->mUnk_34[v1->mUnk_30] = 1;
    v1->mUnk_28 = 0;
    func_02048814();
}

void func_02048814(void) {
    struct Unk02048438Y *v1;
    s32 v2;
    s32 i;

    v1 = GetCurrentTask();
    v2 = 0;
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v1->mUnk_28 = 0;
    if ((v1->mUnk_24 & 1) != 0) {
        v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
    }
    if (v1->mUnk_30 >= 0xe) {
        for (i = 0; i < 0xe; i++) {
            if (v1->mUnk_34[i] != 0) {
                SetPictureCell(data_0210f608[i + 0xf], 0xe);
                PlacePicture(data_0210f608[i + 0xf], data_0210f608[i + 0x1d]->mX, data_0210f608[i + 0x1d]->mY - 0x96,
                             data_0210f608[0x1d]->mPriority - 2);
            } else {
                SetPictureCell(data_0210f608[i + 0xf], 0x15);
                PlacePicture(data_0210f608[i + 0xf], data_0210f608[i + 0x1d]->mX, data_0210f608[i + 0x1d]->mY,
                             data_0210f608[0x1d]->mPriority - 2);
            }
            if (v1->mUnk_34[i] != 0) {
                v2 = 1;
            }
        }
        FreePictureAndClearPointer(&data_0210f608[1]);
        if (v2 != 1) {
            v1->mUnk_00 = func_02048194;
            return;
        }
        PlaySoundEffect(0x19);
        PlaySoundEffect(0x19);
        PlaySoundEffect(0x19);
        v1->mUnk_00 = func_02048730;
        return;
    }
    PlacePicture(data_0210f608[0x39], data_0210f608[v1->mUnk_30 + 0x2b]->mX, data_0210f608[v1->mUnk_30 + 0x2b]->mY, 2);
    PlacePicture(data_0210f608[1], data_0210f608[0x39]->mX, data_0210f608[0x39]->mY - 0x28, 1);
}

void func_02048730(void) {
    struct Unk02048438Y *v1;
    s32 i;

    v1 = GetCurrentTask();
    v1->mUnk_28++;
    if (data_0210f608[0x39]->mX <= 0x12c) {
        data_0210f608[0x39]->mX += 5;
    }
    for (i = 0; i < 0xe; i++) {
        if (v1->mUnk_34[i] != 0) {
            if (v1->mUnk_28 < 0x32) {
                data_0210f608[i + 0xf]->mY += 3;
            } else if (v1->mUnk_28 == 0x32) {
                data_0210f608[i + 0xf]->mY = data_0210f608[i + 0x1d]->mY;
                SetPictureAnim(data_0210f608[i + 0xf], 0);
                SetPictureCell(data_0210f608[i + 0x1d], 0x17);
            }
        }
    }
    if (v1->mUnk_28 >= 0x42) {
        v1->mUnk_28 = 0;
        v1->mUnk_00 = func_02048438;
    }
}

void func_02048438(void) {
    struct Unk02048438Y *v1;
    struct RandomState *r;
    s32 i;
    s32 k;
    s32 j;
    s32 n;

    v1 = GetCurrentTask();
    n = 0;
    if (func_02038374() == 2) {
        v1->mUnk_00 = func_02048194;
        return;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_28 % 0x64 == 0 && v1->mUnk_32 < 0xe) {
        r = GetRandomState();
        r->mValue = r->mMultiplier * r->mValue + r->mIncrement;
        k = (u16) (((r->mValue >> 0x10) * 2) >> 0x10) + 1;
        if (k + v1->mUnk_32 > 0xe) {
            k = 0xe - v1->mUnk_32;
        }
        for (i = 0; i < k; i++) {
            do {
                r = GetRandomState();
                r->mValue = r->mMultiplier * r->mValue + r->mIncrement;
                j = (u16) (((r->mValue >> 0x10) * 0xe) >> 0x10);
            } while (v1->mUnk_34[j] != 1);
            data_0210f608[j + 1] = CreatePicture(1, &data_0210f708, -1, 0, 0);
            PlacePicture(data_0210f608[j + 1], data_0210f608[j + 0x2b]->mX, data_0210f608[j + 0x2b]->mY - 0x14,
                         data_0210f608[j + 0xf]->mPriority - 1);
            v1->mUnk_34[j] = 2;
            v1->mUnk_54[j] = 0;
        }
        v1->mUnk_32 = v1->mUnk_32 + k;
    }
    func_020481f0();
    for (i = 0; i < 0xe; i++) {
        if (v1->mUnk_34[i] == 2) {
            v1->mUnk_54[i] = v1->mUnk_54[i] + 1;
            if (v1->mUnk_54[i] % 0xc8 == 0) {
                SetPictureCell(data_0210f608[i + 0x1d], v1->mUnk_54[i] / 0xc8 + 0x11);
            }
            if (v1->mUnk_54[i] >= 0x190) {
                FreePictureAndClearPointer((&data_0210f608[i + 1]));
                data_0210f608[i + 1] = CreatePicture(1, &data_0210f770, 0x15, -1, 0);
                PlacePicture(data_0210f608[i + 1], data_0210f608[i + 0x1d]->mX, data_0210f608[i + 0x1d]->mY,
                             data_0210f608[0x1d]->mPriority - 2);
                v1->mUnk_34[i] = 0;
            }
        }
        if (v1->mUnk_34[i] == 0 || v1->mUnk_34[i] == 4) {
            n++;
        }
    }
    if (n >= 0xe) {
        v1->mUnk_00 = func_02048194;
    }
}
