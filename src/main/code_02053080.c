#include "main/code_02053080.h"
#include "code_020084c8.h"
#include "code_020152f8.h"
#include "code_02015344.h"
#include "code_02015358.h"
#include "code_02015424.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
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
#include "main/code_02052428.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "string_length_count.h"
#include "registers.h"

struct Unk020546d8T data_02110ffc;

s32 data_02110ff0;
struct Unk020bb258 data_020bb258[4] = {{0, 10, 4, 41}, {1, 11, 4, 41}, {2, 11, 0, 54}, {3, 11, 6, 46}};
struct Unk020537e8V data_020bb704[13] = {
    {10, 4, 1, {250, 100}}, {11, 8, 0, {200}},     {12, 5, 1, {250, 100}}, {13, 10, 0, {200}}, {14, 6, 1, {200, 50}},
    {15, 6, 1, {200, 50}},  {16, 6, 0, {200}},     {17, 10, 1, {200, 50}}, {18, 10, 0, {200}}, {12, 5, 1, {200, 50}},
    {20, 8, 1, {200, 50}},  {21, 8, 1, {200, 50}}, {22, 4, 1, {200, 50}},
};
struct PictureFiles data_02110eb8;
struct PictureFiles data_02110f20;
struct PictureFiles data_02110f88;

void func_020537e8(void) {
    struct Unk020537e8Y *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;
    struct Unk021110bc *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    s32 v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if ((v1->mUnk_3c & 0x100) != 0) {
        v2 = data_02110ffc.mUnk_a8;
        v2->mScaleX = v2->mScaleX + 0x50;
        v3 = data_02110ffc.mUnk_a8;
        v3->mScaleY = v3->mScaleY + 0x28;
        if (data_02110ffc.mUnk_a8->mScaleX >= 0x1fa0) {
            v1->mUnk_3c = v1->mUnk_3c & 0xfeff;
        }
    }
    v4 = 0;
    if (v1->mUnk_2a > 0) {
        v5 = 0xf;
        v6 = data_021110bc;
        v7 = 0;
        v8 = 0;
        v9 = 0xe;
        do {
            v10 = v6->mUnk_08;
            if ((v10 & 8) != 0) {
                if ((v10 & 0x80) != 0) {
                    if ((v10 & 0x40) == 0) {
                        v18 = v6->mUnk_00;
                        v18->mY = v18->mY + 1;
                        if (v6->mUnk_00->mY >= 0x50) {
                            v6->mUnk_08 = v6->mUnk_08 | 0x40;
                        }
                    }
                } else if ((v10 & 0x20) == 0) {
                    v11 = v6->mUnk_00;
                    v11->mY = v11->mY + 5;
                    v12 = v6->mUnk_00;
                    if (v12->mY >= 0x8c) {
                        v13 = v6->mUnk_0c;
                        SetPictureAnim(v12, (v13 << 2) + 6 + v6->mUnk_04 / data_020bb704[data_02110ff0].mUnk_08[v13]);
                        v6->mUnk_00->mPriority = 1;
                        v14 = v4 + 0x19;
                        data_02110ffc.mUnk_00[v14] = CreatePicture(1, &data_02111214, -1, v5, v7);
                        v15 = v6->mUnk_00;
                        PlacePicture(data_02110ffc.mUnk_00[v14], v15->mX, v15->mY, (s16) (v15->mPriority + 1));
                        v16 = v4 + 0xf;
                        data_02110ffc.mUnk_00[v16] = CreatePicture(1, &data_02111214, -1, v9, v8);
                        v17 = v6->mUnk_00;
                        PlacePicture(data_02110ffc.mUnk_00[v16], v17->mX, v17->mY, (s16) (v17->mPriority - 1));
                        v6->mUnk_08 = v6->mUnk_08 | 0x20;
                    }
                } else if ((v10 & 0x40) == 0 && IsPictureAnimFinished(v6->mUnk_00) != 0) {
                    FreePictureAndClearPointer(&v6->mUnk_00);
                    FreePictureAndClearPointer(&data_02110ffc.mUnk_00[v4 + 0x19]);
                    FreePictureAndClearPointer(&data_02110ffc.mUnk_00[v4 + 0xf]);
                    v6->mUnk_08 = v6->mUnk_08 | 0x40;
                }
            }
            v6++;
            v4++;
        } while (v4 < v1->mUnk_2a);
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_020537dc(void *a0, void *a1, s32 a2) {
    memcpy(a0, a1, a2);
}

s32 func_020537d0(u16 *a0, u8 *a1, s32 a2) {
    return memcmp(a0, a1, a2);
}

void *func_020537c4(void *a0, s32 a1, s32 a2) {
    return memset(a0, a1, a2);
}

char *func_020537b8(char *a0, char *a1) {
    return strcat(a0, a1);
}

void func_020537ac(char *a0, char *a1) {
    strcpy(a0, a1);
}

s32 func_020537a0(char *a0) {
    return strlen(a0);
}

void func_02053794(char *a0, char *a1, s32 a2) {
    strncpy(a0, a1, a2);
}

char *func_02053788(char *a0, char *a1) {
    return strstr(a0, a1);
}

void func_020536b0(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = GetCooking()->mUnk_14;
    if (v2 >= 4) {
        v2 = 3;
    }
    data_02110da8 = v2;
    data_02110dac = v2 == 0 ? 0xc9 : 0xd3;
    v2 = v2 == 0 ? 0x52 : 0x50;
    data_02110da4 = v2;
    func_02053608();
    func_02053524();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(0);
    AddTask(func_02053408, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_02053674;
    SetDisplaysOn(1);
}

void func_02053674(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0xe; v1++) {
        ((s32 *) &data_02110db0)[v1] = 0;
    }
    func_020534f0();
}

s32 func_02053608(void) {
    s32 v1;
    struct BackgroundFileNames b0 = {
        {3, "data/tonaki/bg/MG_bg13_c00a.NCGR", "data/tonaki/bg/MG_bg13_c00a.NCLR", "data/tonaki/bg/MG_bg13_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b0, 0);
    LoadCookUBackgrounds();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02053524(void) {
    struct PictureFileNames b0[5] = {
        {{0, 0, "data/tonaki/obj/MG013_sp00.NCBR", "data/tonaki/obj/MG013_sp00.NCER", "data/tonaki/obj/MG013_sp00.NANR",
          "data/tonaki/obj/MG013_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG013_sp10.NCBR", "data/tonaki/obj/MG013_sp10.NCER", "data/tonaki/obj/MG013_sp10.NANR",
          "data/tonaki/obj/MG013_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", 0, "data/com/obj/MG_c_ksp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&b0[0], 0x18, data_020bb258[data_02110da8].mUnk_00);
    SetPictureFileNumber(&b0[1], 0x18, data_020bb258[data_02110da8].mUnk_02);
    LoadPictureFiles(&b0[0], &data_02110de8);
    LoadPictureFiles(&b0[1], &data_02110e50);
    LoadPictureFiles(&b0[2], &data_02110eb8);
    LoadPictureFiles(&b0[3], &data_02110f20);
    LoadPictureFiles(&b0[4], &data_02110f88);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_020534f0(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02110de8;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_02053408(void) {
    struct Unk02053408Z *v1;
    s32 v2;
    struct RandomState *v3;
    struct RandomState *v4;

    v1 = GetCurrentTask();
    v1->mUnk_20 = 0;
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v2 = data_02110da8;
    if (v2 == 0 || v2 == 3) {
        v3 = GetRandomState();
        v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
        v1->mUnk_26 = (u16) ((u32) ((v3->mValue >> 0x10) * 4) >> 0x10) + 7;
    } else {
        v4 = GetRandomState();
        v4->mValue = v4->mMultiplier * v4->mValue + v4->mIncrement;
        v1->mUnk_26 = (u16) ((u32) ((v4->mValue >> 0x10) * 0xe) >> 0x10) + 0xa;
    }
    func_020533b8();
    func_02053080();
    AddTask(InitClock, 0x15);
    SetClockState(0);
    SetClockFrameCount(0x3e8);
    v1->mUnk_00 = func_020533d8;
}

void func_020533d8(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = func_02052b00;
}

s32 func_020533b8(void) {
    GetCurrentTask();
    return PrintStepTitle(&data_02110f88);
}

void func_02053080(void) {
    struct Unk02053080Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    void *v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    s32 v12;
    void *v13;
    void *v14;
    void *v15;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_02110eb8, data_020bb258[data_02110da8].mUnk_04, -1, 0);
    data_02110db0.mUnk_00 = (struct Unk0202ae20 *) v2;
    PlacePicture(v2, 0x50, 0x7c, 0x14);
    if (data_02110da8 == 0) {
        v3 = CreatePicture(1, &data_02110de8, 0, -1, 0);
        (*(struct Unk02053080X *) &data_02110db0).mUnk_30 = v3;
        PlacePicture(v3, 0xe2, 0x5c, 0x14);
    }
    v4 = CreatePicture(1, &data_02110de8, 6, -1, 0);
    (*(struct Unk02053080X *) &data_02110db0).mUnk_08 = v4;
    PlacePicture(v4, 0x50, 0x7c, 0xd);
    v5 = CreatePicture(1, &data_02110de8, 9, -1, 0);
    (*(struct Unk02053080X *) &data_02110db0).mUnk_34 = v5;
    PlacePicture(v5, 0x50, 0x7c, 0x11);
    v6 = CreatePicture(1, &data_02110de8, 7, -1, 0);
    (*(struct Unk02053080X *) &data_02110db0).mUnk_1c = v6;
    PlacePicture(v6, 0x50, (s16) (0x9d - (v1->mUnk_26 << 1)), 0xa);
    v7 = CreatePicture(1, &data_02110de8, 8, -1, 0);
    data_02110db0.mUnk_0c = v7;
    PlacePicture(v7, 0x50, 0x9d, 0xe);
    v8 = CreatePicture(1, &data_02110de8, 0xd, -1, 0x80);
    v9 = data_02110da8;
    data_02110db0.mUnk_20 = v8;
    if (v9 == 0) {
        PlacePicture(v8, 0xe2, 0x5c, 0x12);
    } else {
        PlacePicture(v8, 0xec, 0x4c, 0x12);
    }
    v10 = CreatePicture(1, &data_02110de8, -1, 0, 0);
    v11 = data_02110dac;
    v12 = data_02110da4;
    data_02110db0.mUnk_24 = v10;
    PlacePicture(v10, v11, v12, 0xc);
    v13 = CreatePicture(1, &data_02110e50, 0, -1, 0);
    data_02110db0.mUnk_14 = v13;
    PlacePicture(v13, 0xe2, 0x89, 0xb);
    if (data_02110da8 != 0) {
        data_02110db0.mUnk_10 = CreatePicture(1, &data_02110e50, 7, -1, 0);
    } else {
        data_02110db0.mUnk_10 = CreatePicture(1, &data_02110e50, -1, 9, 0);
    }
    PlacePicture(data_02110db0.mUnk_10, -0x14, 0, 0xf);
    v14 = CreatePicture(1, &data_02110e50, -1, 3, 0);
    data_02110db0.mUnk_18 = v14;
    PlacePicture(v14, -0x14, 0x68, 0xb);
    v15 = CreatePicture(1, &data_02110e50, -1, 4, 0);
    data_02110db0.mUnk_2c = v15;
    PlacePicture(v15, -0x32, 0x68, 0xb);
}
