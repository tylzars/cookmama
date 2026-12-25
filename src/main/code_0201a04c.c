#include "main/code_0201a04c.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_02025e9c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

s32 data_020d34a8;
s32 data_020d34ac;
s32 data_020d34b0;
u8 data_020d3734[104];

u8 data_020d36cc[104];

void func_0201a7bc(void) {
    struct Unk0201a7bcY *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    s32 v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;

    func_020197fc();
    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_30 = CreatePicture(1, &data_020d34c4, -1, 4, 1);
            PlacePicture(v1->mUnk_30, 0x30, 0xb4, 0x1f);
            v1->mUnk_28 = 5;
            RandomizePictureAnimTime(v1->mUnk_30);
            v1->mUnk_30->mScaleY = 0;
            v3 = v1->mUnk_30;
            v3->mScaleX = v3->mScaleY;
            v1->mUnk_20 = -1;
            break;
        case -1:
            if (data_020d34b0 == 0) {
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 1;
            }
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v4 = v1->mUnk_28;
            v5 = v1->mUnk_1c;
            if (v5 < v4) {
                return;
            }
            v6 = v5 - v4;
            if (v6 <= 9) {
                v7 = v1->mUnk_30;
                v7->mScaleX = v7->mScaleX + 0x200;
                v8 = v1->mUnk_30;
                v8->mScaleY = v8->mScaleX;
                return;
            }
            if (v6 <= 0xb) {
                v9 = v1->mUnk_30;
                v9->mScaleX = v9->mScaleX - 0x100;
                v10 = v1->mUnk_30;
                v10->mScaleY = v10->mScaleX;
                return;
            }
            v1->mUnk_30->mScaleY = 0x1000;
            v11 = v1->mUnk_30;
            v11->mScaleX = v11->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            if (v1->mUnk_30->mScaleX == 0) {
                return;
            }
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v12 = v1->mUnk_28;
            v13 = v1->mUnk_1c;
            if (v13 < v12) {
                return;
            }
            v14 = v13 - v12;
            if (v14 <= 2) {
                v15 = v1->mUnk_30;
                v15->mScaleX = v15->mScaleX + 0x100;
                v16 = v1->mUnk_30;
                v16->mScaleY = v16->mScaleX;
                return;
            }
            if (v14 <= 9) {
                v17 = v1->mUnk_30;
                v17->mScaleX = v17->mScaleX - 0x200;
                v18 = v1->mUnk_30;
                v18->mScaleY = v18->mScaleX;
                return;
            }
            v1->mUnk_30->mScaleY = 0;
            v19 = v1->mUnk_30;
            v19->mScaleX = v19->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x63;
            break;
        case 3:
            if (data_020d34b0 != 0) {
                v1->mUnk_20 = 2;
                return;
            }
            if (IsPicturePressed(v1->mUnk_30, 0) == 0) {
                return;
            }
            PlaySoundEffect(3);
            FreePictureAnim(v1->mUnk_30);
            SetPictureCell(v1->mUnk_30, 6);
            v1->mUnk_2c = RecipeSelectInit;
            data_020d34b0 = 1;
            v1->mUnk_20 = 2;
            break;
        case 0x63:
            if (v1->mUnk_2c == 0) {
                return;
            }
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c > 0xa) {
                data_020d34b8 = v1->mUnk_2c;
                v1->mUnk_2c = 0;
            }
            break;
    }
}

void func_0201a50c(void) {
    struct Unk0201a3b0 *v1;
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
            v1->mUnk_40 = CreatePicture(4, data_020d36cc, 9, -1, 1);
            PlacePicture(v1->mUnk_40, 0x80, 0x60, 1);
            v1->mUnk_40->mScaleY = 0;
            v3 = v1->mUnk_40;
            v3->mScaleX = v3->mScaleY;
            v1->mUnk_20 = -1;
            break;
        case -1:
            if (data_020d34ac == 0) {
                return;
            }
            if (data_020d34b0 > 0) {
                return;
            }
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c <= 0x1e) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 1;
            v1->mUnk_28 = data_020d34ac;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v4 = v1->mUnk_1c;
            if (v4 <= 9) {
                v5 = v1->mUnk_40;
                v5->mScaleX = v5->mScaleX + 0x200;
                v6 = v1->mUnk_40;
                v6->mScaleY = v6->mScaleX;
                if (v1->mUnk_1c != 6) {
                    return;
                }
                func_0201a3b0(v1);
                return;
            }
            if (v4 <= 0xb) {
                v7 = v1->mUnk_40;
                v7->mScaleX = v7->mScaleX - 0x100;
                v8 = v1->mUnk_40;
                v8->mScaleY = v8->mScaleX;
                return;
            }
            v1->mUnk_40->mScaleY = 0x1000;
            v9 = v1->mUnk_40;
            v9->mScaleX = v9->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v10 = v1->mUnk_1c;
            if (v10 <= 2) {
                v11 = v1->mUnk_40;
                v11->mScaleX = v11->mScaleX + 0x100;
                v12 = v1->mUnk_40;
                v12->mScaleY = v12->mScaleX;
                return;
            }
            if (v10 <= 9) {
                v13 = v1->mUnk_40;
                v13->mScaleX = v13->mScaleX - 0x200;
                v14 = v1->mUnk_40;
                v14->mScaleY = v14->mScaleX;
                if (v1->mUnk_1c != 4) {
                    return;
                }
                DeleteText(4, v1->mUnk_24);
                return;
            }
            v1->mUnk_40->mScaleY = 0;
            v15 = v1->mUnk_40;
            v15->mScaleX = v15->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = -1;
            break;
        case 3:
            v16 = data_020d34ac;
            if (v1->mUnk_28 != v16) {
                v1->mUnk_28 = v16;
                v1->mUnk_20 = 2;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_40));
            v1->mUnk_10 = 1;
            break;
    }
}

void func_0201a3b0(struct Unk0201a3b0 *a0) {
    struct Unk020d3328 *v1;
    s32 v2;
    struct RandomState *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = func_020197fc();
    DeleteText(4, a0->mUnk_24);
    v2 = v1->mUnk_16;
    if (v2 == 2) {
        v3 = GetRandomState();
        v3->mValue = v3->mMultiplier * v3->mValue + v3->mIncrement;
        v4 = (u16) ((u32) ((v3->mValue >> 0x10) * 2) >> 0x10) != 0 ? 0x39 : 0x40;
    } else {
        v5 = data_020d34ac;
        if ((u32) (v5 - 2) <= 1) {
            v4 = v5 == 2 ? 0x39 : 0x3f;
            if (v1->mUnk_38 == v1->mUnk_3a - 1) {
                v4 = 0x3a;
            }
        } else if (data_020d34a8 != 0) {
            v4 = 0x3e;
        } else {
            v6 = v1->mUnk_38;
            if (v6 == 0) {
                v4 = 0x39;
                if (v2 == 3 && v1->mUnk_00 == v1->mUnk_08) {
                    v4 = v1->mUnk_3c[v6 - 1].mUnk_04 + 0x3b;
                }
            } else if (v6 == v1->mUnk_3a - 1) {
                v4 = 0x3a;
                if (v2 == 3 && v1->mUnk_00 == v1->mUnk_04) {
                    v4 = v1->mUnk_3c[v6 - 1].mUnk_04 + 0x3b;
                }
            } else {
                v4 = v1->mUnk_3c[v6 - 1].mUnk_04 + 0x3b;
            }
        }
    }
    SetupTextParams(v4);
    a0->mUnk_24 = CreateTextFromTable(v4, data_020d3734);
}

void func_0201a04c(void) {
    struct Unk0201a04cY *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    s32 v8;
    struct Unk0210bc6c *v9;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_30 = CreatePicture(1, &data_020d34c4, 0x4b, -1, 2);
            PlacePicture(v1->mUnk_30, 0x80, 0x98, 0x25);
            SetPictureAlpha(v1->mUnk_30, 0x1b);
            v1->mUnk_34 = CreatePicture(1, &data_020d34c4, 0x4a, -1, 2);
            PlacePicture(v1->mUnk_34, 0x80, 0x98, 0x26);
            v1->mUnk_34->mAngle = v1->mUnk_30->mAngle + 0xffffe002;
            SetPictureAlpha(v1->mUnk_34, 0);
            v1->mUnk_38 = CreatePicture(1, &data_020d34c4, 0x49, -1, 2);
            PlacePicture(v1->mUnk_38, 0x80, 0x98, 0x27);
            v1->mUnk_38->mAngle = v1->mUnk_34->mAngle + 0xffffe002;
            SetPictureAlpha(v1->mUnk_38, 0);
            v1->mUnk_20 = (u32) v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v3 = v1->mUnk_1c;
            if (v3 % 3 == 0) {
                v4 = v1->mUnk_30;
                v4->mAngle = v4->mAngle + 0x1ffe;
                v1->mUnk_34->mAngle = v1->mUnk_30->mAngle + 0xffffe002;
                v1->mUnk_38->mAngle = v1->mUnk_34->mAngle + 0xffffe002;
            }
            SetPictureAlpha(v1->mUnk_34, 0x17);
            SetPictureAlpha(v1->mUnk_38, 0x13);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v5 = v1->mUnk_1c;
            if (v5 % 3 == 0) {
                v6 = v1->mUnk_30;
                v6->mAngle = v6->mAngle + 0x1ffe;
                v1->mUnk_34->mAngle = v1->mUnk_30->mAngle + 0xffffe002;
                v1->mUnk_38->mAngle = v1->mUnk_34->mAngle + 0xffffe002;
            }
            v7 = v1->mUnk_1c;
            if (0x1f - (v7 << 1) <= 0) {
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 0x63;
                return;
            }
            SetPictureAlpha(v1->mUnk_30, 0x1f - v7);
            SetPictureAlpha(v1->mUnk_34, 0x1f - v1->mUnk_1c);
            SetPictureAlpha(v1->mUnk_38, 0x1f - v1->mUnk_1c);
            break;
        case 3:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v8 = v1->mUnk_1c;
            if (v8 % 3 != 0) {
                return;
            }
            v9 = v1->mUnk_30;
            v9->mAngle = v9->mAngle + 0x1ffe;
            v1->mUnk_34->mAngle = v1->mUnk_30->mAngle + 0xffffe002;
            v1->mUnk_38->mAngle = v1->mUnk_34->mAngle + 0xffffe002;
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_30));
            FreePictureAndClearPointer((&v1->mUnk_34));
            FreePictureAndClearPointer((&v1->mUnk_38));
            v1->mUnk_10 = 1;
            break;
    }
}
