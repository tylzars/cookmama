#include "main/code_02059c34.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020546d8.h"
#include "main/code_020552c0.h"
#include "main/code_020590d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 data_02111cec;
struct Unk020bc3f8 *data_02111cf0;

s32 data_020bc168[7] = {0x1e, 0x23, 0x28, 0x2d, 0xf, 0xc, 0xa};
char data_02111bf8[32];
struct PictureFiles data_02111c18;
struct PictureFiles data_02111c80;

void func_0205a794(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    if (v1->mUnk_30 == 1 && data_02111cec == 0x11) {
        v2 = 4;
    } else {
        v3 = v1->mUnk_34;
        v2 = v3 < 8 ? 1 : v3 < 0x10 ? 2 : 3;
    }
    v1->mUnk_1c = CreatePicture(1, &data_02111d5c, v2, -1, 1);
    v1->mUnk_1c->mX = v1->mUnk_24;
    v1->mUnk_1c->mY = v1->mUnk_26;
    v1->mUnk_1c->mPriority = 0x3c - v1->mUnk_30;
    v4 = data_02111cec;
    switch (v4) {
        case 2:
            func_0205a618();
            break;
        case 0xf:
            func_0205a54c();
            break;
        case 5:
            func_0205a448();
            break;
        case 7:
            func_0205a37c();
            break;
        case 0x12:
            func_0205a2c4();
            break;
    }
    v1->mUnk_00 = func_0205a720;
}

void func_0205a720(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;

    v1 = GetCurrentTask();
    v1->mUnk_38 = v1->mUnk_38 + 1;
    if (v1->mUnk_38 > 4) {
        func_0205a6c0();
        v1->mUnk_00 = func_0205a6b4;
        v1->mUnk_38 = 0;
        return;
    }
    v2 = data_02111cec;
    if (v2 == 1) {
        return;
    }
    if (v2 == 0xc) {
        return;
    }
    if (v2 != 0x11) {
        v3 = v1->mUnk_1c;
        v3->mX = v3->mX + 4;
    }
}

void func_0205a6c0(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = 0;
    if (v1->mUnk_30 == 1) {
        if (data_02111cec == 0x11) {
            return;
        }
        v2 = 3;
    }
    v3 = v1->mUnk_34;
    if (v3 >= 8) {
        v2 = v3 < 0x10 ? v2 + 1 : v2 + 2;
    }
    SetPictureAnim(v1->mUnk_1c, v2);
}

void func_0205a6b4(void) {
    GetCurrentTask();
}

void func_0205a618(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = GetCurrentTask();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x70) {
        v3 = v2 * 0x924;
        v1->mUnk_1c->mScaleY = v3 / 0x70 + 0x6db;
        v4 = v1->mUnk_1c;
        v4->mScaleX = v4->mScaleY;
        return;
    }
    v1->mUnk_1c->mScaleY = 0x1000;
    v5 = v1->mUnk_1c;
    v5->mScaleX = v5->mScaleY;
}

void func_0205a54c(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;

    v1 = GetCurrentTask();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x18) {
        v3 = v2 << 0xb;
        v1->mUnk_1c->mScaleY = v3 / 0x18 + 0x800;
        v4 = v1->mUnk_1c;
        v4->mScaleX = v4->mScaleY;
        return;
    }
    if (v2 >= 0x28) {
        v5 = v2 - 0x28 << 0xb;
        v1->mUnk_1c->mScaleY = 0x1000 - v5 / 0x18;
        v6 = v1->mUnk_1c;
        v6->mScaleX = v6->mScaleY;
        return;
    }
    v1->mUnk_1c->mScaleY = 0x1000;
    v7 = v1->mUnk_1c;
    v7->mScaleX = v7->mScaleY;
}

void func_0205a448(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct RandomState *v7;
    s32 v8;
    struct Unk0210bc6c *v9;

    v1 = GetCurrentTask();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 8) {
        v3 = v2 * 0x333;
        v1->mUnk_1c->mScaleY = v3 / 8 + 0xccc;
        v4 = v1->mUnk_1c;
        v4->mScaleX = v4->mScaleY;
        return;
    }
    if (v2 >= 0x28) {
        v5 = (v2 - 0x28) * 0x333;
        v1->mUnk_1c->mScaleY = 0x1000 - v5 / 8;
        v6 = v1->mUnk_1c;
        v6->mScaleX = v6->mScaleY;
        return;
    }
    v7 = GetRandomState();
    v7->mValue = v7->mMultiplier * v7->mValue + v7->mIncrement;
    v8 = (u16) ((u32) ((v7->mValue >> 0x10) * 2) >> 0x10) << 0xc;
    v1->mUnk_1c->mScaleY = 0x1000 - v8 / 0x14;
    v9 = v1->mUnk_1c;
    v9->mScaleX = v9->mScaleY;
}

void func_0205a37c(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;

    v1 = GetCurrentTask();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x20) {
        v3 = v2 * 0x4cc;
        v1->mUnk_1c->mScaleY = v3 / 0x20 + 0xb33;
        v4 = v1->mUnk_1c;
        v4->mScaleX = v4->mScaleY;
        return;
    }
    if (v2 >= 0x30) {
        v5 = (v2 - 0x30) * 0x333;
        v1->mUnk_1c->mScaleY = 0x1000 - v5 / 0x10;
        v6 = v1->mUnk_1c;
        v6->mScaleX = v6->mScaleY;
        return;
    }
    v1->mUnk_1c->mScaleY = 0x1000;
    v7 = v1->mUnk_1c;
    v7->mScaleX = v7->mScaleY;
}

void func_0205a2c4(void) {
    struct Unk0205a794Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = data_02111cf0->mUnk_0c * v1->mUnk_30;
    if (v2 <= 0x20) {
        v3 = v2 * 0x555;
        v1->mUnk_1c->mScaleX = v3 / 0x18 + 0xaaa;
        return;
    }
    if (v2 < 0x38) {
        v1->mUnk_1c->mScaleX = 0x1000;
        return;
    }
    v4 = (v2 - 0x40) * 0xaaa;
    v1->mUnk_1c->mScaleX = 0x1000 - v4 / 0x18;
}

void func_0205a230(void) {
    struct Unk0202f834Z *v1;

    v1 = GetCurrentTask();
    data_02111bf4 = 0;
    func_0205a134();
    func_0205a0cc();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(func_0205a034, 0x10);
    v1->mUpdateCallback = func_0205a1f4;
    v1->mExitCallback = func_0205a1d8;
    SetDisplaysOn(1);
}

void func_0205a1f4(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02111bf4;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02111bf4 = 0;
    }
}

void func_0205a1d8(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_0205a098();
}

s32 func_0205a134(void) {
    s32 v2;
    s8 v3;
    s32 v4;
    struct BackgroundFileNames b0 = {
        {3, "data/yama/bg/MG_bg17_c00.NCGR", "data/yama/bg/MG_bg17_c00.NCLR", "data/yama/bg/MG_bg17_c00.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    v2 = GetCooking()->mUnk_14 >= 4;
    v3 = v2 + 0x30;
    b0.mSource.mCharsName[0x17] = v3;
    b0.mSource.mPaletteName[0x17] = v3;
    b0.mSource.mScreenMapName[0x17] = v3;
    LoadBackground(&b0, 0);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    v4 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v4;
    return v4;
}

void func_0205a0cc(void) {
    struct PictureFileNames b0 = {
        {0, 0, "data/yama/sp/MG017_sp00*.NCBR", "data/yama/sp/MG017_sp00.NCER", 0, "data/yama/sp/MG017_sp00.NCLR"}};

    LoadPictureFiles(&b0, &data_02111c18);
    CreateCookUPictures(0);
    LoadFontFiles(2, &data_02111c80);
    InitBubble(&data_02111c80);
}

void func_0205a098(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02111c18;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 2);
}

void func_0205a034(void) {
    struct Unk02059c34X *v1;
    s32 v2;

    v1 = GetCurrentTask();
    PrintStepTitle(&data_02111c80);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x12c);
    v2 = GetCooking()->mUnk_14;
    if (v2 > 6) {
        v2 = 0;
    }
    v1->mUnk_5c = data_020bc168[v2];
    func_02059e98();
    v1->mUnk_00 = func_02059e0c;
}

void func_02059e98(void) {
    struct Unk02059c34X *v1;
    s32 v2;

    v1 = GetCurrentTask();
    for (v2 = 0; v2 <= 1; v2++) {
        v1->mUnk_1c[v2] = CreatePicture(1, &data_02111c18, 0, -1, 0);
        v1->mUnk_1c[v2]->mX = v2 == 0 ? 0x36 : 0x66;
        v1->mUnk_1c[v2]->mY = 0x50;
        v1->mUnk_1c[v2]->mPriority = 0x32;
    }
    for (v2 = 0; v2 < 0xa; v2++) {
        v1->mUnk_1c[v2 + 2] = CreatePicture(1, &data_02111c18, (v2 + 1) % 0xa * 2 + 0xb, -1, 0);
        v1->mUnk_1c[v2 + 2]->mX = v2 % 3 * 0x20 + 0xa0;
        v1->mUnk_1c[v2 + 2]->mY = v2 / 3 * 0x20 + 0x30;
        v1->mUnk_1c[v2 + 2]->mPriority = 0x32;
    }
    v1->mUnk_4c = CreatePicture(1, &data_02111c18, 0x1f, -1, 0);
    v1->mUnk_4c->mX = 0xd0;
    v1->mUnk_4c->mY = 0x90;
    v1->mUnk_4c->mPriority = 0x32;
}

void func_02059e0c(void) {
    struct Unk02059c34X *v1 = GetCurrentTask();
    s32 v2;
    char *b0[5] = {"It takes$ %s minutes", "It takes$ %s minutes", "It takes$ %s minutes", "It takes$ %s minutes",
                   "It takes$ %s minutes"};

    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    v2 = GetLanguage();
    OS_SPrintf(data_02111bf8, b0[v2], FormatPaddedNumber(v1->mUnk_5c, 0));
    ShowBubble(data_02111bf8);
    v1->mUnk_00 = func_02059c34;
}

void func_02059c34(void) {
    struct Unk02059c34X *v1;
    s32 v3;
    s32 v7;

    v1 = GetCurrentTask();
    if (v1->mUnk_54 == 0) {
        for (v3 = 0; v3 < 0xa; v3++) {
            v7 = v3 + 2;
            if (IsPicturePressed(v1->mUnk_1c[v7], 0) != 0) {
                PlaySoundEffect(0x60);
                SetPictureCell(v1->mUnk_1c[v7], v1->mUnk_1c[v7]->mImageIndex + 1);
                v1->mUnk_50 = v1->mUnk_50 % 0xa * 0xa;
                v1->mUnk_50 += (v3 + 1) % 0xa;
                SetPictureCell(v1->mUnk_1c[0], v1->mUnk_50 / 0xa);
                SetPictureCell(v1->mUnk_1c[1], v1->mUnk_50 % 0xa);
                v1->mUnk_54++;
                v1->mUnk_58 = v7;
            }
        }
        if (v1->mUnk_54 == 0 && IsPicturePressed(v1->mUnk_4c, 0) != 0) {
            PlaySoundEffect(0x60);
            SetPictureCell(v1->mUnk_4c, v1->mUnk_4c->mImageIndex + 1);
            v1->mUnk_60 = 1;
        }
    } else {
        v1->mUnk_54++;
        if (v1->mUnk_54 == 8) {
            v1->mUnk_54 = 0;
            SetPictureCell(v1->mUnk_1c[v1->mUnk_58], v1->mUnk_1c[v1->mUnk_58]->mImageIndex - 1);
        }
    }
    if (GetClockState() != 2 && v1->mUnk_60 != 1) {
        return;
    }
    v1->mUnk_54 = 0;
    SetClockState(0);
    v1->mUnk_00 = func_02059b8c;
}
