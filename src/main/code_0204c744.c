#include "main/code_0204c744.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204ba60.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct CookingState *data_021100c8;
s32 data_021100d0;
struct Unk0210bc6c *data_021100fc[0xb];

struct Unk020b9ba8 data_020b9ba8[21] = {
    {2, {1}, {{0, -20}, {0, 25}}},
    {1, {0}, {0}},
    {1, {1}, {0}},
    {3, {1, 1}, {{0, -12}, {0, 12}}},
    {4, {1, 1, 1}, {{0, -24}, {0}, {0, 24}}},
    {2, {0, 1}, {0}},
    {3, {2, 3, 1}, {0}},
    {8, {0, 0, 0, 0, 0, 0, 4, 4}, {{40}, {24}, {8}, {-8}, {-24}, {-40}, {0, -16}}},
    {2, {0, 1}, {0}},
    {1, {0}, {0}},
    {2, {1, 1}, {{0}, {0, 24}}},
    {2, {1, 1}, {{0}, {0, 12}}},
    {1, {0}, {{-64}}},
    {6, {0}, {{72}, {48}, {24}, {0}, {-24}, {-48}}},
    {7, {2, 2, 2, 2, 2, 2, 2}, {{48}, {32}, {16}, {0}, {-16}, {-32}, {-48}}},
    {9, {0}, {{66}, {50}, {35}, {20}, {3}, {-10}, {-28}, {-44}, {-60}}},
    {2, {1, 1}, {{0, -24}, {0, 8}}},
    {10, {0}, {{-16, -16}, {16, -8}, {-20}, {20}, {-25, -8}, {23, 8}, {-20, 20}, {20, 20}, {-16, 24}, {12, 24}}},
    {4, {0, 0, 0, 4}, {{40}, {0}, {-40}}},
    {4, {0}, {{32}, {8}, {-16}, {-40}}},
    {5, {0, 0, 0, 0, 4}, {{48}, {16}, {-16}, {-48}}},
};
u8 data_020ba28c[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct Unk0204cec4T data_020ba4cc[6] = {{1, 4, 10, 20, 2880}, {1, 8, 11, 10, 3360}, {1, 5, 12, 15, 2700},
                                        {1, 6, 13, 10, 2520}, {1, 5, 14, 15, 2700}, {1, 8, 15, 10, 3360}};
struct PictureFiles data_0210fff8;
struct PictureFiles data_02110060;
struct Unk0204cec4W data_021100d4[2];

void func_0204cec4(void) {
    struct Unk0204cec4Z *v1;
    struct TouchState *v2;
    struct CookingState *v3;
    s32 v4;
    s32 v5;
    struct Unk0204cec4W *v6;
    s32 v12;
    s32 v13;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v20;
    s32 v21;
    s32 v22;
    struct Unk0210bc6c *v23;
    struct Unk0210bc6c *v24;
    s32 v25;
    s32 v26;
    struct Unk0204cec4U *v27;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    if (v1->mUnk_2e >= data_020ba4cc[data_021100d0].mUnk_02 && data_021100c8->mCookMode != 4) {
        RecordStepResultWrapper(0);
        SetClockState(0);
        v1->mUnk_00 = func_0204c9b8;
        return;
    }
    if (v1->mUnk_30 == 0 && GetClockState() == 2) {
        v3 = data_021100c8;
        if (v3->mCookMode == 4) {
            v3->mStage.mPoints = v1->mUnk_2e;
            data_021100c8->mStage.mOutcome = 1;
            RecordStepResultWrapper(0);
        } else {
            v4 = data_020ba4cc[data_021100d0].mUnk_02;
            if (v1->mUnk_2e >= v4 / 2) {
                RecordStepResultWrapper(1);
            } else {
                RecordStepResultWrapper(2);
            }
        }
        SetClockState(0);
        v1->mUnk_00 = func_0204c9b8;
        return;
    }
    for (v5 = 0; v5 < data_020ba4cc[data_021100d0].mUnk_00; v5++) {
        v6 = &data_021100d4[v5];
        if ((v6->mUnk_00 & 8) != 0) {
            break;
        }
        if (IsPicturePressed(data_021100fc[v5 + 8], 0) != 0) {
            v1->mUnk_2c = v5;
            PlaySoundEffect(0x77);
            v1->mUnk_28 = v2->mX;
            v1->mUnk_24 = v1->mUnk_24 | 1;
            v6->mUnk_0c[v6->mUnk_0a ^ 1] = v6->mUnk_0c[v6->mUnk_0a ^ 1] + 2;
            v12 = data_020ba4cc[data_021100d0].mUnk_06 << 1;
            if (v6->mUnk_0c[v6->mUnk_0a ^ 1] > v12) {
                v6->mUnk_0c[data_021100d4[(s16) v1->mUnk_2c].mUnk_0a ^ 1] = v12;
            }
            for (v13 = 0; v13 < 2; v13++) {
                SetPictureAnim(data_021100fc[v6->mUnk_10 + 2], 0);
                PlacePicture(data_021100fc[v6->mUnk_10 + 2], data_021100fc[v5 + 8]->mX, data_021100fc[v5 + 8]->mY,
                             0x15);
                v6->mUnk_10 = (v6->mUnk_10 + 1) % 6;
            }
        }
    }
    v16 = v1->mUnk_24;
    if ((v16 & 1) == 0) {
        return;
    }
    if (v2->mTouch != 1) {
        v1->mUnk_24 = v16 & 0xfffe;
        return;
    }
    v17 = v1->mUnk_28;
    v18 = v2->mX;
    if (v17 + 0xa >= v18 || data_021100fc[v1->mUnk_2c + 8]->mX > 0x80) {
        if (v18 >= v17 - 0xa) {
            return;
        }
        if (data_021100fc[v1->mUnk_2c + 8]->mX < 0x80) {
            return;
        }
    }
    PlaySoundEffect(0x34);
    v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
    data_021100d4[(s16) v1->mUnk_2c].mUnk_00 |= 8;
    v20 = v2->mX;
    v21 = v1->mUnk_28 + 0xa;
    if (v21 < v20) {
        data_021100d4[(s16) v1->mUnk_2c].mUnk_08 = 4;
    } else {
        data_021100d4[(s16) v1->mUnk_2c].mUnk_08 = 2;
    }
    v22 = v1->mUnk_2c;
    if (data_021100d4[(s16) v22].mUnk_08 == 4) {
        v23 = data_021100fc[v22 + 8];
        if (v23->mX == 0x80) {
            SetPictureAnim(v23, 0);
        } else {
            SetPictureAnim(v23, 3);
        }
    } else {
        v24 = data_021100fc[v22 + 8];
        if (v24->mX == 0x80) {
            SetPictureAnim(v24, 2);
        } else {
            SetPictureAnim(v24, 1);
        }
    }
    v25 = v1->mUnk_2c;
    v26 =
        data_021100d4[v25].mUnk_08 == 2
            ? (data_021100d4[v25].mUnk_0c[data_021100d4[v25].mUnk_0a] / data_020ba4cc[data_021100d0].mUnk_06 << 2) + 6
            : (data_021100d4[v25].mUnk_0c[data_021100d4[v25].mUnk_0a] / data_020ba4cc[data_021100d0].mUnk_06 << 2) + 4;
    SetPictureAnim(data_021100fc[v25], v26);
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v27 = (struct Unk0204cec4U *) AddTask(func_0204cc40, 0x15);
    v27->mUnk_24 = v1->mUnk_2c;
    v27->mUnk_1c = &v1->mUnk_24;
    v27->mUnk_20 = &v1->mUnk_2e;
    v27->mUnk_28 = &v1->mUnk_30;
}

void func_0204cc40(void) {
    struct Unk0204c9ecZ *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    data_021100d4[(s16) v1->mUnk_24].mUnk_04++;
    data_021100fc[v1->mUnk_24 + 8]->mX += data_021100d4[(s16) v1->mUnk_24].mUnk_08 == 4 ? 2 : -2;
    data_021100fc[v1->mUnk_24]->mX = data_021100fc[v1->mUnk_24 + 8]->mX;
    v2 = v1->mUnk_24;
    if (data_021100d4[v2].mUnk_04 == 0xc) {
        SetPictureAnim(
            data_021100fc[v2],
            data_021100d4[v2].mUnk_08 == 2
                ? (data_021100d4[v2].mUnk_0c[data_021100d4[v2].mUnk_0a ^ 1] / data_020ba4cc[data_021100d0].mUnk_06
                   << 2) +
                      7
                : (data_021100d4[v2].mUnk_0c[data_021100d4[v2].mUnk_0a ^ 1] / data_020ba4cc[data_021100d0].mUnk_06
                   << 2) +
                      5);
    }
    if (data_021100d4[(s16) v1->mUnk_24].mUnk_04 <= 0x1e) {
        return;
    }
    data_021100d4[(s16) v1->mUnk_24].mUnk_04 = 0;
    data_021100d4[(s16) v1->mUnk_24].mUnk_0a ^= 1;
    data_021100d4[(s16) v1->mUnk_24].mUnk_0c[data_021100d4[(s16) v1->mUnk_24].mUnk_0a ^ 1]++;
    v3 = data_020ba4cc[data_021100d0].mUnk_06 * 2;
    if (data_021100d4[(s16) v1->mUnk_24].mUnk_0c[data_021100d4[(s16) v1->mUnk_24].mUnk_0a ^ 1] > v3) {
        data_021100d4[(s16) v1->mUnk_24].mUnk_0c[data_021100d4[(s16) v1->mUnk_24].mUnk_0a ^ 1] = v3;
    }
    if (data_021100d4[(s16) v1->mUnk_24].mUnk_0c[0] >= v3 && data_021100d4[(s16) v1->mUnk_24].mUnk_0c[1] >= v3) {
        v1->mUnk_00 = func_0204c9ec;
        return;
    }
    *v1->mUnk_28 = *v1->mUnk_28 - 1;
    data_021100d4[(s16) v1->mUnk_24].mUnk_00 &= 0xfff7;
    v1->mUnk_10 = 1;
}

void func_0204c9ec(void) {
    struct Unk0204c9ecZ *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s16 v5;
    s32 v6;
    s16 *v7;
    s32 v8;
    s32 v9;
    s16 *v10;

    v1 = GetCurrentTask();
    v2 = data_020ba4cc[data_021100d0].mUnk_00 - 1;
    v3 = data_021100fc[v1->mUnk_24 + 8];
    v3->mY = v3->mY - 5;
    v4 = data_021100fc[v1->mUnk_24];
    v4->mY = v4->mY - 5;
    v5 = 0x60 - v2 * 0x19;
    v6 = v1->mUnk_24 + 8;
    if (data_021100fc[v6]->mY >= -0x32) {
        return;
    }
    FreePictureAndClearPointer(&data_021100fc[v6]);
    FreePictureAndClearPointer(&data_021100fc[v1->mUnk_24]);
    v7 = v1->mUnk_20;
    *v7 = *v7 + 1;
    if (*v1->mUnk_20 < data_020ba4cc[data_021100d0].mUnk_02 || data_021100c8->mCookMode == 4) {
        data_021100fc[v1->mUnk_24 + 8] = CreatePicture(1, &data_02110190, 0, -1, 0);
        v8 = v1->mUnk_24;
        PlacePicture(data_021100fc[v8 + 8], 0x80, (s16) (v5 + v8 * 0x28), (s16) (0x14 - (v8 << 1)));
        data_021100fc[v1->mUnk_24] = CreatePicture(1, &data_02110190, 0x10, -1, 0);
        v9 = v1->mUnk_24;
        PlacePicture(data_021100fc[v9], 0x80, (s16) (v5 + v9 * 0x28), (s16) (0x13 - (v9 << 1)));
    }
    data_021100d4[(s16) v1->mUnk_24].mUnk_0c[0] = 0;
    data_021100d4[(s16) v1->mUnk_24].mUnk_0c[1] = 0;
    data_021100d4[(s16) v1->mUnk_24].mUnk_10 = 0;
    data_021100d4[(s16) v1->mUnk_24].mUnk_0a = 0;
    data_021100d4[(s16) v1->mUnk_24].mUnk_00 = 0;
    func_0206ce88();
    v10 = v1->mUnk_28;
    *v10 = *v10 - 1;
    v1->mUnk_10 = 1;
}

void func_0204c9b8(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_0204c8dc(void) {
    struct Unk0204c8dcZ *v1;

    v1 = GetCurrentTask();
    func_0204c7f8();
    func_0204c778();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    PrintStepTitle(&data_02110060);
    v1->mUnk_30 = 0;
    v1->mUnk_3c = 0;
    v1->mUnk_3a = 0;
    data_0210fec0 = data_020b9ba8;
    AddTask(InitClock, 0x15);
    SetClockState(0);
    SetClockFrameCount(0x190);
    RequestNextScene(0);
    AddTask(func_0204c70c, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_0204c8a0;
    SetDisplaysOn(1);
}

void func_0204c8a0(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x16; v1++) {
        data_0210fed0[v1] = 0;
    }
    func_0204c744();
}

s32 func_0204c7f8(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, data_020ba28c);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0204c778(void) {
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG014_sp11.NCGR", 0, "data/tonaki/obj/MG014_sp11.NCER", "data/tonaki/obj/MG014_sp11.NANR",
          "data/tonaki/obj/MG014_sp11.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    LoadPictureFiles(&b0[0], &data_0210ff28);
    LoadPictureFiles(&b0[1], &data_0210ff90);
    LoadPictureFiles(&b0[2], &data_0210fff8);
    LoadPictureFiles(&b0[3], &data_02110060);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_0204c744(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210ff28;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}
