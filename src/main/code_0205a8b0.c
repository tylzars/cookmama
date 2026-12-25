#include "main/code_0205a8b0.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02059c34.h"
#include "main/code_0206e6a4.h"

void (*data_02111ce8)();

void func_0205b1c4(void) {
    struct Unk0205b010V *v1;
    s32 v2;
    struct Unk020bc3f8 *v3;
    struct Unk020bc3f8 *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_34;
    if (v2 < 0x1e) {
        v1->mUnk_34 = v2 + 1;
        if (data_02111cec == 0x11) {
            v3 = data_02111cf0;
            v1->mUnk_20->mX = (v3->mUnk_08 / 2) + 0x24 - v3->mUnk_0c;
        } else {
            v4 = data_02111cf0;
            v1->mUnk_20->mX = (v4->mUnk_08 / 2) + 0x44 - v4->mUnk_0c;
        }
        v5 = v1->mUnk_20;
        v6 = 0x1e - v1->mUnk_34;
        v5->mX = v5->mX - (v6 << 7) / 0x1e;
        v7 = (0x1e - v1->mUnk_34) * 0x98;
        v1->mUnk_20->mY = v7 / 0x1e + 0x48;
        v1->mUnk_24->mX = v1->mUnk_20->mX + 4;
        v1->mUnk_24->mY = v1->mUnk_20->mY + 4;
        v8 = v1->mUnk_34 * 0x1f;
        v1->mUnk_28->mAlpha = v8 / 0x1e;
        return;
    }
    GetCooking()->mUnk_1c = 0;
    if (IsIntroPlaying() != 0) {
        return;
    }
    v1->mUnk_34 = 0;
    SetClockState(1);
    v1->mUnk_00 = func_0205b010;
}

void func_0205b010(void) {
    struct Unk0205b010V *v1;
    s32 v2;
    s32 v3;
    struct Unk020bc3f8 *v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;

    v1 = GetCurrentTask();
    v2 = 0;
    v1->mUnk_38 = v1->mUnk_38 + 1;
    v3 = v1->mUnk_34;
    if (v3 == 0) {
        if (IsPicturePressed(v1->mUnk_28, v2) != 0) {
            v1->mUnk_30 = v1->mUnk_30 + 1;
            v1->mUnk_34 = v1->mUnk_34 + 1;
            func_0205adb8();
            if (data_02111cec == 0x11) {
                v1->mUnk_2c->mAlpha = 0x1f;
                SetPictureCell(v1->mUnk_28, 0xe);
            } else {
                SetPictureCell(v1->mUnk_28, 0xf);
            }
            PlaySoundEffect(data_02111cf0->mUnk_12);
        }
    } else {
        v1->mUnk_34 = v3 + 1;
        if (v1->mUnk_34 == 8) {
            v1->mUnk_34 = v2;
            v1->mUnk_38 = v2;
            v4 = data_02111cf0;
            v5 = v4->mUnk_10;
            v6 = v1->mUnk_30;
            if (v6 >= v5) {
                v2 = 1;
            } else {
                v7 = v1->mUnk_20;
                v7->mX = v7->mX - v4->mUnk_0c;
                v1->mUnk_24->mX = v1->mUnk_20->mX + 4;
                v8 = v1->mUnk_28;
                v8->mX = v8->mX - data_02111cf0->mUnk_0c;
            }
            if (data_02111cec == 0x11) {
                SetPictureCell(v1->mUnk_28, 0xd);
                v9 = v1->mUnk_2c;
                v9->mX = v9->mX - data_02111cf0->mUnk_0c;
            } else {
                SetPictureCell(v1->mUnk_28, 0x10);
            }
        }
    }
    if (v1->mUnk_34 != 0) {
        return;
    }
    if (v2 != 1 && GetClockState() != 2) {
        return;
    }
    SetClockState(0);
    v1->mUnk_00 = func_0205aed8;
}

void func_0205aed8(void) {
    struct Unk0205b010V *v1;
    struct CookingState *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v2 = GetCooking();
    if (v1->mUnk_34 == 0x14) {
        if (v2->mCookMode == 4) {
            v2->mStage.mPoints = v2->mStage.mStageIndex;
            if (v1->mUnk_30 == data_02111cf0->mUnk_10) {
                if (v2->mStage.mStageIndex == v2->mStage.mStageCount - 1) {
                    v2->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                v2->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            v3 = v1->mUnk_30;
            v4 = data_02111cf0->mUnk_10;
            if (v3 == v4 && v1->mUnk_3c >= (v4 << 3) / 0xa) {
                RecordStepResult(0);
            } else {
                v5 = v4 << 3;
                if (v3 >= v5 / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (GetStepStatus() == 3) {
        data_02111ce8 = AdvanceCooking;
        v1->mUnk_10 = 1;
    }
}

void func_0205adb8(void) {
    struct Unk0205b010V *v1;
    struct Unk0205a794Y *v2;
    struct Unk020bc3f8 *v3;
    struct Unk020bc3f8 *v4;
    struct Unk020bc3f8 *v5;

    v1 = GetCurrentTask();
    v2 = (struct Unk0205a794Y *) (data_02111cf0->mUnk_0e == 0 ? AddTask(func_0205a8b0, 0x10)
                                                              : AddTask(func_0205a794, 0x10));
    v3 = data_02111cf0;
    v2->mUnk_24 = (v3->mUnk_08 / 2) + 0x68 - v3->mUnk_0c * v1->mUnk_30;
    v2->mUnk_26 = 0x58;
    v4 = data_02111cf0;
    v2->mUnk_28 = v4->mUnk_04 + v4->mUnk_08 - v4->mUnk_0c * v1->mUnk_30;
    v2->mUnk_2a = data_02111cf0->mUnk_06;
    v2->mUnk_2e = data_02111cf0->mUnk_0a;
    v2->mUnk_30 = v1->mUnk_30;
    v2->mUnk_34 = v1->mUnk_38;
    if (v1->mUnk_38 < 0x10) {
        v1->mUnk_3c = v1->mUnk_3c + 1;
    }
    v5 = data_02111cf0;
    SetImagePictureRect(v1->mUnk_1c, v5->mUnk_04, v5->mUnk_06, (u16) (v5->mUnk_08 - v5->mUnk_0c * v1->mUnk_30),
                        v5->mUnk_0a);
}

void func_0205a8b0(void) {
    struct Unk0205a794Y *v2;
    s32 v1;
    s32 v5;
    s32 v10;
    struct RandomState *v11;
    u16 v12;
    s32 v13;
    s16 v14;
    s16 v15;
    s16 v16;
    s32 v17;
    struct RandomState *v18;
    s32 v19;
    struct RandomState *v20;
    struct Unk0210bc6c *v21;
    struct Unk0210bc6c *v22;
    s32 v23;
    struct Unk0210bc6c *v24;
    struct Unk0210bc6c *v25;
    struct Unk0210bc6c *v26;
    struct Unk0210bc6c *v27;
    struct Unk0210bc6c *v28;
    struct Unk0210bc6c *v29;
    struct RandomState *v30;
    s32 v31;
    struct RandomState *v32;
    struct Unk0210bc6c *v33;
    struct Unk0210bc6c *v34;
    s32 v35;
    struct Unk0210bc6c *v36;
    struct Unk0210bc6c *v37;
    struct Unk0210bc6c *v38;
    struct Unk0210bc6c *v39;
    struct Unk0210bc6c *v40;
    struct Unk0210bc6c *v41;
    s32 v42;
    struct Unk0210bc6c *v43;
    struct Unk0210bc6c *v44;
    struct Unk0210bc6c *v45;
    struct Unk0210bc6c *v46;
    struct Unk0210bc6c *v47;
    struct Unk0210bc6c *v48;

    v2 = GetCurrentTask();
    for (v1 = 0, v5 = 0x48; v1 < 3; v5 += 0x10, v1++) {
        v10 = data_02111cec;
        if (v10 == 4 || v10 == 0xa || v10 == 0xd) {
            if (v1 != 1) {
                continue;
            }
        } else if (v2->mUnk_34 >= 0x10 && v1 == 1) {
            continue;
        }
        v11 = GetRandomState();
        v11->mValue = v11->mMultiplier * v11->mValue + v11->mIncrement;
        v12 = (u16) ((u32) ((v11->mValue >> 0x10) * 4) >> 0x10);
        v2->mUnk_1c = CreatePicture(1, &data_02111d5c, 0, v12, 1);
        v2->mUnk_20 = CreatePicture(1, &data_02111d5c, 0, v12 + 4, 1);
        v2->mUnk_1c->mX = v2->mUnk_24 - 4;
        v2->mUnk_20->mX = v2->mUnk_24 - 4;
        v2->mUnk_1c->mPriority = 0x3b - v2->mUnk_30;
        v2->mUnk_20->mPriority = 0x3c;
        v13 = data_02111cf0->mUnk_0c * v2->mUnk_30;
        if (v13 <= 8) {
            v16 = v5;
            v2->mUnk_1c->mY = v16;
            v2->mUnk_20->mY = v16;
        } else if (v13 <= 0x10) {
            v14 = v1 * 0x14 + 0x44;
            v2->mUnk_1c->mY = v14;
            v2->mUnk_20->mY = v14;
        } else {
            v15 = v1 * 0x18 + 0x40;
            v2->mUnk_1c->mY = v15;
            v2->mUnk_20->mY = v15;
        }
        v17 = data_02111cec;
        if (v17 == 4) {
            v42 = v2->mUnk_34;
            if (v42 < 8) {
                v2->mUnk_1c->mScaleY = 0xaaa;
                v47 = v2->mUnk_1c;
                v47->mScaleX = v47->mScaleY;
                v2->mUnk_20->mScaleY = 0xaaa;
                v48 = v2->mUnk_20;
                v48->mScaleX = v48->mScaleY;
            } else if (v42 < 0x10) {
                v2->mUnk_1c->mScaleY = 0xccc;
                v43 = v2->mUnk_1c;
                v43->mScaleX = v43->mScaleY;
                v2->mUnk_20->mScaleY = 0xccc;
                v44 = v2->mUnk_20;
                v44->mScaleX = v44->mScaleY;
            } else {
                v2->mUnk_1c->mScaleY = 0x1000;
                v45 = v2->mUnk_1c;
                v45->mScaleX = v45->mScaleY;
                v2->mUnk_20->mScaleY = 0x1000;
                v46 = v2->mUnk_20;
                v46->mScaleX = v46->mScaleY;
            }
        } else if (v17 == 0xa || v17 == 0xd) {
            v30 = GetRandomState();
            v30->mValue = v30->mMultiplier * v30->mValue + v30->mIncrement;
            v31 = (u16) ((u32) ((v30->mValue >> 0x10) * 3) >> 0x10) << 1;
            v32 = GetRandomState();
            v32->mValue = v32->mMultiplier * v32->mValue + v32->mIncrement;
            if ((u16) ((u32) ((v32->mValue >> 0x10) * 2) >> 0x10) != 0) {
                v31 *= -1;
            }
            v33 = v2->mUnk_1c;
            v33->mY = v33->mY + v31;
            v34 = v2->mUnk_20;
            v34->mY = v34->mY + v31;
            v35 = v2->mUnk_34;
            if (v35 < 8) {
                v2->mUnk_1c->mScaleY = 0xaaa;
                v40 = v2->mUnk_1c;
                v40->mScaleX = v40->mScaleY;
                v2->mUnk_20->mScaleY = 0xaaa;
                v41 = v2->mUnk_20;
                v41->mScaleX = v41->mScaleY;
            } else if (v35 < 0x10) {
                v2->mUnk_1c->mScaleY = 0xccc;
                v36 = v2->mUnk_1c;
                v36->mScaleX = v36->mScaleY;
                v2->mUnk_20->mScaleY = 0xccc;
                v37 = v2->mUnk_20;
                v37->mScaleX = v37->mScaleY;
            } else {
                v2->mUnk_1c->mScaleY = 0x1000;
                v38 = v2->mUnk_1c;
                v38->mScaleX = v38->mScaleY;
                v2->mUnk_20->mScaleY = 0x1000;
                v39 = v2->mUnk_20;
                v39->mScaleX = v39->mScaleY;
            }
        } else {
            v18 = GetRandomState();
            v18->mValue = v18->mMultiplier * v18->mValue + v18->mIncrement;
            v19 = (u16) ((u32) ((v18->mValue >> 0x10) * 3) >> 0x10) << 2;
            v20 = GetRandomState();
            v20->mValue = v20->mMultiplier * v20->mValue + v20->mIncrement;
            if ((u16) ((u32) ((v20->mValue >> 0x10) * 2) >> 0x10) != 0) {
                v19 *= -1;
            }
            v21 = v2->mUnk_1c;
            v21->mY = v21->mY + v19;
            v22 = v2->mUnk_20;
            v22->mY = v22->mY + v19;
            v23 = v2->mUnk_34;
            if (v23 < 8) {
                v2->mUnk_1c->mScaleY = 0x800;
                v28 = v2->mUnk_1c;
                v28->mScaleX = v28->mScaleY;
                v2->mUnk_20->mScaleY = 0x800;
                v29 = v2->mUnk_20;
                v29->mScaleX = v29->mScaleY;
            } else if (v23 < 0x10) {
                v2->mUnk_1c->mScaleY = 0xaaa;
                v24 = v2->mUnk_1c;
                v24->mScaleX = v24->mScaleY;
                v2->mUnk_20->mScaleY = 0xaaa;
                v25 = v2->mUnk_20;
                v25->mScaleX = v25->mScaleY;
            } else {
                v2->mUnk_1c->mScaleY = 0x1000;
                v26 = v2->mUnk_1c;
                v26->mScaleX = v26->mScaleY;
                v2->mUnk_20->mScaleY = 0x1000;
                v27 = v2->mUnk_20;
                v27->mScaleX = v27->mScaleY;
            }
        }
    }
    v2->mUnk_00 = func_0205a6b4;
}
