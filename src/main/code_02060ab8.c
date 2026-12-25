#include "main/code_02060ab8.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0205febc.h"
#include "main/code_02061654.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020bd024[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct PictureFiles data_02112460[1];
struct PictureFiles data_021124c8[1];
struct PictureFiles data_02112530[1];

void func_02061590(void) {
    struct Unk02061590W *v1;
    s32 v2;
    s32 v3;
    struct Unk0206191cZ *v4;

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v2 = v1->mUnk_3c << 0xe;
    v3 = data_0207c53c[v2 / 0x18 + 0x4000 >> 4].mUnk_00[0] * 0x84;
    v1->mUnk_1c->mY = v1->mUnk_38 + 0x48 - v3 / 0x1000;
    v1->mUnk_20->mY = v1->mUnk_1c->mY;
    if (v1->mUnk_3c != 0x18) {
        return;
    }
    v1->mUnk_3c = 0;
    v4 = v1->mUnk_24;
    v4->mUnk_30 = v4->mUnk_30 + 1;
    v1->mUnk_00 = func_020614ec;
}

void func_020614ec(void) {
    struct Unk02061590W *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    if (v1->mUnk_24->mUnk_24 == 0) {
        return;
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v2 = v1->mUnk_3c << 0xf;
    v3 = data_0207c53c[v2 / 8 >> 4].mUnk_00[0] << 2;
    v1->mUnk_1c->mY = v1->mUnk_38 + 0x48 + v3 / 0x1000;
    v1->mUnk_20->mY = v1->mUnk_1c->mY;
    if (v1->mUnk_3c == 8) {
        v1->mUnk_3c = 0;
        v1->mUnk_00 = func_020613f4;
    }
}

void func_020613f4(void) {
    struct Unk02061590W *v1;
    struct TouchState *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    if (v1->mUnk_24->mUnk_2c == 0) {
        v1->mUnk_34 = 0;
        v1->mUnk_2c = 0;
        return;
    }
    v3 = v1->mUnk_1c;
    v4 = v3->mX - v2->mX;
    v5 = v3->mY - v2->mY;
    if (v4 * v4 + v5 * v5 > 0x10) {
        v6 = FX_Atan2Idx(v5, v4);
        if (v1->mUnk_34 == 0) {
            v1->mUnk_34 = 1;
        } else {
            v7 = v6 - v1->mUnk_30;
            if (v7 > 0x8000) {
                v1->mUnk_2c = v1->mUnk_2c + (v7 - 0x10000);
            } else if (v7 < -0x8000) {
                v1->mUnk_2c = v1->mUnk_2c + (v7 + 0x10000);
            } else {
                v1->mUnk_2c = v1->mUnk_2c + v7;
            }
        }
        v8 = v1->mUnk_2c;
        if (v8 < 0) {
            v8 = -v8;
        }
        if (v8 > 0xe000) {
            v1->mUnk_24->mUnk_48 = 1;
            v1->mUnk_00 = func_02061374;
        }
        v1->mUnk_30 = v6;
        return;
    }
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
}

void func_02061374(void) {
    struct Unk02061590W *v1;
    struct Unk0206191cZ *v2;
    struct Unk0206191cZ *v3;

    v1 = GetCurrentTask();
    if (GetClockState() == 0) {
        return;
    }
    v2 = v1->mUnk_24;
    if (v2->mUnk_2c != 0) {
        return;
    }
    if (v2->mUnk_48 == 1) {
        PlaySoundEffect(0x1b);
        v1->mUnk_24->mUnk_48 = 2;
    }
    v1->mUnk_1c->mPriority = 0x14;
    v1->mUnk_20->mPriority = 0x15;
    v3 = v1->mUnk_24;
    v3->mUnk_3c = v3->mUnk_3c - 0xa;
    v1->mUnk_00 = func_020612c8;
}

void func_020612c8(void) {
    struct Unk02061590W *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0206191cZ *v4;

    v1 = GetCurrentTask();
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v2 = v1->mUnk_1c;
    v2->mY = v2->mY - 4;
    v1->mUnk_20->mY = v1->mUnk_1c->mY;
    v3 = v1->mUnk_3c * 0x1f;
    v1->mUnk_1c->mAlpha = 0x1f - v3 / 0x10;
    v1->mUnk_20->mAlpha = 0;
    if (v1->mUnk_3c != 0x10) {
        return;
    }
    v4 = v1->mUnk_24;
    if (v4->mUnk_48 == 2) {
        v4->mUnk_40 = v4->mUnk_40 - 1;
        v1->mUnk_24->mUnk_48 = 0;
    }
    v1->mUnk_00 = func_020612bc;
}

void func_020612bc(void) {
    GetCurrentTask();
}

void func_02061218(void) {
    struct Unk02060fd0V *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    for (v2 = 0, v3 = 0x70; v2 < 3; v2++) {
        v1->mUnk_1c[v2] = CreatePicture(1, &data_021125dc, v2 != 2 ? 3 : 4, -1, 0);
        v1->mUnk_1c[v2]->mX = v3;
        v1->mUnk_1c[v2]->mY = 0xa0;
        v1->mUnk_1c[v2]->mPriority = 0x19;
        v3 += 0x10;
    }
    v1->mUnk_00 = func_02060fd0;
}

void func_02060fd0(void) {
    struct Unk02060fd0V *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0206191cZ *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;

    v1 = GetCurrentTask();
    v2 = 0;
    v3 = v1->mUnk_28->mUnk_24;
    if (v3 == 0) {
        return;
    }
    if ((v3 & 2) != 0) {
        if (v1->mUnk_30 == 0) {
            v1->mUnk_1c[2]->mAlpha = v2;
            v1->mUnk_1c[1]->mAlpha = v1->mUnk_1c[2]->mAlpha;
            v1->mUnk_1c[0]->mAlpha = v1->mUnk_1c[1]->mAlpha;
            v1->mUnk_30 = 1;
            SetPictureCell(v1->mUnk_28->mUnk_20, 0x23);
        }
    } else if (v1->mUnk_30 == 1) {
        v1->mUnk_1c[2]->mAlpha = 0x1f;
        v1->mUnk_1c[1]->mAlpha = v1->mUnk_1c[2]->mAlpha;
        v1->mUnk_1c[0]->mAlpha = v1->mUnk_1c[1]->mAlpha;
        v1->mUnk_30 = v2;
        SetPictureCell(v1->mUnk_28->mUnk_20, 0x22);
    }
    v4 = v1->mUnk_2c;
    v5 = v1->mUnk_28->mUnk_3c;
    if (v5 > v4) {
        if (v5 - v4 >= 0x14) {
            v1->mUnk_2c = v4 + 0xa;
        }
        v2 = 1;
        v1->mUnk_2c = v1->mUnk_2c + 1;
    } else if (v5 < v4) {
        if (v5 - v4 <= -0x14) {
            v1->mUnk_2c = v4 - 0xa;
        }
        v2 = 1;
        v1->mUnk_2c = v1->mUnk_2c - 1;
    }
    if (v2 != 1) {
        return;
    }
    v6 = v1->mUnk_28;
    v7 = v1->mUnk_2c;
    v8 = v6->mUnk_38;
    v9 = (v7 < v8 && v6->mUnk_3c < v8) ? 0xe : 4;
    v10 = v7 / 0x64;
    if (v10 == 0) {
        SetPictureCell(v1->mUnk_1c[0], 3);
    } else {
        SetPictureCell(v1->mUnk_1c[0], v9 + v10);
    }
    v11 = v1->mUnk_2c;
    v12 = v11 % 0x64;
    v13 = v12 / 0xa;
    if (v13 == 0 && v11 < 0xa) {
        SetPictureCell(v1->mUnk_1c[1], 3);
    } else {
        SetPictureCell(v1->mUnk_1c[1], v9 + v13);
    }
    v14 = v1->mUnk_2c;
    SetPictureCell(v1->mUnk_1c[2], v9 + v14 % 0xa);
    PlaySoundEffect(0x70);
}

void func_02060f74(void) {
    struct Unk0206191cZ *v1;
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_021125dc, 0, -1, 0x1000);
    v2->mX = v1->mUnk_28;
    v2->mY = v1->mUnk_2a;
    v2->mPriority = 0x16;
    v1->mUnk_30 = v1->mUnk_30 + 1;
}

void func_02060ee0(void) {
    struct Unk0202f834Z *v1;

    v1 = GetCurrentTask();
    data_021123f4 = 0;
    func_02060de0();
    func_02060d5c();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(func_02060ccc, 0x10);
    v1->mUpdateCallback = func_02060ea4;
    v1->mExitCallback = func_02060e88;
    SetDisplaysOn(1);
}

void func_02060ea4(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_021123f4;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_021123f4 = 0;
    }
}

void func_02060e88(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_02060d28();
}

s32 func_02060de0(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 4, data_020bd024);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02060d5c(void) {
    struct PictureFileNames b0[3] = {
        {{0, 0, "data/yama/sp/MG032_sp00.NCBR", "data/yama/sp/MG032_sp00.NCER", "data/yama/sp/MG032_sp00.NANR",
          "data/yama/sp/MG032_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG032_sp10.NCBR", "data/yama/sp/MG032_sp10.NCER", "data/yama/sp/MG032_sp10.NANR",
          "data/yama/sp/MG032_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&b0[0], &data_021123f8);
    LoadPictureFiles(&b0[1], data_02112460);
    LoadPictureFiles(&b0[2], data_021124c8);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(2, data_02112530);
}

void func_02060d28(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_021123f8;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02060ccc(void) {
    void (**v1)();
    struct CookingState *v2;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    if (v2->mCookMode == 4) {
        v2->mStage.mStageCount = 5;
    }
    PrintStepTitle(data_02112530);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    func_02060ab8();
    *v1 = func_020606c8;
}

void func_02060ab8(void) {
    struct Unk02060ab8Y *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct RandomState *v4;
    struct Unk0210bc6c *v5;
    struct RandomState *v6;
    u16 v7;
    struct RandomState *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, data_021124c8, 2, -1, 0);
    v2->mX = 0x80;
    v2->mY = 0x60;
    v2->mPriority = 0x16;
    v1->mFinishPicture = CreatePicture(1, data_02112460, 0, -1, 2);
    v1->mFinishPicture->mX = 0x80;
    v1->mFinishPicture->mY = 0x60;
    v1->mFinishPicture->mPriority = 0x15;
    v1->mPanPicture = CreatePicture(1, &data_021123f8, 1, -1, 0);
    v1->mPanPicture->mX = 0x80;
    v1->mPanPicture->mY = 0x60;
    v1->mPanPicture->mPriority = 0x14;
    for (v3 = 0; v3 < 0x10; v3++) {
        v4 = GetRandomState();
        v4->mValue = v4->mMultiplier * v4->mValue + v4->mIncrement;
        v5 = CreatePicture(1, data_02112460, 0, (u16) (((v4->mValue >> 0x10) * 3) >> 0x10), 0);
        v6 = GetRandomState();
        v6->mValue = v6->mMultiplier * v6->mValue + v6->mIncrement;
        v7 = ((v6->mValue >> 0x10) * 0xffff) >> 0x10;
        v8 = GetRandomState();
        v8->mValue = v8->mMultiplier * v8->mValue + v8->mIncrement;
        v9 = (u16) (((v8->mValue >> 0x10) * 0x28) >> 0x10) + 0x10;
        v10 = v9 * ((s16 *) data_0207c53c)[v7 >> 4 << 1];
        v5->mX = v10 / 0x1000 + 0x80;
        v11 = v9 * ((s16 *) data_0207c53c)[(v7 >> 4 << 1) + 1];
        v12 = v11 / 0x1000 + 0x60;
        v5->mY = v12;
        v5->mPriority = 0xf;
    }
}
