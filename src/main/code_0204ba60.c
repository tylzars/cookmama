#include "main/code_0204ba60.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_02039334.h"
#include "main/code_02049618.h"
#include "main/code_0204a7e4.h"
#include "main/code_0204b3a0.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020b9878 data_020b9878[2] = {
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {2, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {0, 0xc8, 0x2000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}},
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {4, 0xc8, 0x1000}, {1, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {2, 0xc8, 0x1000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}}};
struct Unk020b9ba8 *data_0210fec0;
struct Unk0210bc6c *data_0210fed0[7];
struct PictureFiles data_0210ff28;
struct PictureFiles data_0210ff90;

u8 data_020b9968[32] = "data/com/bg/MG_bg02_b00b.NCLR";
s32 data_0210fec4;
struct Unk0204bf10U data_0210fec8;
struct Unk0210bc6c *data_0210feec[15];

void func_0204c70c(void) {
    struct Unk0204c70cZ *v1;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
    func_0204c548();
    func_0204c3d0();
    v1->mUnk_00 = func_0204c6dc;
}

void func_0204c6dc(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = func_0204c54c;
}

void func_0204c54c(void) {
    struct Unk02039d00Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk020b9ba8 *v9;
    struct Unk0210bc6c *v10;
    u32 v11;

    v1 = GetCurrentTask();
    GetPressedTouch();
    SetClockState(1);
    v2 = 0;
    if (data_0210fec0->mUnk_00 > 0) {
        v3 = 1;
        v4 = 0;
        v5 = 0;
        v6 = 0;
        v7 = -1;
        do {
            DeleteText(3, data_0210fec4);
            v8 = v2 + 7;
            data_0210fed0[v8] = CreatePicture(v3, &data_0210ff28, v7, v4, 8);
            v9 = data_0210fec0;
            SetPictureAnim(data_0210fed0[v8], v9->mUnk_04[v2 % v9->mUnk_00]);
            v10 = data_0210fed0[v1->mPieceIndex];
            PlacePicture(data_0210fed0[v8], (s16) (v10->mX + data_0210fec0->mUnk_2c[v2].mUnk_00),
                         (s16) (v10->mY + data_0210fec0->mUnk_2c[v2].mUnk_02), v5);
            v2++;
            data_0210fed0[v8]->mAlpha = v6;
        } while (v2 < data_0210fec0->mUnk_00);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    v11 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = v11 | 0x2000;
    v11 = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = v11 | 0x20;
    func_0204bc10(data_0210fec0->mUnk_04[0]);
    v1->mStateFrames = 0;
    v1->mUpdateCallback = func_0204bf10;
}

s32 func_0204c548(s32 a0) {
    return a0;
}

void func_0204c3d0(void) {
    struct Unk02039ad4Z *v1;
    s32 v2;
    s32 v3;
    u32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mPatternIndex == 0 ? 0 : 0x10;
    for (v3 = 0; v3 < v1->mPatternIndex + 1; v3++) {
        data_0210fed0[v3 + 0x11] = CreatePicture(3, &data_0210ff90, 5, -1, 0);
        PlacePicture(data_0210fed0[v3 + 0x11], 0x82 - v2 + v3 * v2 * 2, 0x50, 1);
        SetPictureWindowMode(data_0210fed0[v3 + 0x11]);
        data_0210fed0[v3] = CreatePicture(3, &data_0210ff90, 4, -1, 0);
        PlacePicture(data_0210fed0[v3], 0x82 - v2 + v3 * v2 * 2, 0x50, 2);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    v4 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = v4 | 0x2000;
    v4 = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = v4 | 0x20;
}

void func_0204bf10(void) {
    struct Unk02039550Z *v1;
    struct TouchState *v2;
    struct TouchPoint *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Task *v11;

    v1 = GetCurrentTask();
    v2 = GetTouch();
    v3 = GetPressedTouch();
    v4 = 0;
    v5 = v1->mCutCount % data_0210fec0->mUnk_00 + 7;
    if (GetClockState() == 2) {
        func_0204bd18();
        return;
    }
    v1->mStateFrames++;
    if (v3->mPressed == 1) {
        v1->mPrevTouchX = v3->mX;
        v1->mPrevTouchY = v3->mY;
    }
    v6 = data_0210fec0->mUnk_04[v1->mCutCount % data_0210fec0->mUnk_00];
    if (v6 == 0) {
        if (v2->mTouch == 1 && data_0210fec8.mUnk_00 <= v2->mX && v2->mX <= data_0210fec8.mUnk_04) {
            if (v2->mY < data_0210fec8.mUnk_02 + 0xa) {
                v1->mFlags |= 4;
            }
            if (v2->mY > data_0210fec8.mUnk_06 - 0xa) {
                v1->mFlags |= 8;
            }
        } else {
            if ((v1->mFlags & 4) != 0) {
                v1->mFlags &= 0xfffb;
            }
            if ((v1->mFlags & 8) != 0) {
                v1->mFlags &= 0xfff7;
            }
        }
    } else if (v6 == 1) {
        if (v2->mTouch == 1 && data_0210fec8.mUnk_02 <= v2->mY && v2->mY <= data_0210fec8.mUnk_06) {
            if (v2->mX < data_0210fec8.mUnk_00 + 0xa) {
                v1->mFlags |= 4;
            }
            if (v2->mX > data_0210fec8.mUnk_04 - 0xa) {
                v1->mFlags |= 8;
            }
        } else {
            if ((v1->mFlags & 4) != 0) {
                v1->mFlags &= 0xfffb;
            }
            if ((v1->mFlags & 8) != 0) {
                v1->mFlags &= 0xfff7;
            }
        }
    } else {
        if (v2->mTouch == 1 && data_0210fec8.mUnk_02 <= v2->mY && v2->mY <= data_0210fec8.mUnk_06 &&
            data_0210fec8.mUnk_00 <= v2->mX && v2->mX <= data_0210fec8.mUnk_04) {
            if (v2->mX == v1->mPrevTouchX && v2->mY == v1->mPrevTouchY) {
                v4 = 1;
            } else {
                v9 = (u16) (v6 == 2 ? 0 : 1);
                v7 = v2->mX - v1->mPrevTouchX;
                v8 = v2->mY - v1->mPrevTouchY;
                v10 = FX_Atan2Idx((s16) v7, (s16) v8);
                if (v9 * 0xffff / 4 <= v10 && v10 <= (v9 + 1) * 0xffff / 4) {
                    v4 = 1;
                } else {
                    v6 = data_0210fec0->mUnk_04[v1->mCutCount % data_0210fec0->mUnk_00] == 2 ? 2 : 3;
                    if (v6 * 0xffff / 4 <= v10 && v10 <= (v6 + 1) * 0xffff / 4) {
                        v4 = 1;
                    }
                }
            }
            v1->mPrevTouchX = v2->mX;
            v1->mPrevTouchY = v2->mY;
        }
        if (v4 == 0) {
            if ((v1->mFlags & 4) != 0) {
                v1->mFlags &= 0xfffb;
            }
            if ((v1->mFlags & 8) != 0) {
                v1->mFlags &= 0xfff7;
            }
        } else {
            if (v2->mY < data_0210fec8.mUnk_02 + 0xa) {
                v1->mFlags |= 4;
            }
            if (v2->mY > data_0210fec8.mUnk_06 - 0xa) {
                v1->mFlags |= 8;
            }
        }
    }
    if ((v1->mFlags & 4) == 0 || (v1->mFlags & 8) == 0) {
        return;
    }
    PlaySoundEffect(0x57);
    (*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v5]->mAlpha = 0x1f;
    SetPictureAnim((*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v5],
                   data_0210fec0->mUnk_04[v1->mCutCount % data_0210fec0->mUnk_00] + 5);
    v1->mCutCount++;
    v1->mFlags &= 0xfffb;
    v1->mFlags &= 0xfff7;
    v1->mStateFrames = 0;
    if (v1->mCutCount % data_0210fec0->mUnk_00 == 0) {
        v1->mFlags |= 0x80;
        v1->mUpdateCallback = func_0204bd80;
        return;
    }
    v11 = AddTask(func_0204be00, 0x15);
    v11->mUnk_1c = &v1->mFlags;
    v11->mUnk_20 = (struct Unk0206c5e8W *) v1->mCutCount;
    v11->mUnk_24 = 0;
    func_0204bc10(data_0210fec0->mUnk_04[v1->mCutCount % data_0210fec0->mUnk_00]);
}

void func_0204be00(void) {
    struct Unk02039430Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    struct Unk020b9ba8 *v7;

    v1 = GetCurrentTask();
    GetPressedTouch();
    v2 = (v1->mCutCount - 1) % data_0210fec0->mUnk_00 + 7;
    if ((*v1->mWorkCutCount & 0x80) != 0) {
        v1->mRemoveRequested = 1;
        return;
    }
    v3 = v1->mStateFrames;
    if (v3 < 0x14) {
        v1->mStateFrames = v3 + 1;
        if (v1->mStateFrames != 0x14) {
            return;
        }
        v4 = data_0210fed0[v2];
        v5 = v4->mX;
        v6 = v4->mY;
        FreePictureAndClearPointer((&data_0210fed0[v2]));
        data_0210fed0[v2] = CreatePicture(3, &data_0210ff90, 0, -1, 0);
        v7 = data_0210fec0;
        SetPictureCell(data_0210fed0[v2], v7->mUnk_04[(v1->mCutCount - 1) % v7->mUnk_00]);
        PlacePicture(data_0210fed0[v2], v5, v6, 1);
        return;
    }
    v1->mRemoveRequested = 1;
}

void func_0204bd80(void) {
    void (**v1)();
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    FreePictureAndClearPointer(data_0210feec);
    FreePictureAndClearPointer(data_0210fed0);
    v2 = CreatePicture(3, &data_0210ff90, -1, 0, 0);
    data_0210fed0[4] = v2;
    PlacePicture(v2, 0x82, 0x50, 1);
    *v1 = func_0204bd18;
}

void func_0204bd50(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_0204bd18(void) {
    struct Unk02034c84Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = (v1->mFlags & 0x80) != 0 ? 0 : 2;
    RecordStepResultWrapper(v2);
    SetClockState(0);
    v1->mUpdateCallback = func_0204bd50;
}

void func_0204bc10(s32 a0) {
    s32 v1;
    struct Unk02038e60Z *v3;
    struct Unk0210bc6c *v2;

    v3 = GetCurrentTask();
    v1 = v3->mCutCount % data_0210fec0->mUnk_00 + 7;
    if (a0 == 1) {
        v2 = data_0210fed0[v1];
        data_0210fec8.mUnk_02 = v2->mY - 8;
        data_0210fec8.mUnk_06 = v2->mY + 8;
        data_0210fec8.mUnk_00 = v2->mX - 0x20;
        data_0210fec8.mUnk_04 = v2->mX + 0x20;
    } else if (a0 == 0) {
        v2 = data_0210fed0[v1];
        data_0210fec8.mUnk_02 = v2->mY - 0x20;
        data_0210fec8.mUnk_06 = v2->mY + 0x20;
        data_0210fec8.mUnk_00 = v2->mX - 8;
        data_0210fec8.mUnk_04 = v2->mX + 8;
    } else {
        v2 = data_0210fed0[v1];
        data_0210fec8.mUnk_02 = v2->mY - 0x28;
        data_0210fec8.mUnk_06 = v2->mY + 0x28;
        data_0210fec8.mUnk_00 = v2->mX - 0x20;
        data_0210fec8.mUnk_04 = v2->mX + 0x20;
    }
    v2->mAlpha = 0x1f;
}

void func_0204bb48(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = GetCooking()->mUnk_14;
    if (v2 >= 2) {
        v2 = 1;
    }
    data_0210faa0 = v2;
    data_0210faa4 = &data_020b9878[(s16) v2];
    func_0204ba60();
    func_0204b978();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    LoadYaji();
    RequestNextScene(0);
    AddTask(func_0204b8b4, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_0204bb08;
    SetDisplaysOn(1);
}

void func_0204bb08(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x44; v1++) {
        data_0210fad8.mUnk_00[v1] = 0;
    }
    ReleaseCaption();
    func_0204b944();
}

s32 func_0204ba60(void) {
    s32 v1;
    struct BackgroundFileNames b0[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b0[0], 0);
    LoadBackground(&b0[1], 0);
    LoadPaletteRange(0, 1, 5, 8, data_020b9968);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}
