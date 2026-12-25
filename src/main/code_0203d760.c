#include "main/code_0203d760.h"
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
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203c170.h"
#include "main/code_0203cd94.h"
#include "main/code_0203cf70.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct CookingState *data_0210d518;
s16 data_0210d51c[18];
struct Unk0210d540 data_0210d540;
struct PictureFiles data_0210d650;
struct PictureFiles data_0210d6b8;
s32 data_0210db50;

u8 data_020b74f0[32] = "data/com/bg/MG_bg01_a00b.NCLR";
s16 data_0210d514;
struct PictureFiles data_0210d720;
struct PictureFiles data_0210d788;

void func_0203e074(void) {
    struct Unk0203e074Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_24;
    data_0210db54[v2].mUnk_00->mY -= 5;
    if (data_0210db54[v2].mUnk_00->mY >= -0x1e) {
        return;
    }
    FreePictureAndClearPointer(&data_0210db54[v2].mUnk_00);
    if (v2 == 0) {
        data_0210db54[v2].mUnk_00 = CreatePicture(1, &data_0210dba8[1], 4, -1, 0);
        if (data_020b77b0[data_0210db50].mUnk_00 == 2) {
            PlacePicture(data_0210db54[v2].mUnk_00, 0x80, 0x42, 2);
        } else {
            PlacePicture(data_0210db54[v2].mUnk_00, 0x80, 0x60, 2);
        }
    } else {
        data_0210db54[v2].mUnk_00 = CreatePicture(1, &data_0210dba8[1], 0x24, -1, 0);
        PlacePicture(data_0210db54[v2].mUnk_00, 0x80, 0x7e, 2);
    }
    if ((data_020b77b0[data_0210db50].mUnk_00 == 2 && v1->mUnk_28 >= v1->mUnk_26 - 1) ||
        (data_020b77b0[data_0210db50].mUnk_00 == 1 && v1->mUnk_28 >= v1->mUnk_26)) {
        data_0210db54[v2].mUnk_00->mX = -0x32;
    }
    data_0210db54[v2].mUnk_04 = 0;
    data_0210db54[v2].mUnk_08 = 0;
    v1->mUnk_10 = 1;
}

void func_0203e040(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    func_020380f0(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_0203ddb4(void) {
    struct Unk02008cf8B *v1;
    struct Unk0203ddb4W *v2;
    s16 v3;

    v1 = GetCurrentTask();
    data_0210d518 = GetCooking();
    if (data_0210d518->mCookMode != 4) {
        data_0210d514 = data_0210d518->mUnk_14 >= 2 ? 1 : data_0210d518->mUnk_14;
    } else {
        data_0210d514 = 0;
    }
    data_0210d518->mStage.mStageCount = 3;
    func_0203dcd0();
    func_0203dc18();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    func_0203d9f0();
    for (v3 = 0; v3 < 0x12; v3++) {
        data_0210d51c[v3] = 0;
    }
    for (v3 = 0; v3 < 0x24; v3++) {
        data_0210d7f0[v3].mUnk_04 = v3 % 3;
        data_0210d7f0[v3].mUnk_00 = -1;
        data_0210d7f0[v3].mUnk_02 = -1;
        data_0210d540.mUnk_00[v3 + 0xc] = CreatePicture(1, &data_0210d6b8, data_0210d7f0[v3].mUnk_04 << 1, -1, 0);
        if (v3 < 0xc) {
            data_0210d51c[v3] = 1;
            data_0210d7f0[v3].mUnk_06 = v3;
            PlacePicture(data_0210d540.mUnk_00[v3 + 0xc], (s16) (v3 / 6 * 0x16 + 0xdc), (s16) (v3 % 6 * 0x14 + 0x28),
                         2);
        } else {
            PlacePicture(data_0210d540.mUnk_00[v3 + 0xc], (s16) (v3 / 6 * 0x16 + 0xdc), -0x32, 2);
        }
    }
    AddTask(func_02038288, 0x15);
    func_02038384(1);
    func_0206d550(0x1d, 3);
    func_020380f0(0);
    v2 = (struct Unk0203ddb4W *) AddTask(func_0203da40, 0x10);
    v2->mUnk_6a = 0;
    v2->mUnk_68 = 0;
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_0203dd78;
    SetDisplaysOn(1);
}

void func_0203dd78(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x44; v1++) {
        data_0210d540.mUnk_00[v1] = 0;
    }
    func_0203dbe4();
}

s32 func_0203dcd0(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    func_02038554();
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) data_020b74f0));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0203dc18(void) {
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/tonaki/obj/MG029_sp00*.NCBR", "data/tonaki/obj/MG029_sp00.NCER", 0,
          "data/tonaki/obj/MG029_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG029_sp10.NCBR", "data/tonaki/obj/MG029_sp10.NCER", 0,
          "data/tonaki/obj/MG029_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    if (data_0210d514 == 0) {
        func_020379c8(&b0[1], 0x18, 0xb);
    } else {
        func_020379c8(&b0[1], 0x18, 0xa);
    }
    LoadPictureFiles(&b0[0], &data_0210d650);
    LoadPictureFiles(&b0[1], &data_0210d6b8);
    LoadPictureFiles(&b0[2], &data_0210d720);
    LoadPictureFiles(&b0[3], &data_0210d788);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_0203dbe4(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210d650;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0203da40(void) {
    struct Unk0203cd94X *v1;
    s32 v5;
    s32 v6;
    s32 v7;
    struct RandomState *v9;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_26 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2e = 0;
    if (data_0210d518->mCookMode == 4) {
        v1->mUnk_2a = data_0210d518->mStage.mStageIndex + 1;
        if (data_0210d518->mStage.mStageIndex == 0) {
            v1->mUnk_30 = 7;
        } else if (data_0210d518->mStage.mStageIndex == 0) {
            v1->mUnk_30 = 8;
        } else {
            v1->mUnk_30 = 9;
        }
    } else {
        v1->mUnk_2a = 1;
        v1->mUnk_30 = 3;
    }
    if (v1->mUnk_2a > 3) {
        v1->mUnk_2a = 3;
    }
    if (v1->mUnk_2a > 3) {
        v1->mUnk_2a = 3;
    }
    for (v5 = 0; v5 < 0x24; v5++) {
        data_0210d7f0[v5].mUnk_00 = -1;
        data_0210d7f0[v5].mUnk_02 = -1;
        data_0210d7f0[v5].mUnk_08 = 0;
        data_0210d7f0[v5].mUnk_0c = 0;
        data_0210d7f0[v5].mUnk_14 = 0;
        data_0210d7f0[v5].mUnk_10 = 0;
    }
    func_02038394((s16) (v1->mUnk_2a * 0x4b0));
    func_02038384(1);
    for (v6 = 0; v6 < v1->mUnk_2a; v6++) {
        for (v7 = 0; v7 < 4; v7++) {
            v1->mUnk_4a[v6][v7] = -1;
            v9 = GetRandomState();
            v9->mValue = v9->mMultiplier * v9->mValue + v9->mIncrement;
            v1->mUnk_32[v6][v7] = ((v9->mValue >> 0x10) * 3) >> 0x10;
        }
        v1->mUnk_62[v6] = 0;
    }
    func_0203d810();
    v1->mUnk_00 = func_0203da04;
}

void func_0203da04(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    data_0210d540.mUnk_10c->mY = 0xb0;
    *v1 = func_0203d760;
}

void func_0203d9f0(void) {
    PrintStepTitle(&data_0210d788);
}

void func_0203d810(void) {
    struct Unk0203cd94X *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    for (v2 = 0; v2 < v1->mUnk_2a; v2++) {
        data_0210d540.mUnk_00[v2 + 0x3c] = CreatePicture(1, &data_0210d650, 0, -1, 0);
        PlacePicture(data_0210d540.mUnk_00[v2 + 0x3c], (s16) ((v2 == 0 ? 0 : v2 == 1 ? -0x3c : 0x3c) + 0x78), 0x64, 4);
    }
    for (v3 = 0; v3 < v1->mUnk_2a; v3++) {
        for (v2 = 0; v2 < 4; v2++) {
            data_0210d540.mUnk_00[v2 + 0x30 + v3 * 4] =
                CreatePicture(1, &data_0210d6b8, v1->mUnk_32[v3][v2] << 1, -1, 0x8008);
            PlacePicture(data_0210d540.mUnk_00[v2 + 0x30 + v3 * 4], data_0210d540.mUnk_00[v3 + 0x3c]->mX,
                         (s16) (0x78 - v2 * 0x14), 1);
        }
    }
    data_0210d540.mUnk_108 = CreatePicture(1, &data_0210d650, 1, -1, 0);
    PlacePicture(data_0210d540.mUnk_108, 0xf2, 0x60, 0x14);
    data_0210d540.mUnk_10c = CreatePicture(1, &data_0210d650, 4, -1, 0);
    PlacePicture(data_0210d540.mUnk_10c, 0x80, 0xc8, 0xa);
}

void func_0203d760(void) {
    struct Unk0203d760Y *v1;
    struct TouchPoint *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = GetPressedTouch();
    if (func_02038374() == 2) {
        v1->mUnk_00 = func_0203cae8;
        return;
    }
    if (v2->mPressed != 1) {
        return;
    }
    for (v3 = 0; v3 < v1->mUnk_2a << 2; v3++) {
        FreePictureAndClearPointer(&data_0210d540.mUnk_00[v3 + 0x30]);
    }
    data_0210d540.mUnk_10c->mY = 0xc8;
    func_02038384(0);
    StopSound(0xe);
    StopSound(0xf);
    StopSound(0x10);
    v1->mUnk_00 = func_0203cf70;
}
