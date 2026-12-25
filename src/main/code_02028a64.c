#include "main/code_0202f8e4.h"
#include "main/code_02028a64.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201e4c8.h"
#include "main/code_0201f1a4.h"
#include "main/code_02023e84.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_02028818.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

s32 data_020d4f00;
u8 data_020d5020[104];
u8 data_020d5088[104];
u8 data_020d50f0[104];

void (*data_020af3d8[4])() = {func_02027d70, 0, 0, InitInfoPages};

void func_02029600(void) {
    struct Unk02029600Z *v1;
    s32 v2;

    func_020197fc();
    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
            *(volatile s32 *) 0x4000018 = 0x1f00000;
            SetupTextParams(0x2d);
            CreateTextFromTable(0x2d, data_020d5088);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (data_020d4efc == 4) {
                v1->mUnk_20 = 0x63;
            }
            break;
        case 0x63:
            DeleteTextsOfKind(3);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            *(volatile s32 *) 0x4000018 = 0;
            v1->mUnk_10 = 1;
            break;
    }
}

void func_0202907c(void) {
    struct Unk020d3328 *v1;
    struct Unk0202907cY *v2;
    struct TitlePictureWork *v3;
    s32 v4;
    s32 v5;
    struct Unk0202907cV *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    void (*v10)();
    s32 v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    s32 v14;

    func_0206e764();
    v1 = func_020197fc();
    v2 = &((struct Unk0202907cU *) GetSaveData())->mUnk_ae;
    v3 = GetCurrentTask();
    v4 = v3->mState;
    switch (v4) {
        case 0:
            if (data_020d4ef4 == 0) {
                v3->mPicture = CreatePicture(1, data_020d5020, 0x1e, -1, 0);
                v5 = func_02027f38(v3);
                v3->mUnk_5c = CreatePicture(1, data_020d5020, v5 + 2, -1, 0);
                if (v2[v5].mUnk_01 == 0) {
                    v3->mUnk_60 = CreatePicture(1, data_020d5020, -1, 0, 0);
                    RandomizePictureAnimTime(v3->mUnk_60);
                } else {
                    v6 = func_0201955c(v5);
                    v7 = v2[v5].mUnk_02;
                    v8 = v6->mUnk_08;
                    if ((v7 >= v8 && v6->mUnk_00 == 0) || (v7 >= v8 && v6->mUnk_00 == 1)) {
                        v3->mUnk_60 = CreatePicture(1, data_020d5020, 0x22, -1, 1);
                    } else if (v7 == 0) {
                        v3->mUnk_60 = CreatePicture(1, data_020d5020, 0, -1, 1);
                        SetPictureAlpha(v3->mUnk_60, 0);
                    } else {
                        v9 = v7 * 0x64 / v8;
                        if (v9 <= 0x21) {
                            v3->mUnk_60 = CreatePicture(1, data_020d5020, 0x1f, -1, 1);
                        } else if (v9 <= 0x42) {
                            v3->mUnk_60 = CreatePicture(1, data_020d5020, 0x20, -1, 1);
                        } else {
                            v3->mUnk_60 = CreatePicture(1, data_020d5020, 0x21, -1, 1);
                        }
                    }
                }
            } else {
                v3->mPicture = CreatePicture(1, data_020d5020, 7, -1, 0);
                v3->mUnk_5c = CreatePicture(1, data_020d5020, v3->mRow + 1, -1, 0);
                v3->mUnk_60 = CreatePicture(1, data_020d5020, 0x1f, -1, 0);
                SetPictureAlpha(v3->mUnk_60, 0);
            }
            RandomizePictureAnimTime(v3->mPicture);
            func_02028fe4(v3, 0);
            v3->mState = v3->mState + 1;
            break;
        case 1:
            if (IsPicturePressed(v3->mPicture, data_020d4f00 | (data_020d4f0c | data_020d4efc)) != 0) {
                FreePictureAnim(v3->mPicture);
                SetPictureCell(v3->mPicture, 0);
                if (data_020d4ef4 == 0) {
                    if (data_020d4f14[v3->mRow + (data_020d4f08 << 2)] == 0) {
                        PlaySoundEffect(4);
                        v3->mState = 0x58;
                    } else {
                        PlaySoundEffect(2);
                        func_020537c4(v1, 0, 0x180);
                        v1->mUnk_16 = 4;
                        v1->mUnk_10 = data_020d4f14[v3->mRow + (data_020d4f08 << 2)];
                        data_020d4ef8 = 3;
                        data_020d4f0c = 1;
                        v3->mState = 0xc7;
                        v3->mState = 0x62;
                    }
                } else {
                    PlaySoundEffect(2);
                    v10 = data_020af3d8[v3->mRow];
                    if (v10 != 0) {
                        v3->mUnk_80 = v10;
                        data_020d4f0c = 1;
                        v3->mState = 0xc7;
                    } else {
                        data_020d4f0c = 1;
                        v11 = v3->mRow;
                        if (v11 == 2) {
                            data_020d4ef8 = 1;
                        } else if (v11 == 1) {
                            data_020d4ef8 = 2;
                        }
                        v3->mState = 0x62;
                    }
                }
            }
            UpdateTitleWobble(v3);
            v12 = v3->mPicture;
            PlacePicture(v3->mUnk_5c, v12->mX, v12->mY, 0x26);
            v13 = v3->mPicture;
            PlacePicture(v3->mUnk_60, v13->mX, v13->mY, 0x24);
            if (data_020d4efc == 4) {
                v3->mState = 0x63;
            }
            break;
        case 0x58:
            v14 = v3->mStateFrames;
            v3->mStateFrames = v14 + 1;
            if (v14 <= 8) {
                return;
            }
            SetPictureAnim(v3->mPicture, 0);
            v3->mStateFrames = 0;
            break;
        case 0x62:
            if (data_020d4efc == 4) {
                v3->mState = 0x63;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&v3->mPicture));
            FreePictureAndClearPointer((&v3->mUnk_5c));
            FreePictureAndClearPointer((&v3->mUnk_60));
            v3->mRemoveRequested = 1;
            break;
        case 0xc7:
            if (v3->mUnk_80 == 0) {
                return;
            }
            data_020d4efc = 6;
            v3->mStateFrames = v3->mStateFrames + 1;
            if (v3->mStateFrames > 0x1e) {
                data_020d4ee8 = v3->mUnk_80;
                v3->mUnk_80 = 0;
            }
            break;
    }
}

void func_02028fe4(struct TitlePictureWork *a0, s32 a1) {
    s16 v1;

    func_020197fc();
    if (a1 == 0) {
        v1 = a0->mRow * 0x24 + 0x28;
        PlacePicture(a0->mPicture, 0x80, v1, 0x28);
        PlacePicture(a0->mUnk_5c, 0x80, v1, 0x26);
    } else {
        PlacePicture(a0->mPicture, 0x80, 0x68, 0x28);
    }
    a0->mHomeX = a0->mPicture->mX;
    a0->mHomeY = a0->mPicture->mY;
    func_02028dd0(a0, a1);
}

void func_02028dd0(struct TitlePictureWork *a0, s32 a1) {
    struct Unk021139dc *v1;
    struct Unk021139dc *v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    a0->mScaleAxis = (u16) ((u32) ((v1->mUnk_00 >> 0x10) * 3) >> 0x10);
    a0->mScaleAxis = 0;
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    a0->mShrinking = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 2) >> 0x10);
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    a0->mSwayAxis = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 2) >> 0x10);
    v4 = func_0206eab8();
    v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
    a0->mSwayBackward = (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 2) >> 0x10);
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    if ((u16) ((u32) ((v5->mUnk_00 >> 0x10) * 2) >> 0x10) != 0) {
        a0->mSwayAxis = -1;
    } else {
        a0->mScaleAxis = -1;
    }
    a0->mSwayExtent = 2;
    if (a1 == 0) {
        if (a0->mSide == 0) {
            a0->mSwayExtent = 1;
            if (a0->mScaleAxis != -1) {
                a0->mScaleAxis = -1;
                v6 = func_0206eab8();
                v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                a0->mSwayAxis = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 2) >> 0x10);
            }
        }
    } else {
        a0->mSwayAxis = -1;
        v7 = func_0206eab8();
        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
        a0->mScaleAxis = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 3) >> 0x10);
    }
    a0->mUnk_38 = 0;
    a0->mScaleTurnCount = a0->mUnk_38;
    a0->mSwayFrames = 0;
    a0->mSwayTurnCount = a0->mSwayFrames;
    a0->mPicture->mScaleX = 0x1000;
    a0->mPicture->mScaleY = 0x1000;
}

void func_02028a64(void) {
    struct Unk02023e84Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    s32 v16;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_50 = CreatePicture(4, data_020d50f0, 1, -1, 1);
            PlacePicture(v1->mUnk_50, 0x80, 0x60, 2);
            v1->mUnk_50->mScaleY = 0;
            v3 = v1->mUnk_50;
            v3->mScaleX = v3->mScaleY;
            v1->mUnk_20 = -1;
            break;
        case -1:
            if (data_020d4efc != 0) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 1;
            v1->mUnk_2c = data_020d4efc;
            v1->mUnk_24 = data_020d4f04;
            v1->mUnk_28 = data_020d4f10;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v4 = v1->mUnk_1c;
            if (v4 <= 9) {
                v5 = v1->mUnk_50;
                v5->mScaleX = v5->mScaleX + 0x200;
                v6 = v1->mUnk_50;
                v6->mScaleY = v6->mScaleX;
                if (v1->mUnk_1c != 6) {
                    return;
                }
                func_02028818();
                return;
            }
            if (v4 <= 0xb) {
                v7 = v1->mUnk_50;
                v7->mScaleX = v7->mScaleX - 0x100;
                v8 = v1->mUnk_50;
                v8->mScaleY = v8->mScaleX;
                return;
            }
            v1->mUnk_50->mScaleY = 0x1000;
            v9 = v1->mUnk_50;
            v9->mScaleX = v9->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v10 = v1->mUnk_1c;
            if (v10 <= 2) {
                v11 = v1->mUnk_50;
                v11->mScaleX = v11->mScaleX + 0x100;
                v12 = v1->mUnk_50;
                v12->mScaleY = v12->mScaleX;
                return;
            }
            if (v10 <= 9) {
                v13 = v1->mUnk_50;
                v13->mScaleX = v13->mScaleX - 0x200;
                v14 = v1->mUnk_50;
                v14->mScaleY = v14->mScaleX;
                if (v1->mUnk_1c != 4) {
                    return;
                }
                DeleteTextsOfKind(4);
                return;
            }
            v1->mUnk_50->mScaleY = 0;
            v15 = v1->mUnk_50;
            v15->mScaleX = v15->mScaleY;
            v1->mUnk_1c = 0;
            if (v1->mUnk_2c == 3) {
                v1->mUnk_20 = -1;
            } else {
                v1->mUnk_20 = 1;
            }
            break;
        case 3:
            v16 = data_020d4efc;
            if (v1->mUnk_2c == v16 && v1->mUnk_24 == data_020d4f04 && v1->mUnk_28 == data_020d4f10) {
                return;
            }
            if (v16 == 0) {
                v1->mUnk_2c = v16;
                v1->mUnk_24 = 0;
                v1->mUnk_28 = data_020d4f10;
                v1->mUnk_20 = 2;
                return;
            }
            if (v16 == 2) {
                if (v1->mUnk_24 == data_020d4f04) {
                    return;
                }
                v1->mUnk_2c = v16;
                v1->mUnk_24 = data_020d4f04;
                v1->mUnk_28 = data_020d4f10;
                v1->mUnk_20 = 2;
                return;
            }
            if (v16 != 3) {
                return;
            }
            v1->mUnk_2c = v16;
            v1->mUnk_24 = 0;
            v1->mUnk_28 = data_020d4f10;
            v1->mUnk_20 = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_50));
            v1->mUnk_10 = 1;
            break;
    }
}
