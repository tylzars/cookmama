#include "main/code_0205d8ec.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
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
#include "main/code_020552c0.h"
#include "main/code_0205b34c.h"
#include "main/code_0205cc84.h"
#include "main/code_0205e5cc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_02111fd4;

void (*data_020bc9d0[10])() = {func_0205dd04,
                               func_0205dc10,
                               func_0205da78,
                               func_0205d8ec,
                               AdvanceStuffCabbageRollUp,
                               AdvanceStuffCabbageRollLeft,
                               AdvanceStuffCabbageRollRight,
                               AdvanceStuffCabbageRollDown,
                               AdvanceStuffCabbageSlideOut,
                               NopStuffCabbageState};
void (*data_02111f68)();
struct PictureFiles data_02111f6c;
struct PictureFiles data_0211203c;
struct PictureFiles data_021120a4;

void func_0205e4d8(void) {
    struct Unk0205e4d8Y *v1;
    s32 v2;
    const struct Unk0207c53c *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = GetCurrentTask();
    if (v1->mUnk_5c == 0) {
        SetPictureCell(v1->mUnk_1c, 0);
    }
    v1->mUnk_5c = v1->mUnk_5c + 1;
    v2 = v1->mUnk_5c;
    if (v2 > 0x1e) {
        v1->mUnk_5c = 0;
        v1->mUnk_00 = func_0205e6f4;
        return;
    }
    v3 = data_0207c53c;
    v4 = v3->mUnk_00[((v2 << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
    v1->mUnk_1c->mX = v4 / 0x1000 + 0x80;
    v5 = v1->mUnk_5c;
    v6 = -v3[(v5 << 0xf) / 0x1e >> 4].mUnk_00[0] << 6;
    v1->mUnk_1c->mY = v6 / 0x1000 + 0x60;
}

void func_0205e40c(void) {
    struct Unk0205e4d8Y *v1;
    struct CookingState *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    if (v1->mUnk_5c == 0) {
        if (v2->mCookMode == 4) {
            v2->mStage.mPoints = v1->mUnk_58;
            v2->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            v3 = v1->mUnk_60;
            v4 = v1->mUnk_58;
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
    v1->mUnk_5c = v1->mUnk_5c + 1;
    if (GetStepStatus() == 3) {
        data_02112110 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_0205e364(void) {
    struct Unk0202f834Z *v1;
    struct CookingState *v2;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    data_02111f68 = 0;
    if (v2->mCookMode == 4) {
        v2->mStage.mStageCount = 8;
    }
    func_0205e284();
    func_0205e204();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(func_0205e160, 0x10);
    v1->mUpdateCallback = func_0205e328;
    v1->mExitCallback = func_0205e30c;
    SetDisplaysOn(1);
}

void func_0205e328(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02111f68;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02111f68 = 0;
    }
}

void func_0205e30c(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_0205e1d0();
}

s32 func_0205e284(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b4, 0);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0205e204(void) {
    struct PictureFileNames b0[3] = {
        {{0,
          0,
          "data/yama/sp/MG025_sp10.NCBR",
          "data/yama/sp/MG025_sp10.NCER",
          "data/yama/sp/MG025_sp10.NANR",
          "data/yama/sp/MG025_sp10.NCLR",
          {0},
          97280}},
        {{0, 0, "data/yama/sp/MG025_sp00.NCBR", "data/yama/sp/MG025_sp00.NCER", "data/yama/sp/MG025_sp00.NANR",
          "data/yama/sp/MG025_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", 0, "data/com/obj/MG_a_ksp02.NCLR"}},
    };

    LoadPictureFiles(&b0[0], &data_02111f6c);
    LoadPictureFiles(&b0[1], &data_02111fd4);
    LoadPictureFiles(&b0[2], &data_0211203c);
    CreateCookUPictures(0);
    LoadFontFiles(2, &data_021120a4);
}

void func_0205e1d0(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02111f6c;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0205e160(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    PrintStepTitle(&data_021120a4);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == 4) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x834);
    }
    func_0206d550(0x19, 5);
    func_0205dfc4();
    *v1 = func_0205def4;
}

void func_0205dfc4(void) {
    struct Unk0205da78Y *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_02111f6c, 1, -1, 0);
    v3 = 0;
    v4 = 0x40;
    v2->mX = v4;
    v2->mY = 0x30;
    v2->mPriority = 0x14;
    v5 = -1;
    do {
        v6 = CreatePicture(1, &data_0211203c, 2, v5, 0);
        v6->mX = v4;
        v6->mY = 0x30;
        v3++;
        v6->mPriority = 0x1e;
        v4 += 0x80;
    } while (v3 < 2);
    v1->mUnk_34 = CreatePicture(1, &data_02111f6c, 0, -1, 0);
    v1->mUnk_34->mX = 0x88;
    v1->mUnk_34->mY = 0x88;
    v1->mUnk_34->mPriority = 0xc;
    v1->mUnk_34->mAlpha = 0;
    v1->mUnk_38 = CreatePicture(1, &data_02111f6c, 4, -1, 0);
    v1->mUnk_38->mX = 0x88;
    v1->mUnk_38->mY = 0x88;
    v1->mUnk_38->mPriority = 0xa;
    v1->mUnk_38->mAlpha = 0;
    v1->mUnk_3c = CreatePicture(1, &data_02111fd4, 0, 0, 0);
    v1->mUnk_3c->mPriority = 2;
    v7 = 0;
    v1->mUnk_3c->mAlpha = v7;
    do {
        v1->mUnk_1c[v7] = (struct Unk0205df24Y *) AddTask(func_0205df50, 0x10);
        v1->mUnk_1c[v7]->mUnk_20 = v7;
        v7++;
    } while (v7 < 5);
}

void func_0205df50(void) {
    struct Unk0205df24Y *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = CreatePicture(1, &data_02111f6c, 0, -1, 0);
    v1->mUnk_1c->mX = (v1->mUnk_20 << 1) + 0xc0;
    v1->mUnk_1c->mY = 0x30;
    v1->mUnk_1c->mPriority = v1->mUnk_20 + 0x14;
    v1->mUnk_00 = func_0205df24;
}

void func_0205df24(void) {
    struct Unk0205df24Y *v1;

    v1 = GetCurrentTask();
    if (v1->mUnk_24 == 1) {
        v1->mUnk_1c->mAlpha = 0;
        v1->mUnk_24 = 0;
    }
}

void func_0205def4(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *v1 = func_0205de58;
}

void func_0205de58(void) {
    struct Unk0205da78Y *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = 0;
    data_020bc9d0[v1->mUnk_44]();
    if (v1->mUnk_44 == 8) {
        return;
    }
    if (v1->mUnk_48 == 2) {
        return;
    }
    if (GetClockState() == 2) {
        v2 = 1;
    }
    if (GetCooking()->mCookMode != 4 && v1->mUnk_40 == 5) {
        v2 = 1;
    }
    if (v2 != 1) {
        return;
    }
    v1->mUnk_4e = 0;
    SetClockState(0);
    v1->mUnk_00 = func_0205ddac;
}

void func_0205ddac(void) {
    struct Unk0205da78Y *v1;
    struct CookingState *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    if (v1->mUnk_4e == 0) {
        if (v2->mCookMode == 4) {
            v2->mStage.mPoints = v1->mUnk_40;
            v2->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            v3 = v1->mUnk_40;
            if (v3 == 5) {
                RecordStepResult(0);
            } else if (v3 >= 4) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    v1->mUnk_4e = v1->mUnk_4e + 1;
    if (GetStepStatus() == 3) {
        data_02111f68 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_0205dd04(void) {
    struct Unk0205da78Y *v1;

    v1 = GetCurrentTask();
    if (v1->mUnk_4e == 0) {
        v1->mUnk_3c->mX = 0xc0;
        v1->mUnk_3c->mY = 0x30;
        v1->mUnk_3c->mAlpha = 0x1f;
        v1->mUnk_4e = 1;
    }
    if (IsPicturePressed(v1->mUnk_1c[0]->mUnk_1c, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    v1->mUnk_4e = 0;
    if (GetCooking()->mCookMode != 4) {
        v1->mUnk_1c[v1->mUnk_40]->mUnk_24 = 1;
    }
    v1->mUnk_34->mAlpha = 0x1f;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205dc10(void) {
    struct Unk0205da78Y *v1;
    struct TouchPoint *v2;
    struct Rect b0;
    struct Rect b8;

    v1 = GetCurrentTask();
    v2 = GetPressedTouch();
    if (v1->mUnk_4e == 0) {
        v1->mUnk_3c->mX = 0x40;
        v1->mUnk_3c->mY = 0x30;
        v1->mUnk_4e = 1;
    }
    if (v2->mPressed != 1) {
        return;
    }
    b0.mRight = v2->mX;
    b0.mLeft = b0.mRight;
    b0.mBottom = v2->mY;
    b0.mTop = b0.mBottom;
    b8.mLeft = 0x18;
    b8.mRight = 0x68;
    b8.mTop = 8;
    b8.mBottom = 0x58;
    if (DoRectsOverlap(&b0, &b8) != 1) {
        return;
    }
    PlaySoundEffect(0xb);
    v1->mUnk_4e = 0;
    v1->mUnk_3c->mAlpha = 0;
    v1->mUnk_38->mAlpha = 0x1f;
    v1->mUnk_30 = (struct GuideWork *) AddTask(StuffCabbageGuideInit, 0x10);
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205da78(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct TouchState *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = GetCurrentTask();
    v3 = GetTouch();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mTouch != 1) {
            return;
        }
        v4 = v3->mX;
        if (v4 < 0xb0) {
            return;
        }
        if (v4 > 0xc0) {
            return;
        }
        v5 = v3->mY;
        if (v5 < 0x70) {
            return;
        }
        if (v5 > 0xa0) {
            return;
        }
        v1->mUnk_30->mState = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4a = v3->mX;
        return;
    }
    if (v2 == 1) {
        if (v3->mTouch != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mState = 3;
            return;
        }
        v6 = v3->mX;
        if (v6 > v1->mUnk_4a) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mState = 3;
            return;
        }
        v7 = v3->mY;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 <= 0x88) {
                SetPictureAnim(v1->mUnk_34, 0);
                SetPictureAnim(v1->mUnk_38, 1);
                PlaySoundEffect(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4a = v3->mX;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mState = 3;
        return;
    }
    if (IsPictureAnimFinished(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mState = 5;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}

void func_0205d8ec(void) {
    struct Unk0205da78Y *v1;
    s32 v2;
    struct TouchState *v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;

    v1 = GetCurrentTask();
    v3 = GetTouch();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        if (v3->mTouch != 1) {
            return;
        }
        v4 = v3->mX;
        if (v4 < 0x70) {
            return;
        }
        if (v4 > 0xa0) {
            return;
        }
        v5 = v3->mY;
        if (v5 > 0x60) {
            return;
        }
        if (v5 < 0x50) {
            return;
        }
        v1->mUnk_30->mState = 1;
        v1->mUnk_48 = 1;
        v1->mUnk_4c = v3->mY;
        return;
    }
    if (v2 == 1) {
        if (v3->mTouch != 1) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mState = 3;
            return;
        }
        v6 = v3->mY;
        if (v6 < v1->mUnk_4c) {
            v1->mUnk_48 = 0;
            v1->mUnk_30->mState = 3;
            return;
        }
        v7 = v3->mX;
        if (v7 >= 0x70 && v7 <= 0xa0) {
            if (v6 >= 0x88) {
                SetPictureAnim(v1->mUnk_34, 2);
                PlaySoundEffect(0x21);
                v1->mUnk_48 = 2;
            }
            v1->mUnk_4c = v3->mY;
            return;
        }
        v1->mUnk_48 = 0;
        v1->mUnk_30->mState = 3;
        return;
    }
    if (IsPictureAnimFinished(v1->mUnk_34) == 0) {
        return;
    }
    v1->mUnk_4e = 0;
    v1->mUnk_48 = 0;
    v1->mUnk_30->mState = 6;
    v1->mUnk_44 = v1->mUnk_44 + 1;
}
