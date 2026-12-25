#include "main/code_0204028c.h"
#include "code_02003d08.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203fac4.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

s32 data_020b7b40[2] = {0xa, 5};
struct Unk0210b878B *data_0210e05c;
s16 data_0210e060[10];
struct Unk0210bc6c *data_0210e0b4[0x20];
struct PictureFiles data_0210e134;

char data_020b7fc4[8] = "%s : %s";
char data_020b7fcc[8] = "%s : %s";
char data_0210e094[32];

void func_02040c0c(void) {
    struct Unk02040c0cZ *v1 = GetCurrentTask();
    s32 v2;
    char *b20[5][5] = {
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0}, {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0}, {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
    };
    char *b0[5] = {"Cook for $everyone!", "Cook for $everyone!", "Cook for $everyone!", "Cook for $everyone!",
                   "Cook for $everyone!"};

    func_020537c4(data_0210e094, 0x20, 0x20);
    v1->mUnk_20 = v1->mUnk_20 + 1;
    for (v2 = 1; v2 < v1->mUnk_2c; v2++) {
        if (v1->mUnk_20 == v2 * 0x64) {
            func_020537ac(data_0210e094, b20[GetLanguage()][v2 - 1]);
            InsertNumber((char *) data_0210e094, v1->mUnk_22[v2]);
            func_02037cf4(data_0210e094);
            return;
        }
    }
    if (v1->mUnk_20 == v1->mUnk_2c * 0x64) {
        func_02037cf4(b0[GetLanguage()]);
    }
    if (v1->mUnk_20 != (v1->mUnk_2c + 1) * 0x64) {
        return;
    }
    func_02037f40();
    func_0206dd6c(0x14, 0x96);
    *v1->mUnk_1c |= 8;
    v1->mUnk_10 = 1;
}

void func_020408f4(void) {
    struct Unk020408f4Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    s32 v11;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = v1->mUnk_24;
    if ((v3 & 8) == 0) {
        return;
    }
    if ((v3 & 1) == 0) {
        for (v4 = 0; v4 < data_020b7b40[data_0210e058]; v4++) {
            v5 = v4 + 1;
            if (IsPicturePressed(data_0210e0b4[v5], 0) != 0) {
                PlaySoundEffect(0xb);
                v1->mUnk_36 = v4;
                v1->mUnk_24 = v1->mUnk_24 | 1;
                data_0210e0b4[v5]->mPriority = 0;
                return;
            }
        }
    } else {
        v6 = v1->mUnk_36 + 1;
        if (v2->mUnk_04 != 1) {
            v1->mUnk_24 = v3 & 0xfffe;
            v7 = data_0210e0b4[v6];
            if (func_0204017c(v7->mX, v7->mY) == 0) {
                v8 = v1->mUnk_36;
                v9 = v8 % 5;
                PlacePicture(data_0210e0b4[v8 + 1], (v8 / 5 << 4) + 0xe1 - (v9 << 1), 0x84 - (v9 << 4), 1);
                data_0210e060[v1->mUnk_36] = 0;
                return;
            }
            data_0210e060[v1->mUnk_36] = 1;
            data_0210e0b4[v1->mUnk_36 + 1]->mPriority = 5;
            func_02037748(data_0210e0b4, data_020b7b40[data_0210e058], 1, 5);
            PlaySoundEffect(0x29);
            return;
        }
        data_0210e0b4[v6]->mX = v2->mUnk_00;
        data_0210e0b4[v6]->mY = v2->mUnk_02;
    }
    if (func_0203781c(data_0210e0b4[0x1b], 0xc, 0xc) == 0) {
        return;
    }
    SetPictureCell(data_0210e0b4[0x1b], 0x14);
    v1->mUnk_24 = v1->mUnk_24 | 4;
    func_0206dc78(2);
    StopSound(0x26);
    PlaySoundEffect(0x38);
    PlaySoundEffect(0x28);
    if (data_0210e058 == 0) {
        v1->mUnk_00 = func_02040810;
        v10 = CreatePicture(1, &data_0210e204, -1, 0, 0);
        data_0210e0b4[0x17] = v10;
        PlacePicture(v10, 0x77, 0x14, 1);
    } else {
        data_0210e0b4[0x1a]->mPriority = 3;
        v1->mUnk_00 = func_0204072c;
    }
    v11 = 0;
    v1->mUnk_28 = v11;
    do {
        if (v11 < 2) {
            SetPictureAnim(data_0210e0b4[v11 + 0x13], 8);
        } else {
            SetPictureAnim(data_0210e0b4[v11 + 0x13], 0xb);
        }
        v11++;
    } while (v11 < 4);
}

void func_02040810(void) {
    struct Unk020408f4Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = GetCurrentTask();
    if ((v1->mUnk_24 & 2) == 0) {
        if (IsPictureAnimFinished(data_0210e0b4[0x17]) == 0) {
            return;
        }
        v2 = CreatePicture(1, &data_0210e26c, -1, 0, 8);
        v3 = data_0210e0b4[0x1f];
        data_0210e0b4[0xb] = v2;
        PlacePicture(v2, 0x59, 0x3b, v3->mPriority - 1);
        PlaySoundEffect(0x29);
        v1->mUnk_24 = v1->mUnk_24 | 2;
        return;
    }
    if (IsPictureAnimFinished(data_0210e0b4[0xb]) == 0) {
        return;
    }
    data_0210e0b4[0x1a]->mPriority = 3;
    FreePictureAndClearPointer(&data_0210e0b4[0x17]);
    v1->mUnk_00 = func_0204072c;
}

void func_0204072c(void) {
    struct Unk020408f4Z *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    struct Unk0210bc6c *v7;

    v1 = GetCurrentTask();
    v2 = data_0210e0b4[0x12]->mX;
    v3 = data_0210e0b4[0x1a];
    v4 = v3->mX;
    if (v4 > v2) {
        v3->mX = v4 - 5;
    } else {
        v3->mX = v2;
    }
    v5 = data_0210e0b4[0x1a];
    v6 = v1->mUnk_28;
    v5->mY = v5->mY + (v6 / 2 - 0xa);
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (data_0210e0b4[0x1a]->mY < 0x31) {
        return;
    }
    if (data_0210e058 == 0) {
        v7 = CreatePicture(1, &data_0210e204, -1, 5, 0);
        data_0210e0b4[0] = v7;
        PlacePicture(v7, 0x59, 0x36, 1);
    }
    v1->mUnk_28 = 0;
    v1->mUnk_00 = func_0204054c;
}

void func_0204054c(void) {
    s32 v10;
    struct Unk020408f4Z *v1;
    s32 v2;
    s32 v9;

    v1 = GetCurrentTask();
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v2 = v1->mUnk_28;
    if (v2 >= 0x12c) {
        v1->mUnk_28 = 0;
        if (data_0210e058 == 0) {
            FreePictureAndClearPointer(&data_0210e0b4[0xb]);
            SetPictureAnim(data_0210e0b4[0], 6);
            data_0210e0b4[0]->mPriority = data_0210e0b4[0x1f]->mPriority - 1;
        } else {
            data_0210e0b4[0] = CreatePicture(1, &data_0210e204, -1, 6, 0);
            PlacePicture(data_0210e0b4[0], 0x59, 0x36, data_0210e0b4[0x1f]->mPriority - 1);
        }
        for (v9 = 0; v9 < data_020b7b40[data_0210e058]; v9++) {
            if (data_0210e060[v9] == 1) {
                SetPictureCell(data_0210e0b4[v9 + 1], 1);
            }
        }
        for (v10 = 0; v10 < 4; v10++) {
            FreePictureAndClearPointer((&data_0210e0b4[v10 + 0x13]));
        }
        v1->mUnk_00 = func_0204028c;
        PlaySoundEffect(0x37);
        return;
    }
    if (v2 % 0x64 != 0) {
        return;
    }
    if (data_0210e058 != 0) {
        return;
    }
    SetPictureAnim(data_0210e0b4[0], 5 - v2 / 0x64);
    data_0210e0b4[0xb]->mAlpha -= 0xc;
}

void func_0204028c(void) {
    struct Unk020408f4Z *v1 = GetCurrentTask();
    s32 v2;
    s32 v3;
    s32 v6;
    char b20[64];
    char *b84[5] = {"No. fried", "No. fried", "No. fried", "No. fried", "No. fried"};
    s16 v4 = 0;
    s16 v5 = 0;
    char *b104[5] = {"Answer", "Answer", "Answer", "Answer", "Answer"};

    data_0210e0b4[0x1a]->mY -= 2;
    if (data_0210e0b4[0x1a]->mY >= -0x32) {
        return;
    }
    for (v2 = 0; v2 < v1->mUnk_38; v2++) {
        v4 += v1->mUnk_2a[v2];
    }
    for (v2 = 0; v2 < data_020b7b40[data_0210e058]; v2++) {
        if (data_0210e060[v2] == 1) {
            v5++;
        }
    }
    if (v5 == v4) {
        v3 = 0;
        if (data_0210e05c->mUnk_01 - 1 <= data_0210e05c->mUnk_00) {
            data_0210e05c->mUnk_04 = 2;
        }
    } else {
        v6 = v5 - v4;
        if (v6 < 0) {
            v6 = -v6;
        }
        if (v6 == 1) {
            v3 = 1;
            data_0210e05c->mUnk_04 = v3;
        } else {
            v3 = 2;
            data_0210e05c->mUnk_04 = 1;
        }
    }
    data_0210e0b4[0x1d] = CreatePicture(1, &data_0210e134, 7, -1, 0);
    PlacePicture(data_0210e0b4[0x1d], 0x80, 0x63, 1);
    OS_SPrintf(b20, data_020b7fc4, b84[GetLanguage()], BuildNumberString(v5));
    CreateText(3, 0x80, 0x63, 0, &data_0210e2d4, (u8 *) b20, -1, 0x10, 1);
    data_0210e0b4[0x1e] = CreatePicture(1, &data_0210e134, 7, -1, 0);
    PlacePicture(data_0210e0b4[0x1e], 0x80, 0x81, 1);
    OS_SPrintf(b20, data_020b7fcc, b104[GetLanguage()], BuildNumberString(v4));
    CreateText(3, 0x80, 0x81, 0, &data_0210e2d4, (u8 *) b20, -1, 0x10, 1);
    func_0203773c(v3);
    v1->mUnk_00 = func_02040258;
}
