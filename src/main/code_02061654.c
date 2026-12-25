#include "main/code_02061654.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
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
#include "main/code_02053080.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_02060ab8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*data_02112598)();
struct PictureFiles data_021125dc;

char data_0211259c[64];
struct PictureFiles data_02112644[1];
struct PictureFiles data_021126ac[1];
struct PictureFiles data_02112714[1];

void func_020621dc(void) {
    struct Unk0202f834Z *v1;
    struct CookingState *v2;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    data_02112598 = 0;
    if (v2->mCookMode == 4) {
        v2->mStage.mStageCount = 3;
    }
    func_020620fc();
    func_02062070();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(func_02061eac, 0x10);
    v1->mUpdateCallback = func_020621a0;
    v1->mExitCallback = func_02062184;
    SetDisplaysOn(1);
}

void func_020621a0(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02112598;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02112598 = 0;
    }
}

void func_02062184(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_0206203c();
}

s32 func_020620fc(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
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

void func_02062070(void) {
    struct PictureFileNames b0[3] = {
        {{0, 0, "data/yama/sp/MG035_sp00.NCBR", "data/yama/sp/MG035_sp00.NCER", 0, "data/yama/sp/MG035_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG035_sp10.NCBR", "data/yama/sp/MG035_sp10.NCER", 0, "data/yama/sp/MG035_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", 0, "data/com/obj/MG_b_ksp02.NCLR"}},
    };

    LoadPictureFiles(&b0[0], &data_021125dc);
    LoadPictureFiles(&b0[1], data_02112644);
    LoadPictureFiles(&b0[2], data_021126ac);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(2, data_02112714);
    InitBubble(data_02112714);
}

void func_0206203c(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_021125dc;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02061eac(void) {
    struct Unk0206191cZ *v1;
    struct CookingState *v2;
    struct RandomState *v3;
    struct RandomState *v4;
    struct RandomState *v5;
    s32 v6;
    struct Unk02061590W *v7;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    PrintStepTitle(data_02112714);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    v1->mUnk_38 = 0x12c;
    v3 = GetRandomState();
    v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
    if ((u16) (((v3->mValue >> 0x10) * 2) >> 0x10) == 0) {
        v4 = GetRandomState();
        v4->mValue = v4->mMultiplier * v4->mValue + v4->mIncrement;
        v1->mUnk_38 -= (u16) (((v4->mValue >> 0x10) * 5) >> 0x10) * 0xa;
    } else {
        v5 = GetRandomState();
        v5->mValue = v5->mMultiplier * v5->mValue + v5->mIncrement;
        v1->mUnk_38 = (u16) (((v5->mValue >> 0x10) * 5) >> 0x10) * 0xa + v1->mUnk_38;
    }
    v1->mUnk_3c = 0x258;
    if (v2->mCookMode == 4) {
        v1->mUnk_40 = 5 - (v2->mStage.mStageIndex << 1);
    } else {
        v1->mUnk_40 = 5;
    }
    func_02061dd4();
    for (v6 = 0; v6 < 0x3c; v6++) {
        v7 = (struct Unk02061590W *) AddTask(func_02061654, 0x11);
        v7->mUnk_24 = v1;
        v7->mUnk_28 = v6;
    }
    AddTask(func_02061218, 0x12)->mUnk_28 = (s32) v1;
    v1->mUnk_00 = func_02061d6c;
}

void func_02061dd4(void) {
    struct Unk0206191cZ *v1;
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_021125dc, 2, -1, 0);
    v2->mX = 0x80;
    v2->mY = 0x60;
    v2->mPriority = 0x1e;
    v1->mUnk_1c = CreatePicture(1, data_021126ac, 0, -1, 0);
    v1->mUnk_1c->mX = 0x80;
    v1->mUnk_1c->mY = 0x48;
    v1->mUnk_1c->mPriority = 0x1d;
    v1->mUnk_20 = CreatePicture(1, &data_021125dc, 0x22, -1, 0);
    v1->mUnk_20->mX = 0x5a;
    v1->mUnk_20->mY = 0x95;
    v1->mUnk_20->mPriority = 0x1d;
}

void func_02061d6c(void) {
    struct Unk0206191cZ *v1;

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    if (v1->mUnk_34 == 0) {
        PlaySoundEffect(0x19);
        v1->mUnk_34 = 1;
    }
    if (v1->mUnk_30 < 0x3c) {
        return;
    }
    v1->mUnk_24 = 1;
    v1->mUnk_34 = 0;
    v1->mUnk_30 = v1->mUnk_34;
    v1->mUnk_00 = func_02061bec;
}

void func_02061bec(void) {
    struct Unk0206191cZ *v1 = GetCurrentTask();
    char *b0[5] = {"Measure$%s grams$", "Measure$%s grams$", "Measure$%s grams$", "Measure$%s grams$",
                   "Measure$%s grams$"};
    char *b20[5] = {"Measure$%s grams$by ", "Measure$%s grams$by ", "Measure$%s grams$by ", "Measure$%s grams$by ",
                    "Measure$%s grams$by "};
    char *b40[5] = {" times.", " times.", " times.", " times.", " times."};

    v1->mUnk_34++;
    v1->mUnk_1c->mY = (data_0207c53c[(v1->mUnk_34 << 15) / 8 >> 4].mUnk_00[0] << 2) / 0x1000 + 0x48;
    if (v1->mUnk_34 != 8) {
        return;
    }
    v1->mUnk_34 = 0;
    SetClockState(1);
    if (v1->mUnk_40 == 1) {
        OS_SPrintf((char *) data_0211259c, b0[GetLanguage()], FormatPaddedNumber(v1->mUnk_38, 0));
    } else {
        OS_SPrintf((char *) data_0211259c, b20[GetLanguage()], FormatPaddedNumber(v1->mUnk_38, 0));
    }
    func_020537b8(data_0211259c, FormatPaddedNumber(v1->mUnk_40, 0));
    func_020537b8(data_0211259c, b40[GetLanguage()]);
    ShowBubble(data_0211259c);
    v1->mUnk_00 = func_0206191c;
}

void func_0206191c(void) {
    struct Unk0206191cZ *v1;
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
    s32 v21;

    v1 = GetCurrentTask();
    v3 = GetPressedTouch();
    if (v1->mUnk_2c == 0) {
        if (IsPicturePressed(v1->mUnk_20, 0) != 0) {
            PlaySoundEffect(0x60);
            v1->mUnk_24 = v1->mUnk_24 ^ 2;
        } else if (GetPressedTouch()->mPressed == 1) {
            v1->mUnk_34 = 0;
            if (v1->mUnk_30 != 0) {
                v1->mUnk_30 = 0;
                FreePicturesWithFlags(0x1000);
            }
            v1->mUnk_28 = v3->mX;
            v1->mUnk_2a = v3->mY;
            func_02060f74();
            PlaySoundEffect(0x1c);
            SetYajiState(6);
            v1->mUnk_2c = 1;
            v1->mUnk_44 = 2;
        } else if (v1->mUnk_30 != 0) {
            v1->mUnk_34 = v1->mUnk_34 + 1;
            if (v1->mUnk_34 == 0x1e) {
                FreePicturesWithFlags(0x1000);
                v1->mUnk_30 = 0;
                v1->mUnk_34 = 0;
            }
        } else {
            v21 = v1->mUnk_44;
            if (v21 == 0) {
                ShowYajiAnim8(0x80, 0x48);
                v1->mUnk_44 = 1;
            } else if (v21 >= 2 && (v1->mUnk_44 = v21 + 1) == 0xb4) {
                v1->mUnk_44 = 0;
            }
        }
    } else if (v1->mUnk_2c == 1) {
        v4 = GetTouch();
        if (v4->mTouch == 1) {
            v5 = v4->mY;
            v6 = v1->mUnk_2a;
            if (v6 < v5 + 2 && v6 > v5 - 2) {
                v7 = v4->mX;
                v8 = v1->mUnk_28;
                if (v8 >= v7 + 2 || v8 <= v7 - 2) {
                    goto l103;
                }
            } else {
            l103:;
                v9 = v5 - v6;
                v10 = v4->mX - v1->mUnk_28;
                v11 = v10 * v10 + v9 * v9;
                v12 = FX_Atan2Idx(v9, v10);
                v13 = v1->mUnk_28;
                v14 = v1->mUnk_2a;
                v15 = 0;
                if (v11 > 0) {
                    v16 = v12 >> 4 << 1;
                    v17 = ((s16 *) data_0207c53c)[v16 + 1];
                    v18 = ((s16 *) data_0207c53c)[v16];
                    do {
                        v19 = (s32) (u32) v15 * v17;
                        v20 = (s32) (u32) v15 * v18;
                        v1->mUnk_28 = v13 + v19 / 0x1000;
                        v1->mUnk_2a = v14 + v20 / 0x1000;
                        func_02060f74();
                        if (v1->mUnk_30 > 0x100) {
                            v1->mUnk_2c = 0;
                            break;
                        }
                        v15 += 2;
                    } while (v11 > v15 * v15);
                }
                v1->mUnk_28 = v4->mX;
                v1->mUnk_2a = v4->mY;
            }
        } else {
            v1->mUnk_2c = 0;
        }
        if (v1->mUnk_2c == 0) {
            StopSound(0x1c);
        }
    }
    if (GetClockState() != 2 && v1->mUnk_3c > v1->mUnk_38 && v1->mUnk_40 != 0) {
        return;
    }
    FreePicturesWithFlags(0x1000);
    v1->mUnk_24 = 1;
    v1->mUnk_34 = 0;
    SetClockState(0);
    StopSound(0x1c);
    v1->mUnk_00 = func_02061814;
}

void func_02061814(void) {
    struct Unk0206191cZ *v1;
    struct CookingState *v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    if (v1->mUnk_34 == 0) {
        if (v2->mCookMode == 4) {
            v2->mStage.mPoints = v2->mStage.mStageIndex;
            v3 = v1->mUnk_38 - v1->mUnk_3c;
            if (v3 < 0) {
                v3 = -v3;
            }
            if (v3 <= 0x14) {
                if (v2->mStage.mStageIndex == v2->mStage.mStageCount - 1) {
                    v2->mStage.mOutcome = 2;
                }
                if (v3 == 0) {
                    RecordStepResult(0);
                } else {
                    RecordStepResult(1);
                }
            } else {
                v2->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            v4 = v1->mUnk_38 - v1->mUnk_3c;
            if (v4 < 0) {
                v4 = -v4;
            }
            if (v4 == 0) {
                RecordStepResult(0);
            } else if (v4 <= 0x14) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (GetStepStatus() == 3) {
        data_02112598 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_02061654(void) {
    struct Unk02061590W *v1;
    struct RandomState *v2;
    u16 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = GetCurrentTask();
    v2 = GetRandomState();
    v2->mValue = v2->mMultiplier * v2->mValue + v2->mIncrement;
    v3 = ((v2->mValue >> 0x10) * 6) >> 0x10;
    v4 = GetCooking()->mUnk_14 == 0 ? 0 : 0xc;
    v1->mUnk_1c = CreatePicture(1, data_02112644, v4 + v3, -1, 0);
    v1->mUnk_20 = CreatePicture(1, data_02112644, v4 + 6 + v3, -1, 0);
    v5 = v1->mUnk_28;
    if (v5 >= 0x28) {
        v5 -= 0x28;
        v6 = 0x14;
        v7 = 0x32;
    } else if (v5 >= 0x18) {
        v5 -= 0x18;
        v6 = 0x10;
        v7 = 0x28;
    } else if (v5 >= 0xc) {
        v5 -= 0xc;
        v6 = 0xc;
        v7 = 0x1e;
    } else if (v5 >= 4) {
        v6 = 8;
        v7 = 0x14;
        v5 -= 4;
    } else {
        v6 = 4;
        v7 = 0xa;
    }
    v8 = v7 * ((s16 *) data_0207c53c)[(u16) ((v5 << 0x10) / v6) >> 4 << 1];
    v1->mUnk_1c->mX = v8 / 0x1000 + 0x80;
    v9 = v7 / 2 * ((s16 *) data_0207c53c)[((u16) ((v5 << 0x10) / v6) >> 4 << 1) + 1];
    v1->mUnk_38 = v9 / 0x1000;
    v1->mUnk_1c->mY = v1->mUnk_38 - 0x3c;
    v1->mUnk_1c->mPriority = 0x17;
    v1->mUnk_20->mX = v1->mUnk_1c->mX;
    v1->mUnk_20->mY = v1->mUnk_1c->mY;
    v1->mUnk_20->mPriority = 0x18;
    v1->mUnk_00 = func_02061590;
}
