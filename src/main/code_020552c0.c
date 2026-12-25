#include "main/code_020552c0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020546d8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020553c0X data_020bb8e0[16] = {
    {0x7f, 0x70}, {0x8b, 0x63}, {0x91, 0x78}, {0x7f, 0x85}, {0x6e, 0x7b}, {0x6b, 0x67}, {0x78, 0x59}, {0x9d, 0x68},
    {0x94, 0x54}, {0x9f, 0x89}, {0x66, 0x8f}, {0x5b, 0x73}, {0x60, 0x5c}, {0x8e, 0x8b}, {0x75, 0x90}, {0xa8, 0x78}};
s32 data_021115c0;
void (*data_021115c4)();
struct PictureFiles data_021115c8;

u8 data_020bb920[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct PictureFiles data_02111488;
struct PictureFiles data_021114f0;
struct PictureFiles data_02111558;

void func_02055e20(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    ShowYajiEx(0x80, 0x70, 0, 7, 0);
    *v1 = func_02055ddc;
}

void func_02055ddc(void) {
    struct Unk0205596cZ *v1;

    v1 = GetCurrentTask();
    func_02055a6c();
    if (v1->mUnk_2c < v1->mUnk_40 && GetClockState() != 2) {
        return;
    }
    SetClockState(0);
    v1->mUnk_00 = func_0205596c;
}

void func_02055a6c(void) {
    struct Unk0205596cZ *v1;
    struct CookingState *v2;
    s32 v3;
    struct TouchState *v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v15;
    s32 v11;
    s32 v12;
    s32 v14;
    struct RandomState *v16;
    struct Unk020558bcY *v17;
    s32 v18;
    s32 v19;
    s32 v20;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    v4 = GetTouch();
    v3 = v1->mUnk_30;
    if (v3 == 0) {
        if (IsPictureDown(v1->mUnk_1c, 0) == 0) {
            return;
        }
        SetYajiStateEx(2, 0);
        v1->mUnk_30 = v4->mX - v1->mUnk_1c->mX;
        v1->mUnk_3c = 0;
        return;
    }
    if (v4->mTouch == 1) {
        v5 = v4->mX - v3;
        v6 = data_021115c0 == 1 ? 0x80 : 0x98;
        if (v5 < 0x40) {
            v5 = 0x40;
        } else if (v5 > v6) {
            v5 = v6;
        }
        v7 = v1->mUnk_1c;
        v8 = v7->mX;
        v7->mX = v5;
        v9 = v5 - v8;
        if (v1->mUnk_38 != 0x200) {
            if (v2->mCookMode == 4) {
                v10 = v2->mStage.mStageIndex;
                v11 = (v9 < 0 ? -v9 : v9) / (v10 + 4);
                v1->mUnk_38 = v11 * (v10 + 1) + v1->mUnk_38;
            } else {
                v12 = v9 < 0 ? -v9 : v9;
                v11 = v12 / 4;
                v1->mUnk_38 = v1->mUnk_38 + v11;
            }
            if (v1->mUnk_38 >= 0x200) {
                ShowYajiAnimEx(0x80, 0x90, 1, 1);
                v1->mUnk_38 = 0x200;
            }
        } else {
            v11 = (v9 < 0 ? -v9 : v9) / 0x10;
        }
        v1->mUnk_2c = v1->mUnk_2c + v11;
        v14 = v1->mUnk_40;
        if (v1->mUnk_2c > v14) {
            v1->mUnk_2c = v14;
        }
        if (v11 != 0) {
            if (v9 > 0 && v1->mUnk_3c != 1) {
                PlaySoundEffect(0x4c);
                v1->mUnk_3c = 1;
            } else if (v9 < 0 && v1->mUnk_3c != 2) {
                PlaySoundEffect(0x4d);
                v1->mUnk_3c = 2;
            }
        }
        for (v15 = 0; v15 < v11; v15++) {
            v16 = GetRandomState();
            v16->mValue = v16->mMultiplier * v16->mValue + v16->mIncrement;
            if ((u16) ((u32) ((v16->mValue >> 0x10) * 3) >> 0x10) == 0) {
                v17 = (struct Unk020558bcY *) AddTask(func_020558bc, 0x10);
                v17->mUnk_20 = v1->mUnk_1c->mX + 0x20;
                v17->mUnk_20 = v17->mUnk_20 + (v9 > 0 ? v15 * -4 : v15 * 4);
                v17->mUnk_22 = 0xa0;
            }
        }
        if (data_021115c0 == 1) {
            v18 = v1->mUnk_2c * 0x38 / v1->mUnk_40;
            v1->mUnk_1c->mY = v18 + 0x22;
            SetImagePictureRect(v1->mUnk_1c, 0, 0, 0x40, (u16) (0x60 - v18));
            v19 = (v1->mUnk_2c << 5) / v1->mUnk_40;
        } else {
            v20 = (v1->mUnk_2c << 5) / v1->mUnk_40;
            v1->mUnk_1c->mY = v20 + 0x52;
            SetImagePictureRect(v1->mUnk_1c, 0x40, 0, 0x28, (u16) (0x30 - v20));
            v19 = (v1->mUnk_2c << 4) / v1->mUnk_40;
        }
        v1->mUnk_28->mY = 0xd8 - v19;
        return;
    }
    SetYajiStateEx(-1, 0);
    v1->mUnk_30 = 0;
}

void func_0205596c(void) {
    struct Unk0205596cZ *v1;
    struct CookingState *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    if (v1->mUnk_34 == 0) {
        if (v2->mCookMode == 4) {
            v2->mStage.mPoints = v2->mStage.mStageIndex;
            if (v1->mUnk_2c >= v1->mUnk_40) {
                if (v2->mStage.mStageIndex == v2->mStage.mStageCount - 1) {
                    v2->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                v2->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            v3 = v1->mUnk_40;
            v4 = v1->mUnk_2c;
            if (v4 == v3) {
                RecordStepResult(0);
            } else {
                v5 = v3 << 3;
                if (v4 >= v5 / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (GetStepStatus() == 3) {
        data_021115c4 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_020558bc(void) {
    struct Unk020558bcY *v1;
    s32 v2;
    struct RandomState *v3;

    v1 = GetCurrentTask();
    v2 = data_021115c0 == 1 ? 0 : 3;
    v3 = GetRandomState();
    v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
    v1->mUnk_1c = CreatePicture(1, &data_021115c8, 0, v2 + (u16) ((u32) ((v3->mValue >> 0x10) * 3) >> 0x10), 0);
    v1->mUnk_1c->mX = v1->mUnk_20;
    v1->mUnk_1c->mY = v1->mUnk_22;
    v1->mUnk_1c->mPriority = 0x1c;
    v1->mUnk_00 = func_0205588c;
}

void func_0205588c(void) {
    struct Unk020558bcY *v1;

    v1 = GetCurrentTask();
    if (IsPictureAnimFinished(v1->mUnk_1c) == 0) {
        return;
    }
    FreePictureAndClearPointer(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_0205580c(void) {
    struct Unk020556d0Y *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = CreatePicture(1, &data_021115c8, data_021115c0 == 1 ? 3 : 0xc, -1, 0);
    v1->mUnk_1c->mX = 0x80;
    v1->mUnk_1c->mY = 0x58;
    v1->mUnk_1c->mPriority = 0x1c;
    v1->mUnk_00 = func_0205575c;
}

void func_0205575c(void) {
    struct Unk020556d0Y *v1;
    struct Unk0205596cZ *v2;

    v1 = GetCurrentTask();
    if (GetClockState() == 0) {
        return;
    }
    v1->mUnk_1c->mY = (v1->mUnk_20->mUnk_38 << 3) / 0x200 + 0x58;
    v2 = v1->mUnk_20;
    if (v2->mUnk_38 != 0x200) {
        return;
    }
    if (IsPicturePressed(v2->mUnk_20, 0) == 0) {
        return;
    }
    SetYajiStateEx(4, 1);
    PlaySoundEffect(0x4e);
    SetPictureCell(v1->mUnk_1c, data_021115c0 == 1 ? 4 : 0xd);
    v1->mUnk_00 = func_020556d0;
    v1->mUnk_20->mUnk_38 = 0;
}

void func_020556d0(void) {
    struct Unk020556d0Y *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24;
    if (v2 <= 0x10) {
        v1->mUnk_1c->mY = v2 * 0x38 / 0x10 + 0x60;
        return;
    }
    v1->mUnk_24 = 0;
    v1->mUnk_1c->mY = 0x58;
    SetPictureCell(v1->mUnk_1c, data_021115c0 == 1 ? 3 : 0xc);
    v1->mUnk_00 = func_0205575c;
}

void func_0205563c(void) {
    struct Unk0202f834Z *v1;

    v1 = GetCurrentTask();
    data_02111484 = 0;
    func_02055558();
    func_020554ec();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(func_02055474, 0x10);
    v1->mUpdateCallback = func_02055600;
    v1->mExitCallback = func_020555e4;
    SetDisplaysOn(1);
}

void func_02055600(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02111484;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02111484 = 0;
    }
}

void func_020555e4(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_020554b8();
}

s32 func_02055558(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4, 0);
    LoadPaletteRange(0, 1, 5, 5, data_020bb920);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_020554ec(void) {
    struct PictureFileNames b0[2] = {
        {{0, 0, "data/yama/sp/MG007_sp00.NCBR", "data/yama/sp/MG007_sp00.NCER", 0, "data/yama/sp/MG007_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&b0[0], &data_02111488);
    LoadPictureFiles(&b0[1], &data_02111558);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(2, &data_021114f0);
}

void func_020554b8(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02111488;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02055474(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    PrintStepTitle(&data_021114f0);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x4b0);
    func_020553c0();
    *v1 = func_02055278;
}

void func_020553c0(void) {
    struct Unk020550dcZ *v1;
    struct Unk0210bc6c *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_02111558, 0, -1, 0);
    v2->mX = 0x80;
    v2->mY = 0x60;
    v2->mPriority = 0x3f;
    for (v3 = 0; v3 < 0x10; v3++) {
        v1->mUnk_1c[v3] = (struct Unk020552c0Y *) AddTask(func_020552c0, 0x10);
        v1->mUnk_1c[v3]->mUnk_2c = data_020bb8e0[v3].mUnk_00;
        v1->mUnk_1c[v3]->mUnk_2e = data_020bb8e0[v3].mUnk_02 - 0x10;
        v1->mUnk_1c[v3]->mUnk_30 = v3 + 0xa;
    }
}

void func_020552c0(void) {
    struct Unk020552c0Y *v1;
    struct RandomState *v2;

    v1 = GetCurrentTask();
    v2 = GetRandomState();
    v2->mValue = v2->mMultiplier * v2->mValue + v2->mIncrement;
    v1->mUnk_24 = (u16) ((u32) ((v2->mValue >> 0x10) * 3) >> 0x10) * 5;
    v1->mUnk_1c = CreatePicture(1, &data_02111488, v1->mUnk_24, -1, 0);
    v1->mUnk_1c->mX = v1->mUnk_2c;
    v1->mUnk_1c->mY = v1->mUnk_2e;
    v1->mUnk_1c->mPriority = v1->mUnk_30;
    v1->mUnk_20 = CreatePicture(1, &data_02111488, v1->mUnk_24 + 4, -1, 0);
    v1->mUnk_20->mX = v1->mUnk_2c;
    v1->mUnk_20->mY = v1->mUnk_2e;
    v1->mUnk_20->mPriority = 0x3e;
    v1->mUnk_20->mAlpha = 0;
    v1->mUnk_00 = func_020552b4;
}
