#include "main/code_0201aac4.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

struct PictureFiles data_020d3594;

void func_0201aac4(void) {
    s32 v4;
    s32 v26;
    struct Unk020d3328 *v1;
    struct Unk0201aac4_109 *v2;
    s32 v5;
    s32 v3;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v14;
    s32 v24;
    s32 v25;
    struct TextParams *v27;
    struct TextParams *v28;
    s32 v29;
    struct Unk0210bc6c *v30;
    struct Unk0210bc6c *v31;
    struct Unk0210bc6c *v32;
    struct Unk0210bc6c *v33;
    struct Unk0210bc6c *v34;
    s32 v43;
    s32 v44;
    s32 v45;
    struct Unk0210bc6c *v46;
    struct Unk0210bc6c *v47;
    struct Unk0210bc6c *v48;
    struct Unk0210bc6c *v49;
    struct Unk0210bc6c *v50;

    v1 = func_020197fc();
    v2 = GetCurrentTask();
    v1->mUnk_2c = func_02019598(v1->mUnk_1e);
    v3 = v2->mUnk_20;
    v4 = v1->mUnk_2c->mUnk_00;
    switch (v3) {
        case 0:
            data_020d34a8 = -1;
            v2->mUnk_50[v4] = CreatePicture(1, &data_020d34c4, 2, -1, 1);
            PlacePicture(v2->mUnk_50[v4], 0x80, 0x20, 6);
            v2->mUnk_50[v4]->mScaleY = 0;
            v6 = v2->mUnk_50[v4];
            v6->mScaleX = v6->mScaleY;
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00; v5++) {
                v2->mUnk_50[v5] = CreatePicture(1, &data_020d34c4, -1, 2, 1);
                PlacePicture(v2->mUnk_50[v5], 0x80, (s16) (v5 * 0x1e + 0x4e), 5);
                RandomizePictureAnimTime(v2->mUnk_50[v5]);
                v2->mUnk_28[v5] = v5 * 2 + 2;
                v2->mUnk_50[v5]->mScaleY = 0;
                v14 = v2->mUnk_50[v5];
                v14->mScaleX = v14->mScaleY;
            }
            v2->mUnk_1c = 0;
            SetTextsVisible(3, 0);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00 + 1; v5++) {
                v24 = v2->mUnk_28[v5];
                v25 = v2->mUnk_1c;
                if (v25 >= v24) {
                    if (v25 - v24 == 8) {
                        if (v5 != v4) {
                            v26 = 2;
                            if (((struct Unk02019480Y *) GetSaveData())
                                    ->mUnk_0c[v1->mUnk_2c->mUnk_08[v5].mUnk_00]
                                    .mUnk_00 != 0) {
                                v26 = 1;
                            }
                            v27 = SetupTextParams(v26 + 8);
                            v28 = v27;
                            v27->mX = 0x80;
                            v27->mY = v5 * 0x1e + 0x4e;
                            func_020537ac(v28->mString + 1, v1->mUnk_2c->mUnk_08[v5].mUnk_04[GetLanguage()]);
                            v2->mUnk_3c[v5] = CreateTextFromTable(v26 + 8, &data_020d3594);
                        } else {
                            PlaySoundEffect(0x15);
                            SetupTextParams(8);
                            v2->mUnk_3c[v5] = CreateTextFromTable(8, &data_020d3594);
                        }
                    }
                    v29 = v2->mUnk_1c - v2->mUnk_28[v5];
                    if (v29 <= 9) {
                        v33 = v2->mUnk_50[v5];
                        v33->mScaleX = v33->mScaleX + 0x200;
                        v34 = v2->mUnk_50[v5];
                        v34->mScaleY = v34->mScaleX;
                    } else if (v29 <= 0xb) {
                        v30 = v2->mUnk_50[v5];
                        v30->mScaleX = v30->mScaleX - 0x100;
                        v31 = v2->mUnk_50[v5];
                        v31->mScaleY = v31->mScaleX;
                    } else {
                        (v2->mUnk_50[v5])->mScaleY = 0x1000;
                        v32 = v2->mUnk_50[v5];
                        v32->mScaleX = v32->mScaleY;
                        if (v5 == v1->mUnk_2c->mUnk_00 - 1) {
                            v2->mUnk_1c = 0;
                            v2->mUnk_20 = 3;
                        }
                    }
                }
            }
            break;
        case 3:
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00; v5++) {
                if (IsPicturePressed(v2->mUnk_50[v5], 0) != 0) {
                    v2->mUnk_24 = v5;
                    FreePictureAnim(v2->mUnk_50[v5]);
                    SetPictureCell(v2->mUnk_50[v5], 5);
                    v2->mUnk_1c = 0;
                    v2->mUnk_20 = v2->mUnk_20 + 1;
                    if (v5 == v1->mUnk_2c->mUnk_00 - 1) {
                        PlaySoundEffect(3);
                    } else {
                        PlaySoundEffect(7);
                    }
                }
            }
            break;
        case 4:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c <= 4) {
                return;
            }
            for (v5 = v1->mUnk_2c->mUnk_00; v5 > 0; v5--) {
                v2->mUnk_28[v5] = v5 * 2 + 2;
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 5:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00 + 1; v5++) {
                v43 = v2->mUnk_28[v5];
                v44 = v2->mUnk_1c;
                if (v44 >= v43) {
                    if (v44 - v43 == 4) {
                        if (v5 != v4) {
                            DeleteText(SetupTextParams(9)->mPictureKind, v2->mUnk_3c[v5]);
                        } else {
                            DeleteText(SetupTextParams(8)->mPictureKind, v2->mUnk_3c[v5]);
                            data_020d34a8 = v2->mUnk_24;
                            PlaySoundEffect(0x16);
                        }
                    }
                    v45 = v2->mUnk_1c - v2->mUnk_28[v5];
                    if (v45 <= 2) {
                        v49 = v2->mUnk_50[v5];
                        v49->mScaleX = v49->mScaleX + 0x100;
                        v50 = v2->mUnk_50[v5];
                        v50->mScaleY = v50->mScaleX;
                    } else if (v45 <= 9) {
                        v46 = v2->mUnk_50[v5];
                        v46->mScaleX = v46->mScaleX - 0x200;
                        v47 = v2->mUnk_50[v5];
                        v47->mScaleY = v47->mScaleX;
                    } else {
                        (v2->mUnk_50[v5])->mScaleY = 0;
                        v48 = v2->mUnk_50[v5];
                        v48->mScaleX = v48->mScaleY;
                        if (v5 == v1->mUnk_2c->mUnk_00) {
                            v2->mUnk_1c = 0;
                            v2->mUnk_20 = 0x63;
                        }
                    }
                }
            }
            break;
        case 0x63:
            for (v5 = 0; v5 < 5; v5++) {
                FreePictureAndClearPointer(&v2->mUnk_50[v5]);
            }
            SetTextsVisible(3, 1);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            v2->mUnk_10 = 1;
            break;
    }
}
