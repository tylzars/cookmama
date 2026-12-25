#include "main/code_02062284.h"
#include "cell_data_unpack.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_020590d4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

s32 data_0211277c;

void func_02062d18(void) {
    struct Unk02062a74Z *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    s32 v11;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_48;
    if (v2 == 0) {
        for (v4 = 0; v4 < 4; v4++) {
            v5 = v4 + 7;
            v6 = v1->mUnk_1c[v5];
            if (v6->mAlpha != 0 && IsPicturePressed(v6, 0) != 0) {
                func_0206dc78(2);
                PlaySoundEffect(0xb);
                v1->mUnk_48 = v4 + 1;
                v1->mUnk_50 = v1->mUnk_1c[v5]->mX - v3->mUnk_00;
                v1->mUnk_54 = v1->mUnk_1c[v5]->mY - v3->mUnk_02;
                v1->mUnk_1c[v5]->mPriority = 0xa;
            }
        }
        return;
    }
    v7 = v2 + 6;
    if (v3->mUnk_04 == 1) {
        v1->mUnk_1c[v7]->mX = v3->mUnk_00 + v1->mUnk_50;
        v1->mUnk_1c[v7]->mY = v3->mUnk_02 + v1->mUnk_54;
        return;
    }
    v8 = v1->mUnk_1c[v7];
    v10 = v8->mX - 0x44;
    v9 = v8->mY - 0x58;
    if (v10 * v10 + v9 * v9 <= 0x400) {
        v8->mX = 0x44;
        v1->mUnk_1c[v7]->mY = 0x44;
        v1->mUnk_1c[v7]->mAlpha = 0;
        v1->mUnk_1c[6]->mAlpha = 0x1f;
        v1->mUnk_1c[5]->mAlpha = v1->mUnk_1c[6]->mAlpha;
        v1->mUnk_1c[4]->mAlpha = v1->mUnk_1c[5]->mAlpha;
        v1->mUnk_1c[3]->mAlpha = v1->mUnk_1c[4]->mAlpha;
        v1->mUnk_1c[2]->mAlpha = v1->mUnk_1c[3]->mAlpha;
        v1->mUnk_1c[0]->mFiles = &data_02112854;
        SetPictureCell(v1->mUnk_1c[0], 0);
        v1->mUnk_68 = 1;
    } else {
        func_0206dc78(-1);
        v11 = ((v1->mUnk_48 - 1) & 1) != 0 ? 0x18 : -0x20;
        v1->mUnk_1c[v7]->mX = v11 + 0xc0;
        v1->mUnk_1c[v7]->mY = (v1->mUnk_48 - 1) * 0x24 + 0x29;
        v1->mUnk_1c[v7]->mPriority = 0x23;
    }
    v1->mUnk_48 = 0;
}

void func_02062a74(void) {
    struct Unk02062a74Z *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_6c;
    if (v2 < data_0211277c * 5) {
        v1->mUnk_6c = v2 + 1;
        v4 = data_0211277c;
        v5 = v1->mUnk_6c;
        if (v5 % v4 == 0) {
            v6 = v5 / v4;
            if (v6 < 5) {
                SetPictureCell(v1->mUnk_1c[0], v6);
            } else {
                v1->mUnk_4c = 0;
                v1->mUnk_68 = 3;
                v1->mUnk_6c = 0;
                v1->mUnk_48 = 0;
                return;
            }
        }
        func_02062548(v1->mUnk_6c);
    }
    v7 = v1->mUnk_48;
    if (v7 == 0) {
        for (v8 = 0; v8 < 4; v8++) {
            if ((v1->mUnk_4c & (1 << v8)) == 0 && IsPictureDown(v1->mUnk_1c[v8 + 3], 0) != 0) {
                v1->mUnk_48 = v8 + 1;
                v1->mUnk_58 = v3->mUnk_00;
                v1->mUnk_50 = v1->mUnk_58;
                v1->mUnk_5c = v3->mUnk_02;
                v1->mUnk_54 = v1->mUnk_5c;
            }
        }
        return;
    }
    v9 = v7 + 2;
    if (v3->mUnk_04 == 1) {
        v10 = v3->mUnk_02 - 0x58;
        v11 = v3->mUnk_00 - 0x44;
        if (v11 * v11 + v10 * v10 < 9) {
            return;
        }
        v13 = (u16) (FX_Atan2Idx(v10, v11) + 0x4000);
        switch (v1->mUnk_48) {
            case 2:
                v14 = v13 >= 0x1000 && v13 <= 0x3000;
                break;
            case 4:
                v14 = v13 >= 0x5000 && v13 <= 0x7000;
                break;
            case 3:
                v14 = v13 >= 0x9000 && v13 <= 0xb000;
                break;
            case 1:
                v14 = v13 >= 0xd000 && v13 <= 0xf000;
                break;
        }
        if (v14 == 1) {
            v15 = v3->mUnk_02 - v1->mUnk_5c;
            v16 = v3->mUnk_00 - v1->mUnk_58;
            if (v16 * v16 + v15 * v15 >= 0x240) {
                PlaySoundEffect(0x23);
                func_02062348(-v9);
                SetPictureAnim(v1->mUnk_1c[v9], v1->mUnk_48 - 1);
                v1->mUnk_4c = v1->mUnk_4c | (1 << v1->mUnk_48 - 1);
                v1->mUnk_48 = 0;
                if (v1->mUnk_4c == 0xf) {
                    v1->mUnk_4c = 0;
                    v1->mUnk_68 = 2;
                    v1->mUnk_6c = 0;
                }
            }
            v1->mUnk_50 = v3->mUnk_00;
            v1->mUnk_54 = v3->mUnk_02;
            return;
        }
        v1->mUnk_48 = 0;
        return;
    }
    v1->mUnk_48 = 0;
}

void func_020628cc(void) {
    struct Unk02062a74Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    v1->mUnk_6c = v1->mUnk_6c + 1;
    v2 = v1->mUnk_6c;
    if (v2 < 0x28) {
        return;
    }
    v3 = v2 - 0x28;
    if (v3 <= 0x3c) {
        if (v3 == 0x1e) {
            func_0206ce88();
            v4 = 0;
            v5 = 6;
            do {
                v6 = v4 + 3;
                FreePictureAnim(v1->mUnk_1c[v6]);
                SetPictureCell(v1->mUnk_1c[v6], v5);
                v4++;
                v1->mUnk_1c[v6]->mAlpha = 0;
                v5 += 7;
            } while (v4 < 4);
            v1->mUnk_1c[2]->mAlpha = 0;
            v1->mUnk_1c[0]->mFiles = &data_021127ec;
            SetPictureCell(v1->mUnk_1c[0], 3);
        }
        v7 = data_0207c53c[(v3 << 0xf) / 0x3c >> 4].mUnk_00[0] << 7;
        v8 = v7 / 0x1000;
        v1->mUnk_1c[1]->mX = 0x40 - v8;
        v1->mUnk_1c[0]->mX = v1->mUnk_1c[1]->mX;
        v1->mUnk_1c[6]->mX = 0x44 - v8;
        v1->mUnk_1c[5]->mX = v1->mUnk_1c[6]->mX;
        v1->mUnk_1c[4]->mX = v1->mUnk_1c[5]->mX;
        v1->mUnk_1c[3]->mX = v1->mUnk_1c[4]->mX;
        v1->mUnk_1c[2]->mX = v1->mUnk_1c[3]->mX;
        return;
    }
    v1->mUnk_60 = v1->mUnk_60 + 1;
    v1->mUnk_68 = 0;
    v1->mUnk_6c = v1->mUnk_68;
    if (v1->mUnk_60 + v1->mUnk_64 == 4) {
        return;
    }
    func_0206dc78(1);
}

void func_020626dc(void) {
    struct Unk02062a74Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    if (v1->mUnk_6c == 0) {
        PlaySoundEffect(0x25);
        SetPictureCell(v1->mUnk_1c[1], 4);
        v1->mUnk_1c[1]->mPriority = 0;
        SetPictureCell(v1->mUnk_1c[2], 1);
        v1->mUnk_1c[2]->mX = 0x64;
        v2 = 0;
        v1->mUnk_1c[0]->mAlpha = v2;
        v3 = 6;
        do {
            v4 = v2 + 3;
            FreePictureAnim(v1->mUnk_1c[v4]);
            SetPictureCell(v1->mUnk_1c[v4], v3);
            v2++;
            v1->mUnk_1c[v4]->mAlpha = 0;
            v3 += 7;
        } while (v2 < 4);
    }
    v5 = v1->mUnk_6c;
    if (v5 % 0x12 == 0) {
        PlaySoundEffect(0x1a);
    }
    v1->mUnk_6c = v1->mUnk_6c + 1;
    v6 = v1->mUnk_6c;
    if (v6 <= 0xb4) {
        v7 = v6 * 0xa0000;
        v8 = data_0207c53c[(u16) (v7 / 0xb4) >> 4].mUnk_00[0] << 6;
        v1->mUnk_1c[1]->mX = v8 / 0x1000 + 0x40;
        return;
    }
    SetPictureCell(v1->mUnk_1c[1], 2);
    v1->mUnk_1c[1]->mPriority = 0x2d;
    SetPictureCell(v1->mUnk_1c[2], 3);
    v1->mUnk_1c[2]->mX = 0x44;
    v1->mUnk_1c[2]->mAlpha = 0;
    v1->mUnk_1c[0]->mFiles = &data_021127ec;
    SetPictureCell(v1->mUnk_1c[0], 3);
    v1->mUnk_1c[0]->mAlpha = 0x1f;
    v1->mUnk_64 = v1->mUnk_64 + 1;
    v1->mUnk_68 = 0;
    v1->mUnk_6c = v1->mUnk_68;
    if (v1->mUnk_60 + v1->mUnk_64 == 4) {
        return;
    }
    func_0206dc78(1);
}

void func_02062548(s32 a0) {
    s32 v1;
    s32 v3;
    s32 v2;
    struct Unk0210bc6c *v6;
    s16 b4[4] = {0x68, 0x10, 0x78, 0x30};
    s16 b12[4] = {0x78, 0x70, 0x40, 0x30};

    v1 = a0 / data_0211277c;
    if (v1 == 2) {
        if (a0 % 0x1e != 0) {
            return;
        }
    } else if (v1 == 3) {
        if (a0 % 0x14 != 0) {
            return;
        }
    } else {
        if (v1 != 4) {
            return;
        }
        if (a0 % 0xa != 0) {
            return;
        }
    }
    v2 = v1 - 1 << 0xc;
    v3 = 0;
    do {
        v6 = CreatePicture(1, &data_02112854, 0, v3, 0x40);
        v6->mX = b4[v3];
        v6->mY = b12[v3];
        v6->mPriority = 0x28;
        SetPictureAnimSpeed(v6, v2);
        v3++;
    } while (v3 < 4);
}

static inline u16 func_02062348_inline(struct Unk021139dc *v1, u16 v2) {
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (v2 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return (u32) ((v1->mUnk_00 >> 0x10) * v2) >> 0x10;
}

void func_02062348(s32 a0) {
    s32 v1;
    struct Unk02062a74Z *v2;
    struct Unk0210bc6c *v13;
    s32 v7;
    s32 v4;
    s16 *v6;
    struct Unk0210bc6c *v5;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    v1 = a0;
    v2 = GetCurrentTask();
    if (v1 >= 0) {
        if (func_02062348_inline(func_0206eab8(), 0x64) != 0) {
            return;
        }
        v4 = 1;
    } else {
        v1 *= -1;
        v4 = 5;
    }
    v5 = v2->mUnk_1c[v1];
    v6 = &NNS_G2dGetCellDataByIdx(v5->mFiles->mCells, v5->mImageIndex)->mMaxX;
    v7 = 0;
    if (v4 <= 0) {
        return;
    }
    v8 = 0x11;
    v9 = 1;
    v10 = 0x20;
    v11 = 0;
    v12 = -1;
    do {
        v13 = CreatePicture(1, &data_02112854, v10, v12, 1);
        v13->mX = v6[2] + v2->mUnk_1c[v1]->mX + func_02062348_inline(func_0206eab8(), v2->mUnk_1c[v1]->mWidth);
        v13->mY = v6[3] + v2->mUnk_1c[v1]->mY + func_02062348_inline(func_0206eab8(), v2->mUnk_1c[v1]->mHeight);
        v13->mPriority = 0;
        v13->mScaleY = 0;
        v13->mScaleX = v13->mScaleY;
        AddTask(func_02062284, 0x11)->mUnk_1c = (s32 *) v13;
        v7++;
    } while (v7 < v4);
}

void func_02062284(void) {
    struct Unk02062284Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v1->mUnk_20 = v1->mUnk_20 + 1;
    v2 = v1->mUnk_20;
    if (v2 < 0x3c) {
        v1->mUnk_1c->mScaleY = (v2 << 0xc) / 0x3c;
        v3 = v1->mUnk_1c;
        v3->mScaleX = v3->mScaleY;
        v4 = v1->mUnk_20 * 0x1f;
        v1->mUnk_1c->mAlpha = 0x1f - v4 / 0x3c;
        v5 = v1->mUnk_20 * 5;
        v1->mUnk_1c->mPriority = v5 / 0x3c;
        return;
    }
    FreePictureAndClearPointer(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}
