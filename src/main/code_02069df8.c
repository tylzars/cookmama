#include "main/code_02069df8.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02067940.h"
#include "main/code_020692b4.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*data_021132a8)();
struct PictureFiles data_02113314;

struct PictureFiles data_021132ac;

void func_0206a9e4(void) {
    struct Unk02008cf8B *v1;
    struct CookingState *v2;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    data_021132a8 = 0;
    if (v2->mCookMode == 4) {
        v2->mStage.mStageCount = 5;
    }
    func_0206a904();
    func_0206a8a0();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(func_0206a7b8, 0x10);
    v1->mUnk_00 = func_0206a9a8;
    v1->mUnk_14 = func_0206a98c;
    SetDisplaysOn(1);
}

void func_0206a9a8(void) {
    struct Unk02008cf8B *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_021132a8;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = FadeOutToNextScene;
        data_021132a8 = 0;
    }
}

void func_0206a98c(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_0206a86c();
}

s32 func_0206a904(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/yama/bg/MG_bg60_b00.NCGR", "data/yama/bg/MG_bg60_b00.NCLR", "data/yama/bg/MG_bg60_b00.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0206a8a0(void) {
    struct PictureFileNames b0 = {{0, 0, "data/yama/sp/MG060_sp00.NCBR", "data/yama/sp/MG060_sp00.NCER",
                                   "data/yama/sp/MG060_sp00.NANR", "data/yama/sp/MG060_sp00.NCLR"}};

    LoadPictureFiles(&b0, &data_021132ac);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(2, &data_02113314);
}

void func_0206a86c(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_021132ac;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 2);
}

void func_0206a7b8(void) {
    struct Unk0206a518Y *v1 = GetCurrentTask();
    struct CookingState *v2 = GetCooking();
    s16 b0[5] = {0x0e10, 0x0bb8, 0x0960, 0x0708, 0x05dc};

    PrintStepTitle(&data_02113314);
    func_0206ce78(&v1->mUnk_48, 0x1e);
    AddTask(InitClock, 0x15);
    if (v2->mCookMode == 4) {
        SetClockFrameCount(b0[v2->mStage.mStageIndex]);
    } else {
        SetClockFrameCount(0xe10);
    }
    func_0206a6a4();
    v1->mUnk_00 = func_0206a668;
}

void func_0206a6a4(void) {
    struct Unk0206a518Y *v1;
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_021132ac, 7, -1, 0);
    v2->mX = 0x80;
    v2->mY = 0x60;
    v2->mPriority = 0xa;
    v1->mUnk_1c = CreatePicture(1, &data_021132ac, 1, -1, 1);
    v1->mUnk_1c->mX = 0x80;
    v1->mUnk_1c->mY = 0x60;
    v1->mUnk_1c->mPriority = 0x28;
    v1->mUnk_20 = CreatePicture(1, &data_021132ac, 0, -1, 0);
    v1->mUnk_20->mX = 0x80;
    v1->mUnk_20->mY = -0x20;
    v1->mUnk_20->mPriority = 0x1e;
    v1->mUnk_24 = CreatePicture(1, &data_021132ac, 5, -1, 0);
    v1->mUnk_24->mX = 0x80;
    v1->mUnk_24->mY = -0x30;
    v1->mUnk_24->mPriority = 0x23;
}

void func_0206a668(void) {
    struct Unk0206a518Y *v1;

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    ShowYajiAnim0(0x80, 0x60);
    v1->mUnk_00 = func_0206a518;
}

void func_0206a518(void) {
    struct Unk0206a518Y *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;

    v1 = GetCurrentTask();
    func_02069df8();
    if (v1->mUnk_28 != 2) {
        func_0206a15c();
    } else {
        v2 = v1->mUnk_24;
        if (v2->mY > -0x30) {
            v1->mUnk_3c = v1->mUnk_3c + 1;
            if (v1->mUnk_3c == 0x18) {
                PlaySoundEffect(0x20);
            }
            v3 = v1->mUnk_3c;
            v4 = v3 % 0x1e;
            v5 = data_0207c53c[(v4 << 0x10) / 0x1e >> 4].mUnk_00[0] << 4;
            v1->mUnk_24->mX = v5 / 0x1000 + 0x80;
            v6 = v1->mUnk_24;
            v6->mY = v6->mY - 2;
        } else {
            v2->mX = 0x80;
            v1->mUnk_24->mY = -0x30;
            v1->mUnk_28 = 0;
            v1->mUnk_38 = 0;
            v1->mUnk_3c = 0;
            v1->mUnk_2c = 0;
        }
    }
    if (v1->mUnk_38 != 0) {
        return;
    }
    if (v1->mUnk_40 != 0) {
        return;
    }
    if (GetClockState() != 2 && v1->mUnk_48 != 0x1e) {
        return;
    }
    SetClockState(0);
    v1->mUnk_00 = func_0206a430;
}

void func_0206a430(void) {
    struct Unk0206a518Y *v1;
    struct CookingState *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    if (v1->mUnk_44 == 0) {
        if (v2->mCookMode == 4) {
            v2->mStage.mPoints = v2->mStage.mStageIndex;
            if (v1->mUnk_48 == 0x1e) {
                if (v2->mStage.mStageIndex == v2->mStage.mStageCount - 1) {
                    v2->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                v2->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            v3 = v1->mUnk_48;
            if (v3 == 0x1e && v1->mUnk_4c == 0) {
                RecordStepResult(0);
            } else if (v3 >= 0x18) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    v1->mUnk_44 = v1->mUnk_44 + 1;
    if (GetStepStatus() == 3) {
        data_021132a8 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_0206a15c(void) {
    struct Unk0206a518Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_38;
    switch (v2) {
        case 0:
            if (v1->mUnk_28 == 1) {
                v1->mUnk_3c = 0;
                v1->mUnk_38 = 1;
                v3 = v1->mUnk_2c * 0x50;
                v1->mUnk_30 = 0x64 - v3 / 0xa;
                return;
            }
            if (v1->mUnk_40 != 0) {
                return;
            }
            v4 = v1->mUnk_3c;
            if (v4 % 0x3c == 0 && (v5 = v1->mUnk_2c) != 0) {
                v1->mUnk_2c = v5 - 1;
            }
            v1->mUnk_3c = v1->mUnk_3c + 1;
            if (v1->mUnk_3c != 0x78) {
                return;
            }
            v1->mUnk_2c = 0;
            v1->mUnk_3c = 0;
            v1->mUnk_38 = 1;
            v1->mUnk_30 = 0x64;
            break;
        case 1:
            if (v1->mUnk_3c < 0xf) {
                v6 = v1->mUnk_40;
                if (v6 == 1) {
                    return;
                }
                if (v6 == 2) {
                    return;
                }
            }
            v1->mUnk_3c = v1->mUnk_3c + 1;
            v7 = v1->mUnk_30 * 0x1e;
            v8 = v7 / 0x64;
            v9 = data_0207c53c[(v1->mUnk_3c << 0xe) / v8 >> 4].mUnk_00[0] * 0x90;
            v1->mUnk_24->mY = v9 / 0x1000 - 0x30;
            if (v1->mUnk_3c != v8) {
                return;
            }
            SetPictureAnim(v1->mUnk_24, 1);
            SetPictureAnim(v1->mUnk_1c, 0);
            SetPictureAnimSpeed(v1->mUnk_24, 0x64000 / v1->mUnk_30);
            SetPictureAnimSpeed(v1->mUnk_1c, 0x64000 / v1->mUnk_30);
            v1->mUnk_3c = 0;
            v1->mUnk_38 = 2;
            PlaySoundEffect(0x1a);
            break;
        case 2:
            if (IsPictureAnimFinished(v1->mUnk_24) != 0) {
                v1->mUnk_28 = 0;
                v1->mUnk_38 = 3;
            }
            break;
        case 3:
            v1->mUnk_3c = v1->mUnk_3c + 1;
            v10 = v1->mUnk_30 * 0x1e;
            v11 = v10 / 0x64;
            v12 = data_0207c53c[(v1->mUnk_3c << 0xe) / v11 >> 4].mUnk_00[0] * 0x90;
            v1->mUnk_24->mY = 0x60 - v12 / 0x1000;
            if (v1->mUnk_3c == v11) {
                v1->mUnk_3c = 0;
                v1->mUnk_38 = 0;
            }
            break;
    }
}

void func_02069df8(void) {
    struct Unk0206a518Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0210bc6c *v15;
    s32 v16;
    s32 v17;
    s32 v18;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_40;
    switch (v2) {
        case 0:
            if (GetClockState() == 2) {
                return;
            }
            if (v1->mUnk_48 == 0x1e) {
                return;
            }
            if (v1->mUnk_28 == 2) {
                return;
            }
            if (IsPicturePressed(v1->mUnk_1c, 0) == 0) {
                return;
            }
            SetYajiState(4);
            v3 = v1->mUnk_38;
            if (v3 == 3) {
                v4 = v1->mUnk_2c;
                if (v4 < 0xa) {
                    v1->mUnk_2c = v4 + 1;
                }
            } else if (v3 == 2 || (v3 == 1 && v1->mUnk_3c >= 0xf)) {
                v1->mUnk_3c = 0;
                FreePictureAnim(v1->mUnk_24);
                SetPictureCell(v1->mUnk_24, 5);
                v1->mUnk_28 = 2;
                v1->mUnk_4c++;
            }
            v5 = v1->mUnk_2c * 0x50;
            v1->mUnk_34 = 0x64 - v5 / 0xa;
            v1->mUnk_40 = 1;
            break;
        case 1:
            v1->mUnk_44++;
            v7 = ((s16 *) data_0207c53c)[(((v1->mUnk_44 << 0xe) / 2) >> 4) * 2 + 1] * 0x18;
            v1->mUnk_20->mY = 0x58 - v7 / 0x1000;
            if (v1->mUnk_44 != 2) {
                return;
            }
            if (v1->mUnk_28 != 2) {
                PlaySoundEffect(0x7a);
                func_02069d40(0);
                v1->mUnk_48++;
            } else {
                PlaySoundEffect(0x7b);
                func_02069d40(1);
            }
            v1->mUnk_44 = 0;
            v1->mUnk_40 = 2;
            break;
        case 2:
            v1->mUnk_44++;
            v8 = v1->mUnk_34 * 0x1e;
            v9 = v8 / 0x64;
            v10 = v1->mUnk_44;
            v11 = v9 / 4;
            if (v10 <= v11) {
                v12 = data_0207c53c[(u16) ((v10 << 0x10) / v11) >> 4].mUnk_00[0] << 2;
                v1->mUnk_1c->mY = 0x60 - v12 / 0x1000;
            }
            v13 = data_0207c53c[(v1->mUnk_44 << 0xf) / v9 >> 4].mUnk_00[0] + 0x1000;
            v1->mUnk_1c->mScaleY = v13 > 0x1200 ? 0x1200 : v13;
            v15 = v1->mUnk_1c;
            v15->mScaleX = v15->mScaleY;
            if (v1->mUnk_44 != v9) {
                return;
            }
            if (v1->mUnk_28 != 2) {
                v1->mUnk_28 = 1;
            }
            v1->mUnk_44 = 0;
            v1->mUnk_40 = 3;
            break;
        case 3:
            v1->mUnk_44++;
            v16 = v1->mUnk_34 * 0x1e;
            v17 = v16 / 0x64;
            v18 = data_0207c53c[(v1->mUnk_44 << 0xe) / v17 >> 4].mUnk_00[0] * 0x78;
            v1->mUnk_20->mY = 0x58 - v18 / 0x1000;
            if (v1->mUnk_44 == v17) {
                v1->mUnk_44 = 0;
                v1->mUnk_40 = 0;
            }
            break;
    }
}
