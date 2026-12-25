#include "main/code_02048c94.h"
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
#include "main/code_02037b8c.h"
#include "main/code_02047844.h"
#include "main/code_02048438.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_0210f7d8;
struct PictureFiles data_0210f840;

struct Unk0210f8a8 data_0210f8a8;

void func_02049594(void) {
    struct Unk02049594Z *v1;
    struct Unk0210bc6c *v2;
    s16 *v3;
    s32 *v4;

    v1 = GetCurrentTask();
    v2 = data_0210f8a8.mUnk_00[v1->mUnk_1c];
    v2->mY = v2->mY + 3;
    if (data_0210f8a8.mUnk_00[v1->mUnk_1c]->mY < v1->mUnk_1e) {
        return;
    }
    v3 = v1->mUnk_20;
    *v3 = *v3 - 1;
    v4 = v1->mUnk_24;
    *v4 = *v4 | 4;
    data_0210f8a8.mUnk_00[v1->mUnk_1c]->mY = v1->mUnk_1e;
    v1->mUnk_10 = 1;
}

void func_02049560(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_0204953c(void) {
    FreePicturesWithFlags(0x2000);
    ReleasePictureFiles(&data_0210f968);
}

void func_020494b0(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    func_02049408();
    func_02049388();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(0);
    AddTask(func_020492e4, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_02049474;
    SetDisplaysOn(1);
}

void func_02049474(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x40; v1++) {
        data_0210f608[v1] = 0;
    }
    func_02049354();
}

s32 func_02049408(void) {
    s32 v1;
    struct BackgroundFileNames b0[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b0[0], 0);
    LoadCookUBackgrounds();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02049388(void) {
    struct PictureFileNames v1[4] = {
        {{0, 0, "data/tonaki/obj/MG062_sp00.NCBR", "data/tonaki/obj/MG062_sp00.NCER", "data/tonaki/obj/MG062_sp00.NANR",
          "data/tonaki/obj/MG062_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG062_sp10.NCBR", "data/tonaki/obj/MG062_sp10.NCER", "data/tonaki/obj/MG062_sp10.NANR",
          "data/tonaki/obj/MG062_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&v1[0], &data_0210f708);
    LoadPictureFiles(&v1[1], &data_0210f770);
    LoadPictureFiles(&v1[2], &data_0210f7d8);
    LoadPictureFiles(&v1[3], &data_0210f840);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_02049354(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210f708;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_020492e4(void) {
    struct Unk020492e4Z *v1;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_32 = 0;
    v1->mUnk_52 = 0;
    func_02049288();
    func_02048c94();
    AddTask(InitClock, 0x15);
    SetClockState(0);
    SetClockFrameCount(0xa8c);
    func_0206d550(0x3e, 0xe);
    v1->mUnk_00 = func_0204929c;
}

void func_0204929c(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    PlaySoundEffect(0x27);
    AddTask(func_02048044, 0x15);
    *v1 = func_02048bd4;
}

s32 func_02049288(void) {
    return PrintStepTitle(&data_0210f840);
}

void func_02048c94(void) {
    s32 v1;
    struct RandomState *v2;
    u16 v3;
    struct RandomState *v4;

    GetCurrentTask();
    data_0210f608[0] = CreatePicture(1, &data_0210f708, 0, -1, 0);
    PlacePicture(data_0210f608[0], 0x80, 0x60, 0x14);
    for (v1 = 0; v1 < 6; v1++) {
        data_0210f608[v1 + 0x3a] = CreatePicture(1, &data_0210f708, -1, 1, 0);
        v2 = GetRandomState();
        v2->mValue = v2->mMultiplier * v2->mValue + v2->mIncrement;
        v3 = (u32) ((v2->mValue >> 0x10) * 0xa0) >> 0x10;
        v4 = GetRandomState();
        v4->mValue = v4->mMultiplier * v4->mValue + v4->mIncrement;
        PlacePicture(data_0210f608[v1 + 0x3a], (s16) (v3 + 0x30),
                     (s16) ((u16) ((u32) ((v4->mValue >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
    }
    for (v1 = 0; v1 < 3; v1++) {
        data_0210f608[v1 + 0x2b] = CreatePicture(1, &data_0210f770, 1, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x2b], (s16) (0xa3 - v1 * 0x23), 0x38, (s16) (data_0210f608[0]->mPriority - 2));
        data_0210f608[v1 + 0x1d] = CreatePicture(1, &data_0210f770, 2, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x1d], (s16) (0xa3 - v1 * 0x23), 0x38,
                     (s16) (data_0210f608[v1 + 0x2b]->mPriority - 2));
    }
    for (v1 = 3; v1 < 7; v1++) {
        data_0210f608[v1 + 0x2b] = CreatePicture(1, &data_0210f770, 1, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x2b], (s16) (0xb4 - (v1 - 3) * 0x23), 0x48,
                     (s16) (data_0210f608[0]->mPriority - 2));
        data_0210f608[v1 + 0x1d] = CreatePicture(1, &data_0210f770, 2, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x1d], (s16) (0xb4 - (v1 - 3) * 0x23), 0x48,
                     (s16) (data_0210f608[v1 + 0x2b]->mPriority - 2));
    }
    for (v1 = 7; v1 < 0xb; v1++) {
        data_0210f608[v1 + 0x2b] = CreatePicture(1, &data_0210f770, 1, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x2b], (s16) (0xb4 - (v1 - 7) * 0x23), 0x60,
                     (s16) (data_0210f608[0]->mPriority - 2));
        data_0210f608[v1 + 0x1d] = CreatePicture(1, &data_0210f770, 2, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x1d], (s16) (0xb4 - (v1 - 7) * 0x23), 0x60,
                     (s16) (data_0210f608[v1 + 0x2b]->mPriority - 2));
    }
    for (v1 = 0xb; v1 < 0xe; v1++) {
        data_0210f608[v1 + 0x2b] = CreatePicture(1, &data_0210f770, 1, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x2b], (s16) (0xa3 - (v1 - 0xb) * 0x23), 0x70,
                     (s16) (data_0210f608[0]->mPriority - 2));
        data_0210f608[v1 + 0x1d] = CreatePicture(1, &data_0210f770, 2, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x1d], (s16) (0xa3 - (v1 - 0xb) * 0x23), 0x70,
                     (s16) (data_0210f608[v1 + 0x2b]->mPriority - 2));
    }
    data_0210f608[0x39] = CreatePicture(1, &data_0210f770, 8, -1, 0x80);
    PlacePicture(data_0210f608[0x39], 0xbc, 0x51, 2);
    for (v1 = 0; v1 < 0xe; v1++) {
        data_0210f608[v1 + 0x1d] = CreatePicture(1, &data_0210f770, 2, -1, 0);
        PlacePicture(data_0210f608[v1 + 0x1d], data_0210f608[v1 + 0x2b]->mX, data_0210f608[v1 + 0x2b]->mY,
                     (s16) (data_0210f608[v1 + 0x2b]->mPriority - 2));
        data_0210f608[v1 + 0xf] = CreatePicture(1, &data_0210f770, 0xe, -1, 0);
        PlacePicture(data_0210f608[v1 + 0xf], data_0210f608[v1 + 0x1d]->mX, -0x32,
                     (s16) (data_0210f608[0x1d]->mPriority - 2));
    }
    data_0210f608[1] = CreatePicture(1, &data_0210f708, -1, 0, 2);
    PlacePicture(data_0210f608[1], data_0210f608[0x39]->mX, (s16) (data_0210f608[0x39]->mY - 0x28), 1);
    data_0210f608[1]->mAngle = 0xbfff;
}
