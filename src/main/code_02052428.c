#include "main/code_02052428.h"
#include "main/code_02053080.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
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
#include "main/code_02050af8.h"
#include "main/code_020517bc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk02052b00_108 data_02110db0;

s16 data_02110da4;
s16 data_02110da8;
s16 data_02110dac;
struct PictureFiles data_02110de8;
struct PictureFiles data_02110e50;

void func_02052b00(void) {
    struct Unk02052b00Z *v1;
    struct TouchState *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    if (GetClockState() == 2) {
        func_02052614();
        return;
    }
    v3 = v1->mUnk_20;
    if ((v3 & 0x10) == 0) {
        if (IsPicturePressed(data_02110db0.mUnk_20, 0) != 0) {
            SetPictureCell(data_02110db0.mUnk_20, 0xe);
            SetPictureCell(data_02110db0.mUnk_10, 7);
            PlacePicture(data_02110db0.mUnk_10, 0xe4, 0x9c, 0x14);
            if (data_02110da8 != 0) {
                if (v1->mUnk_1c < 0xb4) {
                    PlaySoundEffect(0x40);
                } else {
                    PlaySoundEffect(0x41);
                }
            } else if (v1->mUnk_1c < 0xb4) {
                PlaySoundEffect(0x51);
            } else {
                PlaySoundEffect(0x52);
            }
            if ((v1->mUnk_20 & 0x20) == 0) {
                v6 = CreatePicture(1, &data_02110e50, 1, -1, 0);
                data_02110db0.mUnk_28 = v6;
                PlacePicture(v6, 0xe2, 0x89, 0xc);
            } else {
                PlacePicture(data_02110db0.mUnk_24, data_02110dac, data_02110da4, 0xc);
                v1->mUnk_20 = v1->mUnk_20 & 0xffdf;
                if (v1->mUnk_1c >= 0xb4) {
                    PlacePicture(data_02110db0.mUnk_2c, 0xe2, 0x89, 0xc);
                }
            }
            PlacePicture(data_02110db0.mUnk_18, 0xe2, (s16) (0x94 - (s16) v1->mUnk_24 * 6), 0xe);
            v1->mUnk_20 = v1->mUnk_20 | 0x10;
        }
    } else if ((v3 & 0x20) == 0) {
        v1->mUnk_1c = v1->mUnk_1c + 1;
        v4 = v1->mUnk_1c;
        if (v4 % 0x1e == 0 && v4 <= 0x96) {
            v1->mUnk_24 = v1->mUnk_24 + 1;
            SetPictureCell(data_02110db0.mUnk_28, v1->mUnk_24 + 1);
            v5 = data_02110db0.mUnk_18;
            v5->mY = v5->mY - 6;
        }
        if (v1->mUnk_1c == 0xb4) {
            v1->mUnk_20 = v1->mUnk_20 | 0x80;
            SetPictureAnim(data_02110db0.mUnk_2c, 4);
            PlacePicture(data_02110db0.mUnk_2c, 0xe2, 0x89, 0xc);
            if (data_02110da8 != 0) {
                StopSound(0x40);
                PlaySoundEffect(0x41);
            } else {
                StopSound(0x51);
                PlaySoundEffect(0x52);
            }
        }
        if (IsPicturePressed(data_02110db0.mUnk_20, 0) != 0) {
            data_02110db0.mUnk_10->mX = -0x32;
            SetPictureCell(data_02110db0.mUnk_20, 0xd);
            data_02110db0.mUnk_18->mX = -0x14;
            data_02110db0.mUnk_2c->mX = -0x32;
            if (data_02110da8 != 0) {
                if (v1->mUnk_1c < 0xb4) {
                    StopSound(0x40);
                } else {
                    StopSound(0x41);
                }
            } else if (v1->mUnk_1c < 0xb4) {
                StopSound(0x51);
            } else {
                StopSound(0x52);
            }
            PlacePicture(data_02110db0.mUnk_24, 0xc9, 0x89, 0xa);
            v1->mUnk_20 = v1->mUnk_20 | 0x20;
            v1->mUnk_20 = v1->mUnk_20 & 0xffef;
        }
    }
    if ((v1->mUnk_20 & 0x20) == 0) {
        return;
    }
    if (IsPicturePressed(data_02110db0.mUnk_14, 0) != 0) {
        PlaySoundEffect(0xb);
        FreePictureAndClearPointer((struct Unk0210bc6c **) &data_02110db0.mUnk_24);
        v7 = v1->mUnk_24;
        if (v7 < 3) {
            SetPictureAnim(data_02110db0.mUnk_2c, 5);
        } else {
            SetPictureAnim(data_02110db0.mUnk_2c, v7 + 3);
        }
        PlacePicture(data_02110db0.mUnk_2c, 0xe2, (s16) (0x18 - (s16) v1->mUnk_24 * 6), 0xc);
        v1->mUnk_20 = v1->mUnk_20 | 0x40;
    }
    if ((v1->mUnk_20 & 0x40) == 0) {
        return;
    }
    if (v2->mTouch == 1) {
        v8 = data_02110db0.mUnk_14;
        v9 = v8->mX;
        v10 = v8->mY;
        v8->mX = v2->mX;
        data_02110db0.mUnk_14->mY = v2->mY;
        if (func_020525ac(data_02110db0.mUnk_14, data_02110db0.mUnk_00) == 0) {
            data_02110db0.mUnk_28->mX = v2->mX;
            data_02110db0.mUnk_28->mY = v2->mY;
            data_02110db0.mUnk_2c->mX = v2->mX;
            data_02110db0.mUnk_2c->mY = v2->mY + 0xe - (s16) v1->mUnk_24 * 6;
            return;
        }
        data_02110db0.mUnk_14->mX = v9;
        data_02110db0.mUnk_14->mY = v10;
        return;
    }
    v1->mUnk_1c = 0;
    SetPictureAnim(data_02110db0.mUnk_14, 0);
    FreePictureAndClearPointer(&data_02110db0.mUnk_28);
    data_02110db0.mUnk_2c->mX = -0x14;
    v1->mUnk_20 = v1->mUnk_20 & 0xffbf;
    v1->mUnk_20 = v1->mUnk_20 & 0xffdf;
    data_02110db0.mUnk_14->mPriority = data_02110db0.mUnk_0c->mUnk_0a - 2;
    v1->mUnk_00 = func_0205267c;
}

void func_0205267c(void) {
    struct Unk0205267cZ *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk0205267cX *v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    s32 v16;
    s32 v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_24 + 1 << 1;
    if ((v1->mUnk_20 & 2) == 0 && (v1->mUnk_1c = v1->mUnk_1c + 1) >= 4) {
        FreePictureAndClearPointer(&data_02110db0.mUnk_10);
        v3 = CreatePicture(1, &data_02110e50, 8, -1, 0);
        v4 = data_02110db0.mUnk_14;
        data_02110db0.mUnk_10 = v3;
        v3->mX = v4->mX - 0x1b;
        data_02110db0.mUnk_10->mY = data_02110db0.mUnk_14->mY + 0x20;
        v5 = data_02110db0.mUnk_10;
        v6 = data_020bb258[data_02110da8].mUnk_06;
        v7 = data_02110db0.mUnk_00->mUnk_06;
        v8 = v5->mX;
        if (v7 - v6 < v8 && v8 < v7 + v6) {
            v5->mPriority = data_02110db0.mUnk_0c->mUnk_0a + 1;
        } else {
            v5->mPriority = (*(struct Unk0205267c_108 *) &data_02110db0).mUnk_1c->mUnk_0a + 1;
        }
        v1->mUnk_20 = v1->mUnk_20 | 2;
        v1->mUnk_1c = 0;
    }
    if ((v1->mUnk_20 & 4) != 0) {
        v1->mUnk_1c = v1->mUnk_1c + 1;
        if (v1->mUnk_1c <= v2) {
            v9 = data_02110db0.mUnk_0c;
            v9->mUnk_08 = v9->mUnk_08 - 1;
        }
        data_02110db0.mUnk_18->mY = data_02110db0.mUnk_0c->mUnk_08;
        if (data_02110db0.mUnk_10->mY - 0x10 > data_02110db0.mUnk_0c->mUnk_08 - 0x20) {
            data_02110db0.mUnk_18->mX = -0x14;
        }
    }
    if ((v1->mUnk_20 & 2) == 0) {
        return;
    }
    v10 = data_02110db0.mUnk_10;
    v10->mY = v10->mY + 5;
    v11 = v1->mUnk_20;
    if ((v11 & 4) == 0) {
        if (data_02110db0.mUnk_14->mY < data_02110db0.mUnk_00->mUnk_08) {
            if (data_02110db0.mUnk_10->mY > data_02110db0.mUnk_0c->mUnk_08 - 0x20) {
                v16 = data_020bb258[data_02110da8].mUnk_06;
                if (data_02110db0.mUnk_00->mUnk_06 - v16 < data_02110db0.mUnk_10->mX &&
                    data_02110db0.mUnk_10->mX < data_02110db0.mUnk_00->mUnk_06 + v16) {
                    v1->mUnk_20 = v11 | 4;
                    data_02110db0.mUnk_18->mX = data_02110db0.mUnk_10->mX;
                    data_02110db0.mUnk_18->mY = data_02110db0.mUnk_0c->mUnk_08 - 4;
                    data_02110db0.mUnk_18->mPriority =
                        (*(struct Unk0205267c_108 *) &data_02110db0).mUnk_34->mUnk_0a + 1;
                    if (data_02110da8 != 0) {
                        PlaySoundEffect(0x3f);
                    } else {
                        PlaySoundEffect(0x53);
                    }
                }
            }
        }
    }
    v17 = v1->mUnk_20 & 4;
    if (!(v17 != 0 && data_02110db0.mUnk_10->mY >= 0x9c && v1->mUnk_1c > v2)) {
        if (v17 != 0) {
            return;
        }
        if (data_02110db0.mUnk_10->mY < 0xfc) {
            return;
        }
    }
    if (v17 == 0) {
        v1->mUnk_20 = v1->mUnk_20 | 0x80;
        AddClockFrames(0x64);
    }
    if ((v1->mUnk_20 & 4) != 0) {
        v1->mUnk_28 = v1->mUnk_28 + (s16) (v1->mUnk_24 + 1);
        v1->mUnk_20 = v1->mUnk_20 & 0xfffb;
    }
    v1->mUnk_20 = v1->mUnk_20 & 0xfffd;
    v1->mUnk_1c = 0;
    data_02110db0.mUnk_18->mX = -0x14;
    FreePictureAndClearPointer(&data_02110db0.mUnk_10);
    if (data_02110da8 != 0) {
        data_02110db0.mUnk_10 = CreatePicture(1, &data_02110e50, 7, -1, 0);
    } else {
        data_02110db0.mUnk_10 = CreatePicture(1, &data_02110e50, -1, 9, 0);
    }
    PlacePicture(data_02110db0.mUnk_10, -0x14, 0, 0xf);
    if (v1->mUnk_28 >= v1->mUnk_26) {
        func_02052614();
        return;
    }
    v1->mUnk_24 = 0;
    FreePictureAndClearPointer(&data_02110db0.mUnk_14);
    v18 = CreatePicture(1, &data_02110e50, 0, -1, 0);
    data_02110db0.mUnk_14 = v18;
    PlacePicture(v18, 0xe2, 0x89, 0xb);
    v19 = CreatePicture(1, &data_02110de8, -1, 0, 0);
    data_02110db0.mUnk_24 = v19;
    PlacePicture(v19, data_02110dac, data_02110da4, 0xc);
    v1->mUnk_00 = func_02052b00;
}

void func_02052614(void) {
    struct Unk02052614Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_28;
    v3 = v1->mUnk_26;
    v4 = (v3 == v2 && (v1->mUnk_20 & 0x80) == 0) ? 0 : (v3 - 2 <= v2 && v2 <= v3 + 5) ? 1 : 2;
    RecordStepResultWrapper(v4);
    SetClockState(0);
    v1->mUnk_00 = func_020525e0;
}

void func_020525e0(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

s32 func_020525ac(void *a0, struct Unk0202ae20 *a1) {
    u8 b0[8];
    u8 b8[8];

    GetPictureRect(a0, (struct Rect *) b0);
    GetPictureRect(a1, (struct Rect *) b8);
    return DoRectsOverlap((struct Rect *) b0, (struct Rect *) b8);
}

void func_020524ec(void) {
    struct Unk02008cf8B *v1;
    struct CookingState *v2;

    v1 = GetCurrentTask();
    func_02052428();
    BreakEggLoad();
    v2 = GetCooking();
    gBreakEggCooking = v2;
    if (v2->mCookMode != 4) {
        v2->mStage.mStageCount = 3;
    } else {
        v2->mStage.mStageCount = 4;
    }
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    CreateFirstYaji(&gBreakEggSp10Files);
    RequestNextScene(0);
    AddTask(BreakEggStart, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_020524b0;
    SetDisplaysOn(1);
}

void func_020524b0(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 8; v1++) {
        gBreakEggPictures.mPictures[v1] = 0;
    }
    BreakEggRelease();
}

s32 func_02052428(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg01_c01a.NCGR", "data/com/bg/MG_bg01_c01a.NCLR", "data/com/bg/MG_bg01_c01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}
