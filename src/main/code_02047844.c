#include "main/code_02047844.h"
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
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02046bdc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_0210f398;
struct PictureFiles data_0210f468;
struct PictureFiles data_0210f4d0;
struct PictureFiles data_0210f538;
struct PictureFiles data_0210f5a0;

struct PictureFiles data_0210f400;
struct Unk0210bc6c *data_0210f608[0x40];

void func_020481f0(void) {
    struct Unk020481f0Z *v1;
    struct TouchState *v2;
    struct TouchPoint *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    struct RandomState *v18;
    s32 *v19;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    v3 = GetPressedTouch();
    v4 = v1->mUnk_24;
    if ((v4 & 1) == 0) {
        for (v5 = 0; v5 < 0xe; v5++) {
            v7 = data_0210f608[v5 + 0x2b];
            v9 = v7->mX;
            v8 = v2->mX;
            if (v9 - 0xe <= v8 && v8 <= v9 + 0xe) {
                v10 = v7->mY;
                v11 = v2->mY;
                if (v10 - 0x10 <= v11 && v11 <= v10 + 0x10 && v3->mPressed == 1 && v1->mUnk_34[v5] == 2) {
                    v1->mUnk_70 = v11;
                    v1->mUnk_50 = v5;
                    v1->mUnk_24 |= 1;
                }
            }
        }
        return;
    }
    if (v2->mTouch != 1 || v2->mX < data_0210f608[v1->mUnk_50 + 0x2b]->mX - 0x14 ||
        data_0210f608[v1->mUnk_50 + 0x2b]->mX + 0x14 < v2->mX) {
        v19 = &v1->mUnk_24;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
        if ((v1->mUnk_24 & 2) != 0) {
            *v19 = *v19 & 0xfffd;
        }
        return;
    }
    if ((v4 & 2) == 0) {
        v14 = v1->mUnk_70 - 1;
        v15 = v2->mY;
        if (v15 < v14) {
            v1->mUnk_24 = v4 | 2;
            v1->mUnk_70 = v2->mY;
        }
    }
    if ((v1->mUnk_24 & 2) == 0) {
        return;
    }
    v16 = v1->mUnk_70 + 1;
    v17 = v2->mY;
    if (v17 <= v16) {
        return;
    }
    PlaySoundEffect(0x1a);
    v1->mUnk_24 = v1->mUnk_24 & 0xfffe;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
    v1->mUnk_34[v1->mUnk_50] = 4;
    FreePictureAndClearPointer(&(data_0210f608)[v1->mUnk_50 + 0xf]);
    FreePictureAndClearPointer(&(data_0210f608)[v1->mUnk_50 + 1]);
    v18 = GetRandomState();
    v18->mValue = v18->mMultiplier * v18->mValue + v18->mIncrement;
    SetPictureAnim(data_0210f608[v1->mUnk_50 + 0x1d], (u16) ((u32) ((v18->mValue >> 0x10) * 2) >> 0x10) + 1);
    func_0206ce88();
    v1->mUnk_52 = v1->mUnk_52 + 1;
}

void func_02048194(void) {
    struct Unk02048194Z *v2;
    s32 v3;
    s32 v1;
    s32 v5;

    v2 = GetCurrentTask();
    v1 = 0;
    for (v3 = 0; v3 < 0xe; v3++) {
        if (v2->mUnk_34[v3] == 4) {
            v1++;
        }
    }
    v5 = v1 >= 0xe ? 0 : v1 >= 7 ? 1 : 2;
    RecordStepResultWrapper(v5);
    v2->mUnk_00 = func_02048160;
}

void func_02048160(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_02048044(void) {
    s32 v1;
    s32 v2;
    struct RandomState *v3;
    struct RandomState *v4;
    u16 v5;
    struct RandomState *v6;

    GetCurrentTask();
    for (v1 = 0; v1 < 6; v1++) {
        v2 = v1 + 0x3a;
        if (IsPictureAnimFinished(data_0210f608[v2]) != 0) {
            v3 = GetRandomState();
            v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
            if ((u16) ((u32) ((v3->mValue >> 0x10) * 0x1e) >> 0x10) == 0) {
                SetPictureAnim(data_0210f608[v2], 1);
                v4 = GetRandomState();
                v4->mValue = v4->mMultiplier * v4->mValue + v4->mIncrement;
                v5 = (u32) ((v4->mValue >> 0x10) * 0xa0) >> 0x10;
                v6 = GetRandomState();
                v6->mValue = v6->mMultiplier * v6->mValue + v6->mIncrement;
                PlacePicture(data_0210f608[v2], (s16) (v5 + 0x30),
                             (s16) ((u16) ((u32) ((v6->mValue >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
            }
        }
    }
}

void func_02047fa0(void) {
    struct Unk02008cf8B *v1;
    struct CookingState *v2;

    v1 = GetCurrentTask();
    func_02047ef8();
    func_02047e58();
    v2 = GetCooking();
    data_0210f354 = v2;
    v2->mStage.mStageCount = 5;
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(0);
    AddTask(func_02047dd4, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_02047f64;
    SetDisplaysOn(1);
}

void func_02047f64(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x10; v1++) {
        ((s32 *) &data_0210f358)[v1] = 0;
    }
    func_02047e24();
}

s32 func_02047ef8(void) {
    s32 v1;
    struct BackgroundFileNames b0[1] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b0[0], 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

void func_02047e58(void) {
    struct PictureFileNames b0[6] = {
        {{0, 0, "data/tonaki/obj/MG061_sp00.NCBR", "data/tonaki/obj/MG061_sp00.NCER", "data/tonaki/obj/MG061_sp00.NANR",
          "data/tonaki/obj/MG061_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG061_sp10.NCBR", "data/tonaki/obj/MG061_sp10.NCER", "data/tonaki/obj/MG061_sp10.NANR",
          "data/tonaki/obj/MG061_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{2, "data/tonaki/obj/MG061_up00.NCGR", 0, "data/tonaki/obj/MG061_up00.NCER", 0,
          "data/tonaki/obj/MG061_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&b0[0], &data_0210f398);
    LoadPictureFiles(&b0[1], &data_0210f400);
    LoadPictureFiles(&b0[2], &data_0210f468);
    LoadPictureFiles(&b0[3], &data_0210f4d0);
    LoadPictureFiles(&b0[4], &data_0210f538);
    LoadPictureFiles(&b0[5], &data_0210f5a0);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_02047e24(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210f398;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_02047dd4(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    AddTask(InitClock, 0x15);
    SetClockState(0);
    SetClockFrameCount(0x7d0);
    func_02047d1c();
    func_02047aac();
    func_0206d550(0x3d, 3);
    *v1 = func_02047da4;
}

void func_02047da4(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = func_02047904;
}

void func_02047d1c(void) {
    s32 v1;
    s32 v2;

    PrintStepTitle(&data_0210f5a0);
    for (v1 = 0; v1 < 3; v1++) {
        v2 = v1 + 0xd;
        ((s32 *) &data_0210f358)[v2] = (s32) CreatePicture(4, &data_0210f4d0, 0, -1, 0);
        PlacePicture((struct Unk0210bc6c *) ((s32 *) &data_0210f358)[v2], -0x32, 0xb0, 1);
    }
}

void func_02047aac(void) {
    s32 v1;
    struct RandomState *v2;
    struct RandomState *v3;
    u16 v4;

    ((struct Unk0210bc6c **) &data_0210f358)[0] = CreatePicture(1, &data_0210f398, 0, -1, 0);
    PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[0], 0x78, 0x78, 0xa);
    ((struct Unk0210bc6c **) &data_0210f358)[1] = CreatePicture(1, &data_0210f398, 2, -1, 0);
    PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[1], 0xf0, 0x78, 5);
    ((struct Unk0210bc6c **) &data_0210f358)[2] = CreatePicture(1, &data_0210f400, 0, -1, 0);
    PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[2], -0x32, 0x78, 9);
    for (v1 = 0; v1 < 3; v1++) {
        ((struct Unk0210bc6c **) &data_0210f358)[v1 + 3] = CreatePicture(1, &data_0210f400, 6, -1, 0);
        v2 = GetRandomState();
        v2->mValue = v2->mMultiplier * v2->mValue + v2->mIncrement;
        v4 = (u32) ((v2->mValue >> 0x10) * 0x28) >> 0x10;
        v3 = GetRandomState();
        v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
        PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[v1 + 3], (s16) (v4 + 0x6e),
                     (s16) ((u16) ((u32) ((v3->mValue >> 0x10) * 0x28) >> 0x10) + 0x1e), 0xb);
        ((struct Unk0210bc6c **) &data_0210f358)[v1 + 6] = CreatePicture(1, &data_0210f400, 7, -1, 0);
        PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[v1 + 6],
                     ((struct Unk0210bc6c **) &data_0210f358)[v1 + 3]->mX,
                     ((struct Unk0210bc6c **) &data_0210f358)[v1 + 3]->mY, 0xc);
    }
    ((struct Unk0210bc6c **) &data_0210f358)[9] = CreatePicture(1, &data_0210f400, 9, -1, 0);
    PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[9], -0x32, 0x32, 8);
    ((struct Unk0210bc6c **) &data_0210f358)[10] = CreatePicture(1, &data_0210f400, 9, -1, 0);
    PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[10], -0x32, 0x32, 3);
    ((struct Unk0210bc6c **) &data_0210f358)[12] = CreatePicture(1, &data_0210f468, 0, -1, 0);
    PlacePicture(((struct Unk0210bc6c **) &data_0210f358)[12], 0x82, 0x32, 0xd);
}

void func_02047904(void) {
    void *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    v2 = *(s32 *) ((u8 *) v1 + 0x28);
    if (v2 < 0x14) {
        v7 = *(s32 *) ((u8 *) &data_0210f358 + 4);
        *(u16 *) ((u8 *) v7 + 6) = *(s16 *) ((u8 *) v7 + 6) - 5;
        v8 = *(s32 *) ((u8 *) &data_0210f358 + 4);
        *(u16 *) ((u8 *) v8 + 8) = *(s16 *) ((u8 *) v8 + 8) - 3;
    } else if (v2 == 0x14) {
        SetPictureAnim((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210f358 + 4)), 0);
    } else if (v2 >= 0x34) {
        if (v2 < 0x44) {
            if (v2 == 0x34 && *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f354) + 0x16) != 4) {
                *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + (*(s16 *) ((u8 *) v1 + 0x34) + 3 << 2)) + 6) = -0x32;
                *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + (*(s16 *) ((u8 *) v1 + 0x34) + 6 << 2)) + 6) = -0x32;
            }
            v6 = *(s32 *) ((u8 *) &data_0210f358 + 4);
            *(u16 *) ((u8 *) v6 + 8) = *(s16 *) ((u8 *) v6 + 8) + 4;
        } else if (v2 == 0x44) {
            PlacePicture((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210f358 + 8)), 0x78, 0x78, 9);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + 4) + 6) = 0x78;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210f358 + 4) + 8) = 0x78;
        } else if (v2 >= 0x44) {
            if (v2 < 0x58) {
                v3 = *(s32 *) ((u8 *) &data_0210f358 + 4);
                *(u16 *) ((u8 *) v3 + 6) = *(s16 *) ((u8 *) v3 + 6) + 6;
            } else {
                v4 = 0;
                v5 = 0x10;
                do {
                    func_0206d8e0(v4, &data_0210f400, 0xf0, v5, v4 + 0xd);
                    v4++;
                    v5 += 0x20;
                } while (v4 < 3);
                *(s32 *) ((u8 *) v1 + 0x28) = 0;
                *(s32 *) ((u8 *) v1) = (s32) func_02047844;
                return;
            }
        }
    }
    (*(s32 *) ((u8 *) v1 + 0x28))++;
}

void func_02047844(void) {
    void (**v1)();
    s32 v3;
    s32 v2;

    v1 = GetCurrentTask();
    GetTouch();
    if (GetClockState() == 2) {
        func_020470e0();
        return;
    }
    v2 = func_0206d7c8();
    for (v3 = 0; v3 < 3; v3++) {
        if (v2 == v3) {
            SetPictureCell(data_0210f358.mUnk_24, v3 + 9);
            PlacePicture(data_0210f358.mUnk_24, 0x78, 0, 8);
            for (v3 = 0; v3 < 3; v3++) {
                func_0206d788(v3);
            }
            PlaySoundEffect(0x19);
            *v1 = func_02047768;
        }
    }
}
