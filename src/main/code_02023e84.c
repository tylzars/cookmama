#include "main/code_02023e84.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_020222d8.h"
#include "main/code_020232a0.h"
#include "main/code_02023ab0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

u8 data_020d4b2c[104];

void func_02024340(struct Unk020241f0 *a0) {
    s32 v1;
    s16 v2;
    s16 v3;

    v1 = a0->mUnk_24;
    if (v1 < 5) {
        v2 = (v1 - 2) * 0x2c + 0x80;
        v3 = 0x60;
    } else {
        v2 = (v1 - 7) * 0x28 + 0x80;
        v3 = 0x98;
    }
    PlacePicture(a0->mUnk_50, v2, v3, 0x28);
    a0->mUnk_4c = a0->mUnk_50->mX;
    a0->mUnk_4e = a0->mUnk_50->mY;
    func_020241f0(a0);
}

void func_020241f0(struct Unk020241f0 *a0) {
    struct Unk021139dc *v1;
    struct Unk021139dc *v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    a0->mUnk_30 = (u16) ((u32) ((v1->mUnk_00 >> 0x10) * 3) >> 0x10);
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    a0->mUnk_2c = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 2) >> 0x10);
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    a0->mUnk_40 = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 2) >> 0x10);
    v4 = func_0206eab8();
    v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
    a0->mUnk_3c = (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 2) >> 0x10);
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    if ((u16) ((u32) ((v5->mUnk_00 >> 0x10) * 2) >> 0x10) != 0) {
        a0->mUnk_40 = -1;
    } else {
        a0->mUnk_30 = -1;
    }
    a0->mUnk_38 = 0;
    a0->mUnk_34 = a0->mUnk_38;
    a0->mUnk_48 = 0;
    a0->mUnk_44 = a0->mUnk_48;
    a0->mUnk_50->mScaleX = 0x1000;
    a0->mUnk_50->mScaleY = 0x1000;
}

void func_02023e84(void) {
    struct Unk02023e84Y *v1;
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
    switch (v1->mUnk_20) {
        case 0:
            v1->mUnk_50 = CreatePicture(4, data_020d4b2c, 1, -1, 1);
            PlacePicture(v1->mUnk_50, 0x80, 0x60, 2);
            v1->mUnk_50->mScaleY = 0;
            v3 = v1->mUnk_50;
            v3->mScaleX = v3->mScaleY;
            v1->mUnk_20 = -1;
            break;
        case -1:
            if (data_020d4590 != 0) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 1;
            v1->mUnk_2c = data_020d4590;
            v1->mUnk_24 = data_020d45a4;
            v1->mUnk_28 = data_020d457c;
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
                func_02023ab0();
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
            v16 = data_020d4590;
            if (v1->mUnk_2c == v16 && v1->mUnk_24 == data_020d45a4 && v1->mUnk_28 == data_020d457c) {
                return;
            }
            if (v16 == 0) {
                v1->mUnk_2c = v16;
                v1->mUnk_24 = 0;
                v1->mUnk_28 = data_020d457c;
                v1->mUnk_20 = 2;
                return;
            }
            if (v16 == 2) {
                if (v1->mUnk_24 == data_020d45a4) {
                    return;
                }
                v1->mUnk_2c = v16;
                v1->mUnk_24 = data_020d45a4;
                v1->mUnk_28 = data_020d457c;
                v1->mUnk_20 = 2;
                return;
            }
            if (v16 != 3) {
                return;
            }
            v1->mUnk_2c = v16;
            v1->mUnk_24 = 0;
            v1->mUnk_28 = data_020d457c;
            v1->mUnk_20 = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_50));
            v1->mUnk_10 = 1;
            break;
    }
}
