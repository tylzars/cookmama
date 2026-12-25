#include "main/code_020546d8.h"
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
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_02053a78.h"
#include "main/code_020552c0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_02111214;
struct PictureFiles data_021112e4;
void (*data_02111484)();

u8 data_020bb7a0[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles data_021111ac;
struct PictureFiles data_0211127c;
struct PictureFiles data_0211134c;
struct PictureFiles data_021113b4;
struct PictureFiles data_0211141c;

void func_020552b4(void) {
    GetCurrentTask();
}

void func_02055278(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    ShowYajiAnim0(0x80, 0x60);
    *v1 = func_02055238;
}

void func_02055238(void) {
    struct Unk020550dcZ *v1;

    v1 = GetCurrentTask();
    func_020550dc();
    if (GetClockState() != 2 && v1->mUnk_5c != 0x30) {
        return;
    }
    SetClockState(0);
    v1->mUnk_00 = func_020551b8;
}

void func_020551b8(void) {
    struct Unk020550dcZ *v1;
    s32 v2;

    v1 = GetCurrentTask();
    if (v1->mUnk_60 == 0) {
        v2 = v1->mUnk_5c;
        if (v2 >= 0x30) {
            RecordStepResult(0);
        } else if (v2 >= 0x26) {
            RecordStepResult(1);
        } else {
            RecordStepResult(2);
        }
    }
    v1->mUnk_60 = v1->mUnk_60 + 1;
    if (GetStepStatus() == 3) {
        data_02111484 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_020550dc(void) {
    struct Unk020550dcZ *v1;
    s32 j;
    s32 i;

    v1 = GetCurrentTask();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x10; j++) {
            if (i == v1->mUnk_1c[j]->mUnk_28 && IsPicturePressed(v1->mUnk_1c[j]->mUnk_1c, 0) != 0) {
                SetYajiState(4);
                PlaySoundEffect(0x4b);
                v1->mUnk_1c[j]->mUnk_28++;
                v1->mUnk_5c++;
                SetPictureCell(v1->mUnk_1c[j]->mUnk_1c, v1->mUnk_1c[j]->mUnk_24 + v1->mUnk_1c[j]->mUnk_28);
                v1->mUnk_1c[j]->mUnk_1c->mPriority += 0xa;
                if (v1->mUnk_1c[j]->mUnk_28 == 3) {
                    v1->mUnk_1c[j]->mUnk_20->mAlpha = 0x1f;
                }
                return;
            }
        }
    }
}

void func_02055010(void) {
    struct Unk0202f834Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = GetCooking()->mUnk_14;
    if (v2 >= 0xd) {
        v2 = 0xc;
    }
    data_02110ff0 = v2;
    func_02054f18();
    func_02054e34();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    func_0206d550(2, data_020bb704[data_02110ff0].mUnk_02);
    RequestNextScene(0);
    AddTask(func_02054cf0, 0x10);
    v1->mUpdateCallback = UpdateSceneRequest;
    v1->mExitCallback = func_02054fd4;
    SetDisplaysOn(1);
}

void func_02054fd4(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x30; v1++) {
        data_02110ffc.mUnk_00[v1] = 0;
    }
    func_02054e00();
}

s32 func_02054f18(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    *(volatile s32 *) 0x4000018 = 0x1b5;
    LoadPaletteRange(0, 1, 5, 8, data_020bb7a0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02054e34(void) {
    struct PictureFileNames b0[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp10.NCBR", "data/tonaki/obj/MG002_sp10.NCER", "data/tonaki/obj/MG002_sp10.NANR",
          "data/tonaki/obj/MG002_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp00.NCBR", "data/tonaki/obj/MG002_sp00.NCER", "data/tonaki/obj/MG002_sp00.NANR",
          "data/tonaki/obj/MG002_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG002_sp01.NCBR", "data/tonaki/obj/MG002_sp01.NCER", 0,
          "data/tonaki/obj/MG002_sp01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&b0[1], 0x18, data_020bb704[data_02110ff0].mUnk_00);
    LoadPictureFiles(&b0[0], &data_021111ac);
    LoadPictureFiles(&b0[1], &data_02111214);
    LoadPictureFiles(&b0[2], &data_0211127c);
    LoadPictureFiles(&b0[3], &data_021112e4);
    LoadPictureFiles(&b0[4], &data_0211134c);
    LoadPictureFiles(&b0[5], &data_021113b4);
    LoadPictureFiles(&b0[6], &data_0211141c);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_02054e00(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_021111ac;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

void func_02054cf0(void) {
    struct Unk02054cf0Z *v2;
    s32 v3;
    struct Unk021110bc *v1;
    s16 v4;
    struct RandomState *v5;

    v2 = GetCurrentTask();
    v1 = data_021110bc;
    v3 = 0;
    do {
        v1->mUnk_08 = 0;
        v1->mUnk_04 = 0;
        if (data_020bb704[data_02110ff0].mUnk_04 != 1) {
            v4 = 0;
        } else {
            v5 = GetRandomState();
            v5->mValue = v5->mMultiplier * v5->mValue + v5->mIncrement;
            v4 = (u16) ((u32) ((v5->mValue >> 0x10) * 2) >> 0x10);
        }
        v1->mUnk_0c = v4;
        v1->mUnk_10 = 0;
        v1->mUnk_14 = 0;
        v3++;
        v1->mUnk_0e = -1;
        v1++;
    } while (v3 < 0xa);
    v2->mUnk_3c = 0;
    v2->mUnk_38 = 0;
    v2->mUnk_24 = -1;
    v2->mUnk_28 = 0;
    v2->mUnk_2a = data_020bb704[data_02110ff0].mUnk_02;
    v2->mUnk_2c = 0;
    v2->mUnk_2e = 0;
    v2->mUnk_32 = 0;
    v2->mUnk_34 = 0;
    func_02054cac();
    func_020546d8();
    v2->mUnk_00 = func_02054cc0;
}

void func_02054cc0(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x47);
    *v1 = func_02053a78;
}

s32 func_02054cac(void) {
    return PrintStepTitle(&data_0211141c);
}

void func_020546d8(void) {
    struct Unk02054cf0Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s16 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    u16 v22;
    s32 v17;
    s32 v18;
    struct Unk021110bc *v19;
    s32 v20;
    struct RandomState *v21;
    s16 v16;
    struct RandomState *v23;
    struct Unk0210bc6c *v24;
    struct Unk0210bc6c *v25;
    struct Unk0210bc6c *v26;
    struct Unk0210bc6c *v27;
    struct Unk0210bc6c *v28;
    struct Unk0210bc6c *v29;
    struct Unk0210bc6c *v30;
    struct Unk0210bc6c *v31;
    struct Unk020546d8V *v32;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_021111ac, 4, -1, 0);
    data_02110ffc.mUnk_28 = v2;
    PlacePicture(v2, 0xcd, 0x3c, 3);
    v3 = CreatePicture(1, &data_021111ac, 3, -1, 0);
    data_02110ffc.mUnk_8c = v3;
    PlacePicture(v3, 0xcd, 0x3c, 0x19);
    v4 = CreatePicture(1, &data_021112e4, 1, -1, 0);
    data_02110ffc.mUnk_b8 = v4;
    PlacePicture(v4, 0xcd, 0x3c, (s16) (data_02110ffc.mUnk_8c->mPriority - 1));
    v5 = 0;
    v6 = 3;
    v7 = 0x23;
    v8 = 2;
    v9 = 0x46;
    v10 = 0;
    v11 = 0x21;
    do {
        v12 = v5 + 0x2c;
        data_02110ffc.mUnk_00[v12] = CreatePicture(1, &data_0211127c, v6, -1, 0);
        PlacePicture(data_02110ffc.mUnk_00[v12], 0x32, (s16) v9, v7);
        v13 = v5 + 0x28;
        data_02110ffc.mUnk_00[v13] = CreatePicture(1, &data_0211127c, v8, -1, v10);
        PlacePicture(data_02110ffc.mUnk_00[v13], 0x32, (s16) (s32) v9, v11);
        v9 += 0x32;
        v5++;
    } while (v5 < 2);
    if (data_02110ff0 == 0xc) {
        FreePictureAndClearPointer(&data_02110ffc.mUnk_b0);
        FreePictureAndClearPointer(data_02110ffc.mUnk_a0);
        v14 = CreatePicture(1, &data_0211134c, 0, -1, 0);
        data_02110ffc.mUnk_b0 = v14;
        PlacePicture(v14, 0x32, 0x3c, 0x19);
        v15 = CreatePicture(1, &data_0211134c, 4, -1, 0);
        data_02110ffc.mUnk_bc = v15;
        PlacePicture(v15, 0x32, 0x3c, 0x18);
    }
    v16 = 0;
    if (v1->mUnk_2a > 0) {
        v17 = 4;
        v18 = 0x3c;
        v19 = data_021110bc;
        v20 = 0xb;
        do {
            v19->mUnk_00 = CreatePicture(1, &data_02111214, (s16) v19->mUnk_0c * 9 + 1, -1, 0);
            v21 = GetRandomState();
            v21->mValue = v21->mMultiplier * v21->mValue + v21->mIncrement;
            v22 = (u32) ((v21->mValue >> 0x10) * 0x14) >> 0x10;
            v23 = GetRandomState();
            v23->mValue = v23->mMultiplier * v23->mValue + v23->mIncrement;
            PlacePicture(v19->mUnk_00, (s16) (v22 + 0x28),
                         (s16) ((u16) ((u32) ((v23->mValue >> 0x10) * 0x14) >> 0x10) + 0x3c), (s16) (v16 + 0xc));
            if (data_02110ff0 == 0xc) {
                v19->mUnk_00->mX = -0x32;
            }
            data_02110ffc.mUnk_00[v16] = CreatePicture(1, &data_02111214, -1, 4, 0);
            PlacePicture(data_02110ffc.mUnk_00[v16], -0x32, 0x3c, v20);
            v16++;
            v19++;
        } while (v16 < v1->mUnk_2a);
    }
    v24 = CreatePicture(1, &data_02111214, -1, 0x12, 0);
    data_02110ffc.mUnk_90 = v24;
    PlacePicture(v24, 0xad, 0x1e, (s16) (data_02110ffc.mUnk_8c->mPriority - 2));
    v25 = CreatePicture(1, &data_02111214, -1, 0x13, 0);
    data_02110ffc.mUnk_94 = v25;
    PlacePicture(v25, 0xed, 0x1e, (s16) (data_02110ffc.mUnk_8c->mPriority - 2));
    v26 = CreatePicture(1, &data_02111214, -1, 0x14, 0);
    data_02110ffc.mUnk_98 = v26;
    PlacePicture(v26, 0xcd, 0x19, (s16) (data_02110ffc.mUnk_8c->mPriority - 2));
    v27 = CreatePicture(1, &data_021111ac, -1, 8, 0x10);
    data_02110ffc.mUnk_2c = v27;
    PlacePicture(v27, 0xbf, 0x77, 2);
    v28 = CreatePicture(1, &data_021111ac, -1, 8, 0);
    data_02110ffc.mUnk_30 = v28;
    PlacePicture(v28, 0xd9, 0x77, 2);
    v29 = CreatePicture(1, &data_021111ac, -1, 0xb, 0x10);
    data_02110ffc.mUnk_34 = v29;
    PlacePicture(v29, 0xab, 0x63, 0xc);
    v30 = CreatePicture(1, &data_021111ac, -1, 0xb, 0);
    data_02110ffc.mUnk_38 = v30;
    PlacePicture(v30, 0xed, 0x63, 0xc);
    v31 = CreatePicture(1, &data_021112e4, -1, 0, 0);
    data_02110ffc.mUnk_9c = v31;
    PlacePicture(v31, -0x32, 0, 1);
    v32 = data_02110ffc.mUnk_b4;
    data_02110ff4.mUnk_00 = v32->mUnk_06 - v32->mUnk_14 / 3;
    data_02110ff4.mUnk_04 = v32->mUnk_06 + v32->mUnk_14 / 3;
    data_02110ff4.mUnk_02 = v32->mUnk_08 - ((u32) v32->mUnk_16 >> 1);
    data_02110ff4.mUnk_06 = v32->mUnk_08 + ((u32) v32->mUnk_16 >> 1);
}
