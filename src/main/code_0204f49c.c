#include "main/code_0204f49c.h"
#include "code_02003d08.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_0203058c.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0204ec4c.h"
#include "main/code_0204f2b8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_02110580;

char data_020ba858[16] = "%d_a00a.NCGR";
char data_020ba868[16] = "%d_a00a.NCLR";
char data_020ba878[16] = "%d_a00a.NSCR";
u8 data_020ba888[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct PictureFiles data_02110518;

static inline u16 func_0204faf0_inline(u16 a0) {
    struct RandomState *v1;

    v1 = GetRandomState();
    v1->mValue = v1->mMultiplier * v1->mValue + v1->mIncrement;
    if (a0 == 0) {
        return v1->mValue >> 0x10;
    }
    return ((v1->mValue >> 0x10) * a0) >> 0x10;
}

s32 func_0204faf0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    struct Unk0204faf0Z *v3;
    struct TouchState *v4;
    s32 v5;
    s32 v14;
    s32 v6;
    s16 v9;
    s16 v10;
    s32 v11;
    s32 v12;
    s32 v18;
    s32 v23;

    v3 = GetCurrentTask();
    v4 = GetTouch();
    v5 = 0;
    if (v3->mUnk_28 == -1 && IsPicturePressed(data_021105ec.mUnk_00[a0], v5) != 0) {
        v3->mUnk_28 = a0;
        v3->mUnk_52 = data_021105ec.mUnk_00[a0]->mX;
        v3->mUnk_54 = data_021105ec.mUnk_00[a0]->mY;
        v3->mUnk_56 = data_021105ec.mUnk_00[a0]->mPriority;
        PlaySoundEffect(0xb);
    }
    if (v3->mUnk_28 == a0) {
        if (v4->mTouch == 1) {
            data_021105ec.mUnk_00[a0]->mX = v4->mX;
            data_021105ec.mUnk_00[a0]->mY = v4->mY;
            data_021105ec.mUnk_00[a0]->mPriority = 0;
            data_021105ec.mUnk_00[0x12]->mX = -0x32;
            data_021105ec.mUnk_00[0x13]->mX = -0x32;
            return 1;
        }
        v6 = a3 * a3;
        v9 = data_021105ec.mUnk_00[a0]->mY - data_021105ec.mUnk_00[0xe]->mY;
        v10 = data_021105ec.mUnk_00[a0]->mX - data_021105ec.mUnk_00[0xe]->mX;
        if (v10 * v10 + v9 * v9 < v6) {
            if ((v3->mUnk_24 & 1) == 0) {
                for (v11 = 0; v11 < v3->mUnk_34; v11++) {
                    if (func_0204f98c(data_021105ec.mUnk_00[a0], data_021105ec.mUnk_00[v11 + 5], 0) != 0 &&
                        a0 != v11 + 5) {
                        v5 = 1;
                        break;
                    }
                }
            }
            if (v5 == 1) {
                v12 = a3 * 2;
                for (v14 = 0; v14 < 0x2710; v14++) {
                    v18 = 1;
                    data_021105ec.mUnk_00[a0]->mX = data_021105ec.mUnk_00[0xe]->mX - a3 + func_0204faf0_inline(v12);
                    data_021105ec.mUnk_00[a0]->mY = data_021105ec.mUnk_00[0xe]->mY - a3 + func_0204faf0_inline(v12);
                    for (v23 = 0; v23 < v3->mUnk_34; v23++) {
                        if (func_0204f98c(data_021105ec.mUnk_00[a0], data_021105ec.mUnk_00[v23 + 5], 0) != 0 &&
                            a0 != v23 + 5) {
                            v18 = 0;
                            break;
                        }
                    }
                    v9 = data_021105ec.mUnk_00[a0]->mY - data_021105ec.mUnk_00[0xe]->mY;
                    v10 = data_021105ec.mUnk_00[a0]->mX - data_021105ec.mUnk_00[0xe]->mX;
                    if (v10 * v10 + v9 * v9 < v6 && v18 == 1) {
                        break;
                    }
                }
                if (v14 == 0x2710) {
                    v3->mUnk_28 = -1;
                    func_0204f804();
                    data_021105ec.mUnk_00[a0]->mX = v3->mUnk_52;
                    data_021105ec.mUnk_00[a0]->mY = v3->mUnk_54;
                    data_021105ec.mUnk_00[a0]->mPriority = v3->mUnk_56;
                    return 0;
                }
            }
            if (v3->mUnk_38[a0] == 0) {
                v3->mUnk_32++;
                v3->mUnk_36++;
            }
            if (v3->mUnk_32 >= a1) {
                v3->mUnk_24 |= a2;
                v3->mUnk_32 = 0;
            }
            if (a4 != 0) {
                PlaySoundEffect(a4);
            }
            if (a0 == 0) {
                data_021105ec.mUnk_00[a0]->mPriority = 3;
            } else {
                data_021105ec.mUnk_00[a0]->mPriority = 0x10;
            }
            v3->mUnk_38[a0] = 1;
        } else {
            data_021105ec.mUnk_00[a0]->mX = v3->mUnk_52;
            data_021105ec.mUnk_00[a0]->mY = v3->mUnk_54;
            data_021105ec.mUnk_00[a0]->mPriority = v3->mUnk_56;
        }
        v3->mUnk_28 = -1;
        func_0204f804();
    }
    return 0;
}

void func_0204f9f4(void) {
    struct Unk0204faf0Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct RandomState *v5;
    struct RandomState *v6;

    v1 = GetCurrentTask();
    GetPressedTouch();
    v2 = v1->mUnk_24;
    if ((v2 & 8) != 0 && (v2 & 4) != 0) {
        for (v3 = 0; v3 < 3; v3++) {
            v4 = v3 + 0xf;
            if (IsPictureAnimFinished(data_021105ec.mUnk_00[v4]) != 0) {
                v5 = GetRandomState();
                v5->mValue = v5->mMultiplier * v5->mValue + v5->mIncrement;
                if ((u16) ((u32) ((v5->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                    SetPictureAnim(data_021105ec.mUnk_00[v4], 6);
                    v6 = GetRandomState();
                    v6->mValue = v6->mMultiplier * v6->mValue + v6->mIncrement;
                    data_021105ec.mUnk_00[v4]->mX = (u16) ((u32) ((v6->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

s32 func_0204f98c(void *a0, void *a1, s32 a2) {
    struct Rect b0;
    struct Rect b8;

    GetPictureRect(a0, &b0);
    GetPictureRect(a1, &b8);
    b0.mLeft = b0.mLeft + a2;
    b0.mRight = b0.mRight - a2;
    b0.mTop = b0.mTop + a2;
    b0.mBottom = b0.mBottom - a2;
    return DoRectsOverlap(&b0, &b8);
}

void func_0204f804(void) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = ((struct Unk0204faf0Z *) GetCurrentTask())->mUnk_24;
    if ((v1 & 1) == 0) {
        PlacePicture(data_021105ec.mUnk_00[0x12], 0xe6, 0x1e, 1);
        return;
    }
    if ((v1 & 2) == 0) {
        SetPictureAnim(data_021105ec.mUnk_00[0x12], 8);
        SetPictureAnim(data_021105ec.mUnk_00[0x13], 8);
        PlacePicture(data_021105ec.mUnk_00[0x12], 0xa0, 0x5f, 1);
        PlacePicture(data_021105ec.mUnk_00[0x13], 0x5c, 0x91, 1);
        PlacePicture(data_021105ec.mUnk_00[0x14], 0x20, 0x5f, 1);
        PlacePicture(data_021105ec.mUnk_00[0x15], 0x5c, 0x13, 1);
        return;
    }
    if ((v1 & 4) == 0) {
        v2 = 2;
        do {
            v3 = v2 + 0x12;
            v2++;
            data_021105ec.mUnk_00[v3]->mX = -0x32;
        } while (v2 < 4);
        SetPictureAnim(data_021105ec.mUnk_00[0x12], 2);
        SetPictureAnim(data_021105ec.mUnk_00[0x13], 0xa);
        PlacePicture(data_021105ec.mUnk_00[0x12], 0xb4, 0, 1);
        PlacePicture(data_021105ec.mUnk_00[0x13], 0x82, 0x3c, 1);
        return;
    }
    data_021105ec.mUnk_00[0x13]->mX = -0x32;
    SetPictureAnim(data_021105ec.mUnk_00[0x12], 8);
    PlacePicture(data_021105ec.mUnk_00[0x12], 0x14, 0xa2, 1);
}

void func_0204f73c(void) {
    struct Unk0204f73cZ *v1;
    struct CookingState *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    v1->mUnk_30 = 1;
    v3 = v2->mUnk_14;
    if (v3 >= 0xd) {
        v3 = 0xc;
    }
    data_021102c8 = v3;
    if (v3 == 2) {
        data_021102c8 = 1;
    }
    func_0204f588();
    func_0204f49c();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(0);
    AddTask(func_0204f3d4, 0x10)->mUnk_30 = v1->mUnk_30;
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_0204f700;
    SetDisplaysOn(1);
}

void func_0204f700(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x31; v1++) {
        data_0211031c.mUnk_00[v1] = 0;
    }
    func_0204f468();
}

s32 func_0204f588(void) {
    struct Unk0204f73cZ *v3 = GetCurrentTask();
    s32 v1;
    s32 v5;
    struct BackgroundFileNames b4[3] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 1, 5},
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
    };

    if (v3->mUnk_30 == 0) {
        v1 = 2;
    } else {
        v1 = 0;
    }
    OS_SPrintf((char *) (b4[0].mSource.mCharsName + 0x12), data_020ba858, v1);
    OS_SPrintf((char *) (b4[0].mSource.mPaletteName + 0x12), data_020ba868, v1);
    OS_SPrintf((char *) (b4[0].mSource.mScreenMapName + 0x12), data_020ba878, v1);
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    if (data_021102c8 != 0xb) {
        LoadBackground(&b4[0], 0);
    } else {
        LoadBackground(&b4[2], 0);
    }
    if (v3->mUnk_30 == 0 || data_021102c8 == 0xb) {
        LoadBackground(&b4[1], 0);
    }
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 8, data_020ba888);
    if (v3->mUnk_30 == 0 || data_021102c8 == 0xb) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    }
    v5 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v5;
    return v5;
}

void func_0204f49c(void) {
    void *v1 = GetCurrentTask();
    struct PictureFileNames b0[5] = {
        {{0, 0, "data/tonaki/obj/MG005_sp11.NCBR", "data/tonaki/obj/MG005_sp11.NCER", "data/tonaki/obj/MG005_sp11.NANR",
          "data/tonaki/obj/MG005_sp11.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER", "data/com/obj/MG012_up00.NANR",
          "data/com/obj/MG012_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&b0[0], 0x18, data_021102c8 + 0xa);
    if (data_021102c8 == 0xb) {
        SetPictureFileNumber(&b0[1], 0x15, 0);
    } else {
        SetPictureFileNumber(&b0[1], 0x15, 1);
    }
    LoadPictureFiles(&b0[0], &data_021103e0);
    LoadPictureFiles(&b0[1], &data_02110448);
    LoadPictureFiles(&b0[3], &data_02110518);
    LoadPictureFiles(&b0[4], &data_02110580);
    LoadPictureFiles(&b0[2], &data_021104b0);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}
