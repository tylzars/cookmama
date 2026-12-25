#include "main/code_0204ff68.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204f49c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0204ff68W data_020bab28[4] = {
    {0x88, 0x27, 0xb8, 0x97}, {0x24, 0x83, 0x94, 0xb3}, {8, 0x27, 0x38, 0x97}, {0x24, 0xf, 0x94, 0x3f}};
struct Unk0204faf0S data_021105ec;
struct StageProgress *data_021108b8;

u8 data_020babc8[32] = "data/com/bg/MG_bg03_a00b.NCLR";
s32 data_021105e8;
struct PictureFiles data_02110648;
struct PictureFiles data_021106b0;
struct PictureFiles data_02110718;
struct PictureFiles data_02110780;
struct PictureFiles data_021107e8;
struct PictureFiles data_02110850;

void func_02050a1c(void) {
    struct Unk0203058cZ *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s16 v4;
    s16 v5;
    s32 v6;

    v1 = GetCurrentTask();
    if (IsPictureAnimFinished(data_021108c4[v1->mUnk_24].mUnk_00) == 0) {
        return;
    }
    v2 = v1->mUnk_24 * 0x14;
    v3 = *(struct Unk0210bc6c **) ((u8 *) data_021108c4 + v2);
    v4 = v3->mX;
    v5 = v3->mY;
    FreePictureAndClearPointer((struct Unk0210bc6c **) ((u8 *) data_021108c4 + v2));
    v6 = data_021108c4[v1->mUnk_24].mUnk_0c == 0 ? 5 : 1;
    data_021108c4[v1->mUnk_24].mUnk_00 = CreatePicture(3, &data_021109cc, v6, -1, 0);
    PlacePicture(data_021108c4[v1->mUnk_24].mUnk_00, v4, v5, 1);
    v1->mUnk_10 = 1;
}

void func_0205094c(void) {
    struct Unk0205094cZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct StageProgress *v5;
    s32 v6;
    struct Unk021108c4 *v7;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_2c;
    v3 = v1->mUnk_30;
    if (v3 == v2) {
        v5 = data_021108b8;
        if (v5->mStageCount - 1 <= v5->mStageIndex) {
            v5->mOutcome = 2;
        }
        v4 = 0;
    } else if (v3 >= v2 / 2) {
        v4 = 1;
        data_021108b8->mOutcome = v4;
    } else {
        v4 = 2;
        data_021108b8->mOutcome = 1;
    }
    RecordStepResultWrapper(v4);
    v6 = 0;
    if (v1->mUnk_2c > 0) {
        v7 = data_021108c4;
        do {
            v6++;
            if ((v7->mUnk_10 & 1) == 0) {
                v7->mUnk_00->mAlpha = 0x1f;
            }
            v7++;
        } while (v6 < v1->mUnk_2c);
    }
    SetClockState(0);
    v1->mUnk_00 = func_02050918;
}

void func_02050918(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_02050870(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = GetCooking()->mUnk_14;
    if (v2 >= 2) {
        v2 = 1;
    }
    data_021105e8 = v2;
    func_0205078c();
    func_020506d0();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(0);
    AddTask(func_02050584, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_02050834;
    SetDisplaysOn(1);
}

void func_02050834(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x17; v1++) {
        data_021105ec.mUnk_00[v1] = 0;
    }
    func_0205069c();
}

s32 func_0205078c(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg03_a00a.NCGR", "data/com/bg/MG_bg03_a00a.NCLR", "data/com/bg/MG_bg03_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg03_a00b.NCGR", 0, "data/com/bg/MG_bg03_a00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) data_020babc8));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_020506d0(void) {
    struct PictureFileNames b0[6] = {
        {{0, 0, "data/tonaki/obj/MG027_sp01.NCBR", "data/tonaki/obj/MG027_sp01.NCER", "data/tonaki/obj/MG027_sp01.NANR",
          "data/tonaki/obj/MG027_sp01.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG027_sp02.NCBR", "data/tonaki/obj/MG027_sp02.NCER", "data/tonaki/obj/MG027_sp02.NANR",
          "data/tonaki/obj/MG027_sp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG027_sp10.NCBR", "data/tonaki/obj/MG027_sp10.NCER", 0,
          "data/tonaki/obj/MG027_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&b0[2], 0x18, data_021105e8 + 0xa);
    LoadPictureFiles(&b0[0], &data_02110648);
    LoadPictureFiles(&b0[1], &data_021106b0);
    LoadPictureFiles(&b0[2], &data_02110718);
    LoadPictureFiles(&b0[3], &data_02110780);
    LoadPictureFiles(&b0[4], &data_021107e8);
    LoadPictureFiles(&b0[5], &data_02110850);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_0205069c(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02110648;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_02050584(void) {
    struct Unk02050584Y *v1;
    struct RandomState *v2;
    struct RandomState *v3;
    s32 v4;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_28 = -1;
    v1->mUnk_36 = 0;
    if (data_021105e8 == 0) {
        v2 = GetRandomState();
        v2->mValue = v2->mMultiplier * v2->mValue + v2->mIncrement;
        v1->mUnk_34 = (u16) ((u32) ((v2->mValue >> 0x10) * 5) >> 0x10) + 3;
    } else {
        v3 = GetRandomState();
        v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
        v1->mUnk_34 = (u16) ((u32) ((v3->mValue >> 0x10) * 3) >> 0x10) + 2;
    }
    v1->mUnk_30 = v1->mUnk_34 + 5;
    v1->mUnk_32 = 0;
    for (v4 = 0; v4 < 0xd; v4++) {
        v1->mUnk_38[v4] = 0;
    }
    func_0205054c();
    func_02050234();
    AddTask(InitClock, 0x15);
    SetClockState(1);
    SetClockFrameCount(0x640);
    v1->mUnk_00 = func_02050560;
}

void func_02050560(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *v1 = func_0204ff68;
    }
}

s32 func_0205054c(void) {
    return PrintStepTitle(&data_02110850);
}

void func_02050234(void) {
    struct Unk02050234Z *v1;
    s32 v3;
    s32 v7;
    s32 v4;

    v1 = GetCurrentTask();
    data_021105ec.mUnk_00[0xe] = CreatePicture(1, &data_021106b0, 0, -1, 0);
    PlacePicture(data_021105ec.mUnk_00[0xe], 0x5d, 0x60, v1->mUnk_34 + 0x13);
    for (v3 = 0; v3 < 4; v3++) {
        v4 = v3 + 1;
        data_021105ec.mUnk_00[v4] = CreatePicture(1, &data_021106b0, 2, -1, 2);
        data_021105ec.mUnk_00[v4]->mAngle = v3 * 0xffff / 4;
    }
    PlacePicture(data_021105ec.mUnk_00[0x1], 0x5d, 0x61, 0x12);
    PlacePicture(data_021105ec.mUnk_00[0x2], 0x5c, 0x60, 0x11);
    PlacePicture(data_021105ec.mUnk_00[0x3], 0x5d, 0x5f, 0x10);
    PlacePicture(data_021105ec.mUnk_00[0x4], 0x5e, 0x60, 0xf);
    data_021105ec.mUnk_00[0xd] = CreatePicture(1, &data_02110648, 2, -1, 0);
    PlacePicture(data_021105ec.mUnk_00[0xd], 0x14, 0xb6, 0x10);
    for (v3 = 0; v3 < v1->mUnk_34; v3++) {
        v7 = v3 * 0xf + 0x32;
        v4 = v3 + 5;
        data_021105ec.mUnk_00[v4] = CreatePicture(1, &data_02110718, 1, -1, 0);
        PlacePicture(data_021105ec.mUnk_00[v4], 0xe6, v7, v1->mUnk_34 + 0x10 - v3);
    }
    data_021105ec.mUnk_00[0x16] = CreatePicture(1, &data_02110648, 1, -1, 0);
    PlacePicture(data_021105ec.mUnk_00[0x16], 0xe6, 0x64, v1->mUnk_34 + 0x17);
    data_021105ec.mUnk_00[0] = CreatePicture(1, &data_02110648, 0, -1, 0);
    PlacePicture(data_021105ec.mUnk_00[0], 0xb4, 0xa, v1->mUnk_34 + 0x16);
    for (v3 = 0; v3 < 4; v3++) {
        v4 = v3 + 0x12;
        data_021105ec.mUnk_00[v4] = CreatePicture(1, &data_02110648, -1, 8, 0);
        data_021105ec.mUnk_00[v4]->mX = -0x32;
    }
    for (v3 = 0; v3 < 3; v3++) {
        v4 = v3 + 0xf;
        data_021105ec.mUnk_00[v4] = CreatePicture(1, &data_02110780, -1, 6, 0);
        PlacePicture(data_021105ec.mUnk_00[v4], -0x32, 0x60, 1);
    }
    func_0204f804();
}

void func_0204ff68(void) {
    struct Unk0204ff68Z *v1;
    struct TouchState *v2;
    struct TouchPoint *v3;
    s32 v6;
    s32 v12;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    v3 = GetPressedTouch();
    if (GetClockState() == 2) {
        RecordStepResultWrapper(2);
        SetClockState(0);
        v1->mUnk_00 = func_0204f9f4;
        return;
    }
    if ((v1->mUnk_24 & 2) != 0 && func_0204faf0(0, 0, 4, 8, 0x36) != 0) {
        return;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        for (v6 = 0; v6 < v1->mUnk_34; v6++) {
            if (func_0204faf0(v6 + 5, v1->mUnk_34, 1, 0x24, 0) != 0) {
                return;
            }
        }
    }
    if ((v1->mUnk_24 & 1) != 0) {
        for (v6 = 0; v6 < 4; v6++) {
            v12 = v6 + 1;
            if (v1->mUnk_38[v12] == 0 && v3->mPressed == 1 && data_020bab28[v6].mUnk_00 <= v2->mX &&
                v2->mX <= data_020bab28[v6].mUnk_04 && data_020bab28[v6].mUnk_02 <= v2->mY &&
                v2->mY <= data_020bab28[v6].mUnk_06) {
                SetPictureAnim(data_021105ec.mUnk_00[v12], 0);
                v1->mUnk_36++;
                v1->mUnk_32++;
                data_021105ec.mUnk_00[v12]->mPriority = 0x10 - v1->mUnk_36;
                PlaySoundEffect(0x21);
                data_021105ec.mUnk_00[v6 + 0x12]->mX = -0x32;
                if (v1->mUnk_32 == 4) {
                    v1->mUnk_24 |= 2;
                    v1->mUnk_32 = 0;
                    func_0204f804();
                }
                v1->mUnk_38[v12] = 1;
            }
        }
    }
    if (v3->mPressed != 1) {
        return;
    }
    if (data_021105ec.mUnk_00[0xd]->mX - 0x19 > v3->mX) {
        return;
    }
    if (v3->mX > data_021105ec.mUnk_00[0xd]->mX + 0x19) {
        return;
    }
    if (data_021105ec.mUnk_00[0xd]->mY - 0xf > v3->mY) {
        return;
    }
    if (v3->mY > data_021105ec.mUnk_00[0xd]->mY + 0xf) {
        return;
    }
    SetPictureCell(data_021105ec.mUnk_00[0xd], 3);
    if ((v1->mUnk_24 & 4) != 0) {
        data_021105ec.mUnk_00[0x12]->mX = -0x32;
    }
    PlaySoundEffect(0x38);
    RecordStepResultWrapper((v1->mUnk_24 & 4) != 0 ? 0 : 2);
    SetClockState(0);
    v1->mUnk_24 |= 8;
    v1->mUnk_00 = func_0204f9f4;
}
