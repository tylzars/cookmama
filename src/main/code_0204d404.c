#include "main/code_0204d404.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204c744.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020ba808 data_020ba808[13] = {
    {0, 73, 36}, {0, 30, 37}, {0, 60, 36}, {0, 60, 37}, {0, 60, 36}, {1, 74, 37}, {0, 60, 36},
    {0, 74, 37}, {1, 30, 37}, {0, 30, 37}, {0, 30, 36}, {0, 30, 37}, {0, 74, 37},
};

struct PictureFiles data_02110190;
s32 data_021102c8;
struct Unk021102ccB data_021102cc;
struct Unk0211031c data_0211031c;

u8 data_020ba508[32] = "data/com/bg/MG_bg00_a01b.NCLR";
struct StageProgress *data_021100cc;
struct PictureFiles data_02110128;
struct PictureFiles data_021101f8;
struct PictureFiles data_02110260;

void func_0204ddb8(void) {
    struct Unk0204ddb8Z *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    v1 = GetCurrentTask();
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v2 = v1->mUnk_1c;
    if (v2 % 3 != 0) {
        return;
    }
    v3 = data_0211031c.mUnk_00[v1->mUnk_1e];
    v3->mAlpha = v3->mAlpha - 1;
    if (data_020ba808[data_021102c8].mUnk_00 == 1) {
        v4 = data_0211031c.mUnk_00[v1->mUnk_1e + 3];
        v4->mAlpha = v4->mAlpha - 1;
    }
    if (data_0211031c.mUnk_00[v1->mUnk_1e]->mAlpha == 0) {
        v1->mUnk_10 = 1;
    }
}

void func_0204dba4(void) {
    struct Unk0204dba4Z *v1;
    s16 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = ABS(v1->mUnk_26) * 0x64;
    v1->mUnk_28++;
    if (v1->mUnk_28 < 0x14) {
        for (v3 = 0; v3 < 0xa; v3++) {
            data_021102cc.mUnk_00[v3].mUnk_06 += 2;
            if (v1->mUnk_24 == 0) {
                data_021102cc.mUnk_00[v3].mUnk_04 = data_021102cc.mUnk_00[v3].mUnk_04 - v2 >= 0
                                                        ? (u16) (data_021102cc.mUnk_00[v3].mUnk_04 - v2)
                                                        : (u16) (0xffff - data_021102cc.mUnk_00[v3].mUnk_04);
                data_021102cc.mUnk_00[v3].mUnk_00->mX =
                    data_021102cc.mUnk_00[v3].mUnk_06 *
                        data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v3].mUnk_04 >> 4) * 2 + 1] / 0x1000 +
                    0x80;
                data_021102cc.mUnk_00[v3].mUnk_00->mY =
                    data_021102cc.mUnk_00[v3].mUnk_06 *
                        data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v3].mUnk_04 >> 4) * 2] / 0x1000 +
                    0x60;
            } else {
                data_021102cc.mUnk_00[v3].mUnk_04 = v2 + data_021102cc.mUnk_00[v3].mUnk_04 <= 0xffff
                                                        ? (u16) (v2 + data_021102cc.mUnk_00[v3].mUnk_04)
                                                        : (u16) (v2 + data_021102cc.mUnk_00[v3].mUnk_04 - 0xffff);
                data_021102cc.mUnk_00[v3].mUnk_00->mX =
                    data_021102cc.mUnk_00[v3].mUnk_06 *
                        data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v3].mUnk_04 >> 4) * 2 + 1] / 0x1000 +
                    0x80;
                data_021102cc.mUnk_00[v3].mUnk_00->mY =
                    data_021102cc.mUnk_00[v3].mUnk_06 *
                        data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v3].mUnk_04 >> 4) * 2] / 0x1000 +
                    0x60;
            }
            if (v1->mUnk_2c == 0) {
                PlacePicture(data_0211031c.mUnk_00[v3 + 0x12], data_021102cc.mUnk_00[v3].mUnk_00->mX,
                             data_021102cc.mUnk_00[v3].mUnk_00->mY, data_021102cc.mUnk_00[v3].mUnk_00->mPriority + 1);
                data_0211031c.mUnk_00[v3 + 0x12]->mAngle = data_021102cc.mUnk_00[v3].mUnk_04;
            }
        }
        return;
    }
    v1->mUnk_10 = 1;
}

static inline u16 func_0204da2c_inline(u16 a0) {
    struct RandomState *v1;

    v1 = GetRandomState();
    v1->mValue = v1->mMultiplier * v1->mValue + v1->mIncrement;
    if (a0 == 0) {
        return v1->mValue >> 0x10;
    }
    return ((v1->mValue >> 0x10) * a0) >> 0x10;
}

void func_0204da2c(void) {
    struct Unk02032464Z *v1;
    s32 v2;
    u16 v3;
    u16 v4;
    s16 v5;
    s16 v6;

    v1 = GetCurrentTask();
    for (v2 = 0; v2 <= v1->mHeatLevel; v2++) {
        if (IsPictureAnimFinished(data_0211031c.mUnk_00[v2 + 7]) != 0 && func_0204da2c_inline(0xa) == 0) {
            SetPictureAnim(data_0211031c.mUnk_00[v2 + 7], func_0204da2c_inline(2));
            do {
                v3 = func_0204da2c_inline(0x8c) + 0x3a;
                v4 = func_0204da2c_inline(0x8c) + 0x1a;
                data_0211031c.mUnk_00[v2 + 7]->mX = v3;
                data_0211031c.mUnk_00[v2 + 7]->mY = v4;
                v5 = data_0211031c.mUnk_00[v2 + 7]->mX - 0x80;
                v6 = data_0211031c.mUnk_00[v2 + 7]->mY - 0x60;
            } while (v5 * v5 + v6 * v6 > 0x1081);
        }
    }
}

void func_0204d9e8(void) {
    struct Unk0204d9e8Z *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (v1->mUnk_30 == 0) {
        func_0204da2c();
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_0204d90c(void) {
    struct Unk02008cf8B *v1;
    struct CookingState *v2;
    s32 v3;
    struct StageProgress *v4;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    data_021100c8 = v2;
    v3 = v2->mUnk_14;
    if (v3 >= 6) {
        v3 = 5;
    }
    data_021100d0 = v3;
    if (v2->mCookMode == 4) {
        data_021100d0 = 3;
    }
    v4 = &v2->mStage;
    data_021100cc = v4;
    v4->mStageCount = 7;
    func_0204d828();
    func_0204d77c();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(0);
    AddTask(func_0204d630, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_0204d8d0;
    SetDisplaysOn(1);
}

void func_0204d8d0(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0xb; v1++) {
        data_021100fc[v1] = 0;
    }
    func_0204d748();
}

s32 func_0204d828(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg00_a01b.NCGR", 0, "data/com/bg/MG_bg00_a01b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, data_020ba508);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0204d77c(void) {
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/tonaki/obj/MG045_sp00.NCBR", "data/tonaki/obj/MG045_sp00.NCER", "data/tonaki/obj/MG045_sp00.NANR",
          "data/tonaki/obj/MG045_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG045_sp10.NCBR", "data/tonaki/obj/MG045_sp10.NCER", "data/tonaki/obj/MG045_sp10.NANR",
          "data/tonaki/obj/MG045_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&b0[1], 0x18, data_020ba4cc[data_021100d0].mUnk_04);
    LoadPictureFiles(&b0[0], &data_02110128);
    LoadPictureFiles(&b0[1], &data_02110190);
    LoadPictureFiles(&b0[2], &data_021101f8);
    LoadPictureFiles(&b0[3], &data_02110260);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_0204d748(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02110128;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0204d630(void) {
    s32 v4;
    struct Unk0204cec4W *v5;
    struct Unk0204d630Z *v1;
    s32 v3;
    struct CookingState *v2;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    func_0204d5ec();
    func_0204d404();
    v3 = data_020ba4cc[data_021100d0].mUnk_00;
    v4 = 0;
    if (v3 > 0) {
        v5 = data_021100d4;
        do {
            v5->mUnk_0c[0] = 0;
            v5->mUnk_0c[1] = 0;
            v5->mUnk_10 = 0;
            v5->mUnk_00 = 0;
            v4++;
            v5->mUnk_0a = 0;
            v5++;
        } while (v4 < v3);
    }
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    v1->mUnk_30 = 0;
    AddTask(InitClock, 0x15);
    SetClockState(0);
    if (v2->mCookMode != 4) {
        SetClockFrameCount(data_020ba4cc[data_021100d0].mUnk_08);
    } else {
        SetClockFrameCount(0x1324);
    }
    func_0206d550(0x2d, data_020ba4cc[data_021100d0].mUnk_02);
    v1->mUnk_00 = func_0204d600;
}

void func_0204d600(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = func_0204cec4;
}

s32 func_0204d5ec(void) {
    return PrintStepTitle(&data_02110260);
}

void func_0204d404(void) {
    s32 v1;
    s16 v2;

    GetCurrentTask();
    v2 = 0x60 - (data_020ba4cc[data_021100d0].mUnk_00 - 1) * 0x19;
    for (v1 = 0; v1 < data_020ba4cc[data_021100d0].mUnk_00; v1++) {
        data_021100fc[v1 + 8] = CreatePicture(1, &data_02110190, 0, -1, 0);
        PlacePicture(data_021100fc[v1 + 8], 0x80, v2 + v1 * 0x28, 0x14 - v1 * 2);
        data_021100fc[v1] = CreatePicture(1, &data_02110190, 0x10, -1, 0);
        PlacePicture(data_021100fc[v1], 0x80, v2 + v1 * 0x28, 0x13 - v1 * 2);
    }
    data_021100fc[0xa] = CreatePicture(1, &data_02110128, 0, -1, 0);
    PlacePicture(data_021100fc[0xa], 0x80, 0x60, 0x1e);
    for (v1 = 0; v1 < 6; v1++) {
        data_021100fc[v1 + 2] = CreatePicture(1, &data_02110128, 1, -1, v1 % 2 == 0 ? (u16) 0 : (u16) 0x10);
        PlacePicture(data_021100fc[v1 + 2], -0x64, 0x60, 0x1e);
    }
}
