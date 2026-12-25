#include "main/code_020222d8.h"
#include "code_020015b0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_020d471c[6];

void func_020228b4(void) {
    struct Unk020228b4Y *v1;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    s32 v8;
    struct Unk0210bc6c *v9;

    v1 = GetCurrentTask();
    switch (v1->mUnk_20) {
        case 0:
            v1->mUnk_30 = CreatePicture(1, data_020d471c, -1, 0xc, 2);
            PlacePicture(v1->mUnk_30, v1->mUnk_28, v1->mUnk_2a, 0x29);
            SetPictureAlpha(v1->mUnk_30, 0x19);
            v1->mUnk_34 = CreatePicture(1, data_020d471c, 0x4a, -1, 2);
            PlacePicture(v1->mUnk_34, v1->mUnk_28, v1->mUnk_2a, 0x2a);
            v1->mUnk_34->mAngle = v1->mUnk_30->mAngle + 0xffffe002;
            SetPictureAlpha(v1->mUnk_34, 0);
            v1->mUnk_38 = CreatePicture(1, data_020d471c, 0x49, -1, 2);
            PlacePicture(v1->mUnk_38, v1->mUnk_28, v1->mUnk_2a, 0x2b);
            v1->mUnk_38->mAngle = v1->mUnk_34->mAngle + 0xffffe002;
            SetPictureAlpha(v1->mUnk_38, 0);
            if (func_020197fc()->mUnk_16 == 1 && func_0202262c(data_020d45a4) == 2) {
                SetPictureColor(v1->mUnk_30, 0x1a, 0x1b, 0x1e);
                SetPictureColor(v1->mUnk_34, 0x18, 0x19, 0x1c);
                SetPictureColor(v1->mUnk_38, 0x18, 0x19, 0x1c);
            }
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v3 = v1->mUnk_1c;
            if (v3 % 6 == 0) {
                v4 = v1->mUnk_30;
                v4->mAngle = v4->mAngle + 0x1ffe;
                v1->mUnk_34->mAngle = v1->mUnk_30->mAngle + 0xffffe002;
                v1->mUnk_38->mAngle = v1->mUnk_34->mAngle + 0xffffe002;
            }
            if (IsPictureAnimFinished(v1->mUnk_30) != 1) {
                return;
            }
            FreePictureAnim(v1->mUnk_30);
            SetPictureCell(v1->mUnk_30, 0x4b);
            SetPictureAlpha(v1->mUnk_34, 0x13);
            SetPictureAlpha(v1->mUnk_38, 0xd);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v5 = v1->mUnk_1c;
            if (v5 % 6 == 0) {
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
            if (v8 % 6 == 0) {
                v9 = v1->mUnk_30;
                v9->mAngle = v9->mAngle + 0x1ffe;
                v1->mUnk_34->mAngle = v1->mUnk_30->mAngle + 0xffffe002;
                v1->mUnk_38->mAngle = v1->mUnk_34->mAngle + 0xffffe002;
            }
            if (v1->mUnk_24 == data_020d45a4 && data_020d4590 != 3) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((struct Unk0210bc6c **) (&v1->mUnk_30));
            FreePictureAndClearPointer((struct Unk0210bc6c **) (&v1->mUnk_34));
            FreePictureAndClearPointer((struct Unk0210bc6c **) (&v1->mUnk_38));
            v1->mUnk_10 = 1;
            break;
    }
}

s32 func_020227c4(s32 a0, s32 a1) {
    s32 v1;
    struct Unk020d3328 *v2;
    struct Unk020227c4X *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = 3;
    v2 = func_020197fc();
    v3 = (struct Unk020227c4X *) GetSaveData();
    if (a0 == 0) {
        v4 = v2->mUnk_16;
        if ((u16) (s16) (v4 - 1) <= 1) {
            v6 = v3->mUnk_0c[a1].mUnk_01;
            if (v6 == 0x64) {
                v1 = 0;
            } else if (v6 >= 0x50) {
                v1 = 1;
            } else if (v6 >= 0x3c) {
                v1 = 2;
            } else if (v6 < 0 && v3->mUnk_0c[a1].mUnk_00 > 0xf) {
                v1 = 4;
            }
        } else if (v4 == 3) {
            v5 = v3->mUnk_0c[a1].mUnk_01;
            if (v5 == 0x64) {
                v1 = 0;
            } else if (v5 >= 0x50) {
                v1 = 1;
            } else if (v5 >= 0x3c) {
                v1 = 2;
            }
        }
    } else {
        v7 = func_02019290();
        if (v7 == 0x64) {
            v1 = 0;
        } else if (v7 >= 0x50) {
            v1 = 1;
        } else if (v7 >= 0x3c) {
            v1 = 2;
        }
    }
    return v1;
}

void func_0202274c(struct Unk0202274c *a0, s32 a1) {
    s32 v1;
    struct Unk020a7358 *v2;
    s32 v3;
    s32 v4;

    v2 = func_02019758(a1);
    v1 = a0->mUnk_00.mUnk_04;
    func_020537dc((void *) (v1 + (func_020537a0((char *) v1) - 9)), v2->mUnk_00, 3);
    v3 = a0->mUnk_00.mUnk_08;
    func_020537dc((void *) (v3 + (func_020537a0((char *) v3) - 9)), v2->mUnk_00, 3);
    v4 = a0->mUnk_00.mUnk_0c;
    func_020537dc((void *) (v4 + (func_020537a0((char *) v4) - 9)), v2->mUnk_00, 3);
}

s32 func_020226d0(struct PictureFileNames *a0, s32 a1) {
    char *v1;
    struct Unk020a7358 *v2;
    char *v3;
    char *v4;

    v2 = func_02019758(a1);
    v1 = a0->mSource.mNcbrName;
    func_020537dc(v1 + (func_020537a0(v1) - 9), v2->mUnk_00, 3);
    v3 = a0->mSource.mPaletteName;
    func_020537dc(v3 + (func_020537a0(v3) - 9), v2->mUnk_00, 3);
    v4 = a0->mSource.mCellsName;
    func_020537dc(v4 + (func_020537a0(v4) - 9), v2->mUnk_00, 3);
    return 1;
}

s32 func_0202262c(s32 a0) {
    s32 v4;
    s32 v1;
    struct Unk020a7358 *v2;
    struct Unk02019480Y *v3;
    s32 v5;
    struct Unk0202262cW *v6;
    s32 v8;
    s32 v7;

    v1 = 0;
    v2 = func_02019758(a0);
    v3 = (struct Unk02019480Y *) GetSaveData();
    for (v4 = 0; v2->mUnk_18[v4] != 0; v4++) {
        v5 = v2->mUnk_18[v4];
        if (v5 > 0x128) {
            v1 = 1;
            v6 = func_02019598(v5 - 0x129);
            v7 = v6->mUnk_00;
            for (v8 = 0; v8 < v7; v8++, v6++) {
                if (v3->mUnk_0c[v6->mUnk_08].mUnk_00 == 0) {
                    return 2;
                }
            }
        }
    }
    return v1;
}

void func_020225ac(void) {
    struct Unk020225acZ *v1;
    struct Unk020d3328 *v2;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    if (func_0206e37c(1) != 8) {
        return;
    }
    if (v2->mUnk_1a != 1) {
        return;
    }
    if (IsIntroPlaying() != 0) {
        return;
    }
    v1->mUnk_2c = func_02038374();
    func_02038384(0);
    SetTasksPaused(1);
    v1->mUnk_20 = 0;
    v1->mUnk_00 = func_020222d8;
}

void func_020222d8(void) {
    struct Unk020222d8Z *v1;

    func_0206e764();
    func_020197fc();
    v1 = GetCurrentTask();
    switch (v1->mUnk_20) {
        case 0:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c == 0) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = -1;
            SetPictureAnimsPaused(4, 1);
            SetPictureAnimsPaused(1, 1);
            SetPicturesHiddenByFlags(0x8000, 1);
            break;
        case -1:
            v1->mUnk_24 = 0xf - v1->mUnk_1c;
            ClampS32(&v1->mUnk_24, 1, 0xf);
            v1->mUnk_28 = v1->mUnk_1c;
            ClampS32(&v1->mUnk_28, 0, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, v1->mUnk_24, v1->mUnk_28);
            v1->mUnk_1c = v1->mUnk_1c + 2;
            if (v1->mUnk_24 != 1) {
                return;
            }
            if (v1->mUnk_28 != 0xf) {
                return;
            }
            SetSubPicturesHidden(1);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 1;
            func_02019a14();
            v1->mUnk_30 = CreatePicture(4, func_020383b0(), 4, -1, 0x800);
            PlacePicture(v1->mUnk_30, 0x80, 0x60, 1);
            SetMasterVolume(0);
            break;
        case 1:
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (func_0206e37c(1) != 8) {
                return;
            }
            v1->mUnk_20 = v1->mUnk_20 + 1;
            v1->mUnk_1c = 0;
            func_020199d0();
            SetSubPicturesHidden(0);
            FreePictureAndClearPointer((&v1->mUnk_30));
            break;
        case 3:
            v1->mUnk_24 = v1->mUnk_1c;
            ClampS32(&v1->mUnk_24, 0, 0xf);
            v1->mUnk_28 = 0xf - v1->mUnk_1c;
            ClampS32(&v1->mUnk_28, 1, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, v1->mUnk_24, v1->mUnk_28);
            v1->mUnk_1c = v1->mUnk_1c + 2;
            if (v1->mUnk_24 != 0xf) {
                return;
            }
            if (v1->mUnk_28 != 1) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 4:
            if (v1->mUnk_2c != 0) {
                func_02038384(1);
            }
            SetPictureAnimsPaused(4, 0);
            SetPictureAnimsPaused(1, 0);
            SetPicturesHiddenByFlags(0x8000, 0);
            SetMasterVolume(0x7f);
            v1->mUnk_00 = func_020225ac;
            SetTasksPaused(0);
            break;
        case 0x63:
            break;
    }
}
