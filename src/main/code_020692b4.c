#include "main/code_020692b4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02056b40.h"
#include "main/code_020685ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 data_02113104;
struct PictureFiles data_02113170;

void (*data_020be66c[6])() = {func_020693dc,        func_020692b4,         AdvanceStuffSlideOut,
                              AdvanceStuffPushDown, AdvanceStuffShapeWrap, AdvanceStuffAddGarnish};
u8 data_020be864[32] = "data/yama/sp/MG057_sp12.NANR";
void (*data_02113100)();
struct PictureFiles data_02113108;
struct PictureFiles data_021131d8;
struct PictureFiles data_02113240[1];

void func_02069d40(s32 a0) {
    struct Picture *v1;
    struct Picture *v2;
    struct Picture *v3;

    GetCurrentTask();
    if (a0 == 0) {
        v1 = CreatePicture(1, &data_021132ac, 0, 2, 0x40);
        v1->mX = 0x80;
        v1->mY = 0x60;
        v2 = CreatePicture(1, &data_021132ac, 0, 2, 0x50);
        v2->mX = 0x80;
        v2->mY = 0x60;
        return;
    }
    v3 = CreatePicture(1, &data_021132ac, 0, 3, 0x40);
    v3->mX = 0x80;
    v3->mY = 0x60;
    v3->mPriority = 0x21;
}

void func_02069c8c(void) {
    struct Unk0202f834Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    data_02113100 = 0;
    v2 = GetCooking()->mUnk_14;
    data_02113104 = v2;
    if (v2 >= 3) {
        data_02113104 = 0;
    }
    func_02069bac();
    func_02069abc();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(func_02069a00, 0x10);
    v1->mUpdateCallback = func_02069c50;
    v1->mExitCallback = func_02069c34;
    SetDisplaysOn(1);
}

void func_02069c50(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02113100;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02113100 = 0;
    }
}

void func_02069c34(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_02069a88();
}

s32 func_02069bac(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b4, 0);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02069abc(void) {
    s32 v1;
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/yama/sp/MG048_sp00.NCBR", "data/yama/sp/MG048_sp00.NCER", 0, "data/yama/sp/MG048_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp10.NCBR", "data/yama/sp/MG057_sp10.NCER", 0, "data/yama/sp/MG057_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp01.NCBR", "data/yama/sp/MG057_sp01.NCER", 0, "data/yama/sp/MG057_sp01.NCLR"}},
    };

    v1 = (s32) data_020be864;
    b0[1].mSource.mNcbrName[0x16] = data_02113104 + 0x30;
    b0[1].mSource.mCellsName[0x16] = data_02113104 + 0x30;
    b0[1].mSource.mPaletteName[0x16] = data_02113104 + 0x30;
    if (data_02113104 == 2) {
        b0[1].mSource.mCellAnimsName = (char *) v1;
    } else {
        b0[1].mSource.mCellAnimsName = 0;
    }
    LoadPictureFiles(&b0[0], &data_02113108);
    LoadPictureFiles(&b0[1], &data_02113170);
    if (data_02113104 != 1) {
        LoadPictureFiles(&b0[2], &data_021131d8);
    } else {
        LoadPictureFiles(&b0[3], &data_021131d8);
    }
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(2, data_02113240);
}

void func_02069a88(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02113108;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02069a00(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    struct StuffPieceWork *v3;

    v1 = GetCurrentTask();
    PrintStepTitle(data_02113240);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    func_0206d550(0x39, 5);
    func_020697ac();
    for (v2 = 0; v2 < 0x3c; v2++) {
        v3 = (struct StuffPieceWork *) AddTask(StuffPieceInit, 0x11);
        v3->mWork = v1;
        v3->mIndex = v2;
    }
    v1->mUnk_00 = func_0206977c;
}

void func_020697ac(void) {
    struct Unk020693dcZ *v1;
    struct Picture *v3;
    struct Picture *v4;

    v1 = GetCurrentTask();
    v1->mUnk_1c = CreatePicture(1, &data_02113108, data_02113104 == 2, -1, 0);
    v1->mUnk_1c->mX = 0x40;
    v1->mUnk_1c->mY = 0x68;
    v1->mUnk_1c->mPriority = 0x32;
    v1->mUnk_20 = CreatePicture(1, &data_02113170, 1, -1, 0);
    v1->mUnk_20->mX = 0x40;
    v1->mUnk_20->mY = 0x68;
    v1->mUnk_20->mPriority = 0x28;
    v1->mUnk_24 = CreatePicture(1, &data_02113170, 0xf, -1, 0);
    v1->mUnk_24->mX = 0x40;
    v1->mUnk_24->mY = 0x68;
    v1->mUnk_24->mPriority = 0x1e;
    v1->mUnk_24->mAlpha = 0;
    if (data_02113104 == 2) {
        v1->mUnk_28 = CreatePicture(1, &data_02113170, 0x15, -1, 0);
        v1->mUnk_28->mX = 0x40;
        v1->mUnk_28->mY = 0x40;
        v1->mUnk_28->mPriority = 0x3c;
        v3 = CreatePicture(1, &data_02113170, 0x14, -1, 0);
        v3->mX = 0x40;
        v3->mY = 0x40;
        v3->mPriority = 0x37;
        v1->mUnk_2c = CreatePicture(1, &data_02113170, 0, 0, 0);
        v1->mUnk_2c->mX = 0x40;
        v1->mUnk_2c->mY = 0x68;
        v1->mUnk_2c->mPriority = 0x14;
        v1->mUnk_2c->mAlpha = 0;
        v1->mUnk_30 = CreatePicture(1, &data_02113170, 0x13, -1, 0);
        v1->mUnk_30->mX = 0x40;
        v1->mUnk_30->mY = 0x70;
        v1->mUnk_30->mPriority = 0x14;
        v1->mUnk_30->mAlpha = 0;
    }
    v4 = CreatePicture(1, &data_021131d8, 0, -1, 0);
    v4->mX = 0xb8;
    v4->mY = 0x60;
    v4->mPriority = 0x3c;
}

void func_0206977c(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = func_020696c0;
}

void func_020696c0(void) {
    struct Unk020693dcZ *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = 0;
    data_020be66c[v1->mUnk_48]();
    if (v1->mUnk_48 == 0 && (GetClockState() == 2 || v1->mUnk_4c == 5 || v1->mUnk_44 == 0x3c)) {
        v2 = 1;
    }
    if ((u32) (v1->mUnk_48 - 3) <= 2 && GetClockState() == 2 && v1->mUnk_38 != 2) {
        v2 = 1;
    }
    if (v2 != 1) {
        return;
    }
    v1->mUnk_54 = 0;
    FreePicturesWithFlags(0x1000);
    SetClockState(0);
    v1->mUnk_00 = func_02069640;
}

void func_02069640(void) {
    struct Unk020693dcZ *v1;
    s32 v2;

    v1 = GetCurrentTask();
    if (v1->mUnk_54 == 0) {
        v2 = v1->mUnk_50;
        if (v2 == 0xa) {
            RecordStepResult(0);
        } else if (v2 >= 5) {
            RecordStepResult(1);
        } else {
            RecordStepResult(2);
        }
    }
    v1->mUnk_54 = v1->mUnk_54 + 1;
    if (GetStepStatus() == 3) {
        data_02113100 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_020693dc(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    struct TouchPoint *v3;
    struct TouchState *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v15;
    s32 v11;
    s32 v12;
    s32 v17;
    s32 v18;
    s32 v16;
    s32 v13;
    s32 v14;
    s32 v19;
    s32 v20;

    v1 = GetCurrentTask();
    if (v1->mUnk_58 == 0) {
        ShowYajiAnim8(0xb8, 0x60);
        v1->mUnk_58 = 1;
    }
    v2 = v1->mUnk_38;
    if (v2 == 0) {
        if (v1->mUnk_40 != 0) {
            FreePicturesWithFlags(0x1000);
            v1->mUnk_58 = 0;
            v1->mUnk_48 = 1;
            return;
        }
        v3 = GetPressedTouch();
        if (GetPressedTouch()->mPressed == 1) {
            v1->mUnk_54 = 0;
            if (v1->mUnk_3c != 0) {
                v1->mUnk_3c = 0;
                FreePicturesWithFlags(0x1000);
            }
            v1->mUnk_34 = v3->mX;
            v1->mUnk_36 = v3->mY;
            StuffCreateTrailPicture();
            PlaySoundEffect(0x1c);
            SetYajiState(6);
            v1->mUnk_38 = 1;
            return;
        }
        if (v1->mUnk_3c == 0) {
            return;
        }
        v1->mUnk_54 = v1->mUnk_54 + 1;
        if (v1->mUnk_54 != 0x1e) {
            return;
        }
        FreePicturesWithFlags(0x1000);
        SetYajiState(-5);
        v1->mUnk_3c = 0;
        v1->mUnk_54 = 0;
        return;
    }
    if (v2 != 1) {
        return;
    }
    v4 = GetTouch();
    if (v4->mTouch == 1) {
        v5 = v4->mY;
        v6 = v1->mUnk_36;
        if (v6 < v5 + 2 && v6 > v5 - 2) {
            v7 = v4->mX;
            v8 = v1->mUnk_34;
            if (v8 >= v7 + 2 || v8 <= v7 - 2) {
                goto l100;
            }
        } else {
        l100:;
            v9 = v5 - v6;
            v10 = v4->mX - v1->mUnk_34;
            v11 = v10 * v10 + v9 * v9;
            v12 = FX_Atan2Idx(v9, v10);
            v13 = v1->mUnk_34;
            v14 = v1->mUnk_36;
            v15 = 0;
            if (v11 > 0) {
                v16 = v12 >> 4 << 1;
                v17 = ((s16 *) data_0207c53c)[v16 + 1];
                v18 = ((s16 *) data_0207c53c)[v16];
                do {
                    v19 = (s32) (u32) v15 * v17;
                    v20 = (s32) (u32) v15 * v18;
                    v1->mUnk_34 = v13 + v19 / 0x1000;
                    v1->mUnk_36 = v14 + v20 / 0x1000;
                    StuffCreateTrailPicture();
                    if (v1->mUnk_3c > 0x60) {
                        v1->mUnk_38 = 0;
                        break;
                    }
                    v15 += 4;
                } while (v11 > v15 * v15);
            }
            v1->mUnk_34 = v4->mX;
            v1->mUnk_36 = v4->mY;
        }
    } else {
        v1->mUnk_38 = 0;
    }
    if (v1->mUnk_38 != 0) {
        return;
    }
    StopSound(0x1c);
}

void func_020692b4(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v1->mUnk_54 = v1->mUnk_54 + 1;
    v2 = v1->mUnk_54;
    if (v2 < 0x10) {
        return;
    }
    if (v2 != 0x10) {
        return;
    }
    v1->mUnk_54 = 0;
    if (data_02113104 == 2) {
        SetPictureCell(v1->mUnk_20, 2);
    }
    v3 = v1->mUnk_40;
    if (v3 >= 0xf) {
        SetPictureCell(v1->mUnk_24, 0x12);
        if (data_02113104 == 1) {
            SetPictureCell(v1->mUnk_20, 0x15);
        }
    } else if (v3 >= 0xa) {
        SetPictureCell(v1->mUnk_24, 0x11);
    } else if (v3 >= 5) {
        SetPictureCell(v1->mUnk_24, 0x10);
    } else {
        SetPictureCell(v1->mUnk_24, 0xf);
    }
    v1->mUnk_24->mAlpha = 0x1f;
    v4 = data_02113104;
    if (v4 == 1) {
        v1->mUnk_48 = 3;
        return;
    }
    if (v4 != 2) {
        v1->mUnk_48 = 2;
        return;
    }
    v1->mUnk_48 = 4;
    v1->mUnk_2c->mX = 0x40;
    v1->mUnk_2c->mY = 0x68;
    v1->mUnk_2c->mAlpha = 0x1f;
}
