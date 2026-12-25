#include "main/code_02046bdc.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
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
#include "main/code_0203b950.h"
#include "main/code_02043afc.h"
#include "main/code_02045f20.h"
#include "main/code_02047844.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0210f358 data_0210f358;

struct PictureFiles data_0210f1b4;
struct PictureFiles data_0210f21c;
struct PictureFiles data_0210f284;
struct PictureFiles data_0210f2ec;

struct CookingState *data_0210f354;

static inline u16 func_02047768_inline(u16 a0) {
    struct RandomState *v1;

    v1 = GetRandomState();
    v1->mValue = v1->mMultiplier * v1->mValue + v1->mIncrement;
    if (a0 == 0) {
        return v1->mValue >> 0x10;
    }
    return ((v1->mValue >> 0x10) * a0) >> 0x10;
}

void func_02047768(void) {
    struct Unk020474f0Z *v1;

    v1 = GetCurrentTask();
    GetTouch();
    if (data_0210f358.mUnk_24->mY < 0x78) {
        data_0210f358.mUnk_24->mY += 5;
        return;
    }
    data_0210f358.mUnk_04->mX -= 6;
    if (data_0210f358.mUnk_04->mX > 0x78) {
        return;
    }
    SetPictureCell(data_0210f358.mUnk_00, 6);
    data_0210f358.mUnk_08->mX = -0x32;
    data_0210f358.mUnk_24->mX = -0x32;
    PlacePicture(data_0210f358.mUnk_28, 0x78, 0x78, 3);
    v1->mUnk_30 = func_02047768_inline(4);
    SetPictureAnim(data_0210f358.mUnk_28, v1->mUnk_30);
    v1->mUnk_32 = 0;
    v1->mUnk_00 = func_020474f0;
}

void func_020474f0(void) {
    struct Unk020474f0Z *v1;
    struct TouchState *v2;
    struct TouchPoint *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    v3 = GetPressedTouch();
    v4 = 0;
    if (GetClockState() == 2) {
        func_020470e0();
        return;
    }
    if (v2->mTouch != 1) {
        return;
    }
    if (v3->mPressed == 1) {
        v1->mUnk_2c = v3->mX;
        v1->mUnk_2e = v3->mY;
    }
    if (IsNearPictureDown(data_0210f358.mUnk_00, 0x28, 0x28) != FALSE) {
        v5 = v1->mUnk_2c;
        v6 = v2->mX;
        if (v6 == v5 && v2->mY == v1->mUnk_2e) {
            v4 = 1;
        } else {
            v7 = (u16) v1->mUnk_30;
            v8 = FX_Atan2Idx((s16) (v6 - v5), (s16) (v2->mY - v1->mUnk_2e));
            v9 = v7 * 0xffff;
            if (v9 / 4 <= v8) {
                v10 = (v7 + 1) * 0xffff;
                if (v8 <= v10 / 4) {
                    v4 = 1;
                }
            }
        }
        v1->mUnk_2c = v2->mX;
        v1->mUnk_2e = v2->mY;
    }
    if (v4 == 0) {
        v11 = v1->mUnk_24;
        if ((v11 & 2) != 0) {
            v1->mUnk_24 = v11 & 0xfffd;
        }
        v12 = v1->mUnk_24;
        if ((v12 & 4) != 0) {
            v1->mUnk_24 = v12 & 0xfffb;
        }
    } else {
        v13 = data_0210f358.mUnk_00->mY - 4;
        v14 = v2->mY;
        if (v14 < v13) {
            v1->mUnk_24 = v1->mUnk_24 | 2;
        }
        v15 = data_0210f358.mUnk_00->mY + 4;
        v16 = v2->mY;
        if (v16 > v15) {
            v1->mUnk_24 = v1->mUnk_24 | 4;
        }
    }
    v17 = v1->mUnk_24;
    if ((v17 & 2) == 0) {
        return;
    }
    if ((v17 & 4) == 0) {
        return;
    }
    SetPictureAnim(data_0210f358.mUnk_00, (v1->mUnk_30 << 1) + 6);
    SetPictureAnim(data_0210f358.mUnk_04, (v1->mUnk_30 << 1) + 7);
    PlaySoundEffect(0x7c);
    v1->mUnk_24 = v1->mUnk_24 & 0xfffd;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
    data_0210f358.mUnk_28->mX = -0x32;
    v1->mUnk_32 = v1->mUnk_32 + 1;
    if (v1->mUnk_32 >= 3) {
        PlacePicture(data_0210f358.mUnk_08, 0x78, 0x78, 6);
        SetPictureCell(data_0210f358.mUnk_08, 3);
    }
    v1->mUnk_28 = 0;
    v1->mUnk_00 = func_02047404;
}

void func_02047404(void) {
    struct Unk020474f0Z *v1;

    v1 = GetCurrentTask();
    if (IsPictureAnimFinished(data_0210f358.mUnk_00) == 0) {
        return;
    }
    if (v1->mUnk_32 < 3) {
        PlacePicture(data_0210f358.mUnk_28, 0x78, 0x78, 3);
        v1->mUnk_30 = func_02047768_inline(4);
        SetPictureAnim(data_0210f358.mUnk_28, v1->mUnk_30);
        v1->mUnk_00 = func_020474f0;
        return;
    }
    data_0210f358.mUnk_04->mX += 5;
    if (data_0210f358.mUnk_04->mX < 0xf0) {
        return;
    }
    PlacePicture(data_0210f358.mUnk_28, 0x78, 0x78, 3);
    SetPictureAnim(data_0210f358.mUnk_28, 4);
    v1->mUnk_00 = func_0204729c;
}

void func_0204729c(void) {
    struct Unk020474f0Z *v1;
    struct TouchState *v2;
    struct TouchPoint *v3;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    v3 = GetPressedTouch();
    if (v3->mPressed == 1) {
        v1->mUnk_2c = v3->mX;
        v1->mUnk_2e = v3->mY;
    }
    if (v2->mTouch == 1 && data_0210f358.mUnk_00->mX - 0x14 <= v2->mX && v2->mX <= data_0210f358.mUnk_00->mX + 0x14) {
        if (v2->mY < data_0210f358.mUnk_00->mY - 0x10) {
            v1->mUnk_24 |= 2;
        }
        if (v2->mY > data_0210f358.mUnk_00->mY + 0x10 && (v1->mUnk_24 & 2) != 0) {
            v1->mUnk_24 |= 4;
        }
    } else {
        if ((v1->mUnk_24 & 2) != 0) {
            v1->mUnk_24 &= 0xfffd;
        }
        if ((v1->mUnk_24 & 4) != 0) {
            v1->mUnk_24 &= 0xfffb;
        }
    }
    if ((v1->mUnk_24 & 2) == 0) {
        return;
    }
    if ((v1->mUnk_24 & 4) == 0) {
        return;
    }
    data_0210f358.mUnk_2c = CreatePicture(1, &data_0210f400, 0x17, -1, 0);
    PlacePicture(data_0210f358.mUnk_2c, 0x78, 0, 3);
    PlacePicture(data_0210f358.mUnk_28, -0x32, 0x78, 3);
    v1->mUnk_00 = func_02047148;
}

void func_02047148(void) {
    struct Unk020474f0Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;

    v1 = GetCurrentTask();
    v2 = data_0210f358.mUnk_2c;
    v3 = v2->mY;
    if (v3 < 0x78) {
        v2->mY = v3 + 5;
        v4 = data_0210f358.mUnk_2c;
        if (v4->mY < 0x78) {
            return;
        }
        v4->mY = 0x78;
        SetPictureAnim(data_0210f358.mUnk_2c, 5);
        PlaySoundEffect(0x21);
        return;
    }
    if (IsPictureAnimFinished(v2) == 0) {
        return;
    }
    v5 = v1->mUnk_28;
    if (v5 < 0x19) {
        v1->mUnk_28 = v5 + 1;
        return;
    }
    if (data_0210f358.mUnk_08->mX > -0x32) {
        v6 = data_0210f358.mUnk_00;
        v6->mX = v6->mX - 5;
        v7 = data_0210f358.mUnk_08;
        v7->mX = v7->mX - 5;
        v8 = data_0210f358.mUnk_2c;
        v8->mX = v8->mX - 5;
        return;
    }
    v9 = data_0210f358.mUnk_00;
    v10 = v9->mX;
    if (v10 < 0x78) {
        v9->mX = v10 + 5;
        return;
    }
    v9->mX = 0x78;
    v1->mUnk_28 = 0;
    SetPictureCell(data_0210f358.mUnk_08, 0);
    FreePictureAndClearPointer(&data_0210f358.mUnk_2c);
    func_0206ce88();
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (v1->mUnk_34 >= 3 && data_0210f354->mCookMode != 4) {
        v1->mUnk_00 = func_020470e0;
        return;
    }
    v1->mUnk_00 = func_02047904;
}

void func_020470e0(void) {
    struct Unk020474f0Z *v1;
    s32 v2;
    s32 v3;
    struct CookingState *v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_34;
    v3 = v2 >= 3 ? 0 : v2 >= 1 ? 1 : 2;
    v4 = data_0210f354;
    if (v4->mCookMode == 4) {
        v4->mStage.mPoints = v2;
        data_0210f354->mStage.mOutcome = 1;
    }
    RecordStepResultWrapper(v3);
    SetClockState(0);
    v1->mUnk_00 = func_020470ac;
}

void func_020470ac(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_02047020(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    func_02046f78();
    func_02046ef8();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(0);
    AddTask(func_02046e6c, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_02046fe4;
    SetDisplaysOn(1);
}

void func_02046fe4(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x10; v1++) {
        gPourHotWaterPictures.mPictures[v1] = 0;
    }
    func_02046ec4();
}

s32 func_02046f78(void) {
    s32 v1;
    struct BackgroundFileNames b0[1] = {
        {{3, "data/com/bg/MG_bg01_c01a.NCGR", "data/com/bg/MG_bg01_c01a.NCLR", "data/com/bg/MG_bg01_c01a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b0[0], 0);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02046ef8(void) {
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/tonaki/obj/MG059_sp00.NCBR", "data/tonaki/obj/MG059_sp00.NCER", "data/tonaki/obj/MG059_sp00.NANR",
          "data/tonaki/obj/MG059_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG059_sp10.NCBR", "data/tonaki/obj/MG059_sp10.NCER", "data/tonaki/obj/MG059_sp10.NANR",
          "data/tonaki/obj/MG059_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&b0[0], &data_0210f1b4);
    LoadPictureFiles(&b0[1], &data_0210f21c);
    LoadPictureFiles(&b0[2], &data_0210f284);
    LoadPictureFiles(&b0[3], &data_0210f2ec);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_02046ec4(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210f1b4;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02046e6c(void) {
    struct Unk02046e6cZ *v1;

    v1 = GetCurrentTask();
    v1->mUnk_20 = 0;
    v1->mUnk_26 = 0;
    v1->mUnk_24 = 5;
    func_02046e28();
    func_02046bdc();
    AddTask(InitClock, 0x15);
    SetClockState(0);
    SetClockFrameCount(0x12c);
    v1->mUnk_00 = func_02046e3c;
}

void func_02046e3c(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = PourHotWaterPlay;
}

s32 func_02046e28(void) {
    return PrintStepTitle(&data_0210f2ec);
}

void func_02046bdc(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;

    GetCurrentTask();
    v1 = CreatePicture(1, &data_0210f1b4, 0, -1, 0);
    gPourHotWaterPictures.mUnk_34 = v1;
    PlacePicture(v1, 0xbc, 0x59, 0xc);
    v2 = CreatePicture(1, &data_0210f1b4, 2, -1, 0);
    gPourHotWaterPictures.mPictures[0] = v2;
    PlacePicture(v2, 0x70, 0x78, 0xb);
    v3 = CreatePicture(1, &data_0210f1b4, 1, -1, 0);
    gPourHotWaterPictures.mPictures[1] = v3;
    PlacePicture(v3, 0x70, 0x78, 0xa);
    v4 = CreatePicture(1, &data_0210f1b4, 3, -1, 0);
    gPourHotWaterPictures.mPictures[2] = v4;
    PlacePicture(v4, 0x70, 0x78, 8);
    v5 = CreatePicture(1, &data_0210f1b4, -1, 0, 0);
    gPourHotWaterPictures.mUnk_38 = v5;
    PlacePicture(v5, 0x62, 0x19, 6);
    v6 = CreatePicture(1, &data_0210f1b4, 0xf, -1, 0x80);
    gPourHotWaterPictures.mPotPicture = v6;
    PlacePicture(v6, 0xbc, 0x59, 5);
    v7 = CreatePicture(1, &data_0210f21c, 7, -1, 1);
    gPourHotWaterPictures.mStreamPicture = v7;
    PlacePicture(v7, 0x70, 0x190, 9);
    v8 = 0;
    v9 = 0x78;
    do {
        v10 = v8 + 3;
        gPourHotWaterPictures.mPictures[v10] = CreatePicture(1, &data_0210f21c, v8, -1, 8);
        PlacePicture(gPourHotWaterPictures.mPictures[v10], 0x70, v9, 8);
        v8++;
        gPourHotWaterPictures.mPictures[v10]->mAlpha = 0;
    } while (v8 < 7);
    v11 = CreatePicture(1, &data_0210f21c, -1, 0, 0);
    gPourHotWaterPictures.mSurfacePicture = v11;
    PlacePicture(v11, 0x70, 0x190, 8);
    v12 = CreatePicture(1, &data_0210f21c, -1, 1, 0);
    gPourHotWaterPictures.mOverflowPicture = v12;
    PlacePicture(v12, 0x70, 0x190, 7);
}
