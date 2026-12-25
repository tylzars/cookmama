#include "main/code_0201d068.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_020222d8.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

struct PictureFiles data_020d37a4;
struct PictureFiles data_020d380c;
u8 data_020d39ac[104];

u8 data_020d3a14[104];
u8 data_020d3a7c[104];

void func_0201d700(struct Unk0201d700Z *a0) {
    a0->mUnk_30 = CreatePicture(1, &data_020d380c, -1, 0, 0);
    PlacePicture(a0->mUnk_30, 0x80, 0x60, 2);
    SetPictureAnimSpeed(a0->mUnk_30, 0);
    a0->mUnk_34 = CreatePicture(1, &data_020d380c, -1, 1, 0);
    PlacePicture(a0->mUnk_34, 0x80, 0x60, 2);
    SetPictureAnimSpeed(a0->mUnk_34, 0);
    a0->mUnk_38 = CreatePicture(1, &data_020d380c, 4, -1, 0);
    PlacePicture(a0->mUnk_38, 0x80, 0x60, 1);
    if (func_020197fc()->mUnk_16 != 3) {
        return;
    }
    a0->mUnk_3c = CreatePicture(1, &data_020d37a4, 0, -1, 0);
    PlacePicture(a0->mUnk_3c, 0x80, 0x60, 0x32);
    a0->mUnk_40 = CreatePicture(1, &data_020d37a4, 1, -1, 0);
    PlacePicture(a0->mUnk_40, 0x80, 0x60, 0x33);
    a0->mUnk_44 = CreatePicture(1, &data_020d37a4, 2, -1, 0);
    PlacePicture(a0->mUnk_44, 0x80, 0x60, 0x34);
    SetPictureAlpha(a0->mUnk_44, 0xf);
}

s32 func_0201d674(void) {
    struct Unk020d3328 *v1;
    struct TextParams *v2;

    v1 = func_020197fc();
    DeleteTextsOfKind(4);
    if (v1->mUnk_16 == 3) {
        v2 = func_0201f4a0(0x18);
        func_020537ac(v2->mString, func_02019684(v1->mUnk_04, v1->mUnk_08));
        return func_0201f4ec(0x18, data_020d3a7c);
    }
    func_0201f4a0(0x17)->mString = v1->mUnk_24->mUnk_04 + 1;
    return func_0201f4ec(0x17, data_020d3a7c);
}

void func_0201d61c(s32 a0) {
    struct Task *v3;
    s32 v2;
    s32 v1;

    v1 = a0 / 8;
    v2 = 0;
    if (v1 <= 0) {
        return;
    }
    do {
        v3 = AddTask(func_0201d400, 0x10);
        v3->mUnk_24 = v2;
        v2++;
        v3->mUnk_28 = v1;
    } while (v2 < v1);
}

void func_0201d400(void) {
    struct Unk0201d3b0 *v1;
    s32 v2;
    u16 v3;
    struct Unk021139dc *v4;
    u16 v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v3 = v1->mUnk_28 * 0x1e;
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            if (v3 == 0) {
                v5 = v4->mUnk_00 >> 0x10;
            } else {
                v5 = (u32) ((v4->mUnk_00 >> 0x10) * v3) >> 0x10;
            }
            v1->mUnk_2c = v5;
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            v1->mUnk_2c = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x78) >> 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_2c = v1->mUnk_2c - 1;
            if (v1->mUnk_2c >= 0) {
                return;
            }
            v1->mUnk_34[v1->mUnk_24] = CreatePicture(4, data_020d39ac, -1, 0xb, 0);
            PlacePicture(v1->mUnk_34[v1->mUnk_24], (s16) func_0201d3b0(v1), 0x60, 0xa);
            RandomizePictureAnimTime(v1->mUnk_34[v1->mUnk_24]);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(v1->mUnk_34[v1->mUnk_24]) != 1) {
                return;
            }
            v7 = func_0206eab8();
            v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
            v1->mUnk_2c = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 0x78) >> 0x10);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 3:
            v1->mUnk_2c = v1->mUnk_2c - 1;
            if (v1->mUnk_2c >= 0) {
                return;
            }
            SetPictureAnim(v1->mUnk_34[v1->mUnk_24], 0xb);
            v1->mUnk_20 = v1->mUnk_20 - 1;
            break;
    }
}

s32 func_0201d3b0(struct Unk0201d3b0 *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_28;
    v2 = 0x100 / v1;
    v3 = 0x80 - v1 / 2 * v2;
    if (v1 % 2 == 0) {
        v3 += v2 / 2;
    }
    return v3 + a0->mUnk_24 * v2;
}

void func_0201d068(void) {
    struct Unk0201d700Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v3 = func_020227c4(1, func_020197fc()->mUnk_00);
            if (v3 > 2) {
                PlaySoundEffect(0x12);
                v1->mUnk_20 = 0x63;
                return;
            }
            v1->mUnk_50 = CreatePicture(4, data_020d3a14, -1, v3 + 3, 1);
            PlacePicture(v1->mUnk_50, 0x118, 0, 2);
            v1->mUnk_50->mScaleY = 0;
            v4 = v1->mUnk_50;
            v4->mScaleX = v4->mScaleY;
            v1->mUnk_54 = CreatePicture(4, data_020d3a14, 0x46, -1, 8);
            PlacePicture(v1->mUnk_54, 0x11b, 3, 3);
            v1->mUnk_54->mAlpha = 0;
            SetPictureObjMode(v1->mUnk_54, 1);
            if (v3 == 0) {
                v1->mUnk_58 = CreatePicture(4, data_020d39ac, -1, 0xa, 1);
                PlacePicture(v1->mUnk_58, 0xe0, 0x48, 1);
            }
            v1->mUnk_20++;
            break;
        case 1:
            v1->mUnk_1c++;
            v5 = v1->mUnk_1c;
            if (v5 <= 9) {
                v6 = v1->mUnk_50;
                v6->mScaleX += 0x200;
                v7 = v1->mUnk_50;
                v7->mScaleY = v7->mScaleX;
                if (v1->mUnk_1c != 6) {
                    return;
                }
                PlaySoundEffect(0x14 - func_020227c4(1, func_020197fc()->mUnk_00));
                return;
            }
            if (v5 <= 0xb) {
                v8 = v1->mUnk_50;
                v8->mScaleX -= 0x100;
                v9 = v1->mUnk_50;
                v9->mScaleY = v9->mScaleX;
                return;
            }
            v1->mUnk_50->mScaleY = 0x1000;
            v10 = v1->mUnk_50;
            v10->mScaleX = v10->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c++;
            v11 = v1->mUnk_1c;
            if (v11 <= 2) {
                v12 = v1->mUnk_50;
                v12->mScaleX += 0x100;
                v13 = v1->mUnk_50;
                v13->mScaleY = v13->mScaleX;
                return;
            }
            if (v11 <= 9) {
                v14 = v1->mUnk_50;
                v14->mScaleX -= 0x200;
                v15 = v1->mUnk_50;
                v15->mScaleY = v15->mScaleX;
                return;
            }
            v1->mUnk_50->mScaleY = 0;
            v16 = v1->mUnk_50;
            v16->mScaleX = v16->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x63;
            break;
        case 3:
            if (IsPictureAnimFinished(v1->mUnk_50) != 1) {
                return;
            }
            FreePictureAnim(v1->mUnk_50);
            v17 = v1->mUnk_50;
            v17->mImageIndex += 3;
            v18 = v1->mUnk_50;
            SetPictureAnim(v18, v18->mImageIndex);
            v1->mUnk_54->mAlpha = 0xb;
            v1->mUnk_20++;
            break;
        case 4:
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_50));
            FreePictureAndClearPointer((&v1->mUnk_54));
            FreePictureAndClearPointer((&v1->mUnk_58));
            v1->mUnk_10 = 1;
            break;
    }
}
