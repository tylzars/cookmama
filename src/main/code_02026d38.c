#include "main/code_02026d38.h"
#include "code_020015b0.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02025e9c.h"
#include "main/code_0202692c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "registers.h"

u8 data_020d4d48[208];
u8 data_020d4e18[208];

void func_02026d38(void) {
    s32 v3;
    s32 v7;
    s32 v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    s32 v17;
    struct Unk02026d38V *v1;

    v1 = GetCurrentTask();
    switch (v1->mUnk_20) {
        case 0:
            v1->mUnk_2c[0] = CreatePicture(1, &data_020d4c78, -1, 1, 0);
            PlacePicture(v1->mUnk_2c[0], 0x80, 0x60, 0x3a);
            SetPictureAnimSpeed(v1->mUnk_2c[0], 0);
            v1->mUnk_2c[1] = CreatePicture(1, &data_020d4c78, -1, 2, 0);
            PlacePicture(v1->mUnk_2c[1], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(v1->mUnk_2c[1], 0);
            v1->mUnk_2c[2] = CreatePicture(1, &data_020d4c78, -1, 3, 0);
            PlacePicture(v1->mUnk_2c[2], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(v1->mUnk_2c[2], 0);
            SetPictureAlpha(v1->mUnk_2c[2], 0);
            v1->mUnk_2c[3] = CreatePicture(1, &data_020d4c78, -1, 4, 0);
            PlacePicture(v1->mUnk_2c[3], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(v1->mUnk_2c[3], 0);
            SetPictureAlpha(v1->mUnk_2c[3], 0);
            v1->mUnk_2c[4] = CreatePicture(1, &data_020d4c78, -1, 5, 0);
            PlacePicture(v1->mUnk_2c[4], 0x80, (s16) (0x60 - data_020d4c64), 0x3c);
            SetPictureAnimSpeed(v1->mUnk_2c[4], 0);
            v1->mUnk_2c[5] = CreatePicture(1, &data_020d4c78, -1, 6, 0);
            PlacePicture(v1->mUnk_2c[5], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(v1->mUnk_2c[5], 0);
            v1->mUnk_2c[6] = CreatePicture(1, &data_020d4c78, -1, 7, 0);
            PlacePicture(v1->mUnk_2c[6], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(v1->mUnk_2c[6], 0);
            for (v3 = 0; v3 < 4; v3++) {
                v7 = v3 + 7;
                v1->mUnk_2c[v7] = CreatePicture(1, data_020d4d48, -1, v3, 0);
                if (v3 < 2) {
                    PlacePicture(v1->mUnk_2c[v7], (s16) (v3 * 0x18 + 0x1a), 0x64, 0xa);
                } else {
                    PlacePicture(v1->mUnk_2c[v7], (s16) ((v3 - 2) * 0x18 + 0xce), 0x64, 0xa);
                }
                RandomizePictureAnimTime(v1->mUnk_2c[v7]);
            }
            v1->mUnk_2c[15] = CreatePicture(4, data_020d4e18, -1, 0, 8);
            PlacePicture(v1->mUnk_2c[15], 0x80, 0x6c, 3);
            SetPictureAnimSpeed(v1->mUnk_2c[15], 0);
            SetPictureAlpha(v1->mUnk_2c[15], 0);
            v1->mUnk_2c[16] = CreatePicture(4, data_020d4e18, -1, 1, 8);
            PlacePicture(v1->mUnk_2c[16], 0x80, 0x60, 2);
            SetPictureAnimSpeed(v1->mUnk_2c[16], 0);
            SetPictureAlpha(v1->mUnk_2c[16], 0xa);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (data_020d4c70 != 2) {
                return;
            }
            SetPictureAnimSpeed(v1->mUnk_2c[0], 0x1000);
            SetPictureAnimSpeed(v1->mUnk_2c[1], 0x1000);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(v1->mUnk_2c[1]) != 1) {
                return;
            }
            PlaySoundEffect(0x38);
            SetPictureAlpha(v1->mUnk_2c[2], 0x1f);
            SetPictureAnimSpeed(v1->mUnk_2c[2], 0x1000);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 3:
            if (IsPictureAnimFinished(v1->mUnk_2c[2]) != 1) {
                return;
            }
            SetPictureAlpha(v1->mUnk_2c[2], 0);
            data_020d4c70 = 3;
            SetPictureAlpha(v1->mUnk_2c[3], 0x1f);
            SetPictureAnimSpeed(v1->mUnk_2c[3], 0x1000);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 4:
            PlacePicture(v1->mUnk_2c[1], 0x80, (s16) (0x85 - data_020d4c64), 0x3c);
            PlacePicture(v1->mUnk_2c[3], 0x80, (s16) (0x85 - data_020d4c64), 0x3c);
            PlacePicture(v1->mUnk_2c[4], 0x80, (s16) (0x61 - data_020d4c64), 0x3c);
            for (v3 = 0; v3 < 4; v3++) {
                v1->mUnk_2c[v3 + 7]->mY = 0x89 - data_020d4c64;
            }
            if (data_020d4c70 != 5) {
                return;
            }
            PlacePicture(v1->mUnk_2c[1], 0x80, (s16) (0x84 - data_020d4c64), 0x3c);
            PlacePicture(v1->mUnk_2c[3], 0x80, (s16) (0x84 - data_020d4c64), 0x3c);
            PlacePicture(v1->mUnk_2c[4], 0x80, (s16) (0x60 - data_020d4c64), 0x3c);
            for (v3 = 0; v3 < 4; v3++) {
                v1->mUnk_2c[v3 + 7]->mY = 0x88 - data_020d4c64;
            }
            data_020d4c70 = 6;
            SetPictureAnimSpeed(v1->mUnk_2c[4], 0x1000);
            SetPictureAnimSpeed(v1->mUnk_2c[5], 0x1000);
            SetPictureAnimSpeed(v1->mUnk_2c[6], 0x1000);
            PlaySoundEffect(0x2e);
            SetPictureAnimSpeed(v1->mUnk_2c[16], 0x1000);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 5:
            if (GetPictureAnimFrame(v1->mUnk_2c[16]) != 4) {
                return;
            }
            v12 = v1->mUnk_28;
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 8, v12, 0xf - v12);
            SetPictureAnimSpeed(v1->mUnk_2c[15], 0x1000);
            SetPictureAlpha(v1->mUnk_2c[15], 0x1f);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 6:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v13 = v1->mUnk_1c;
            if (v13 % 6 != 0) {
                return;
            }
            v1->mUnk_28 = v1->mUnk_28 + 1;
            v1->mUnk_28 = v1->mUnk_28 + 1;
            v14 = v1->mUnk_28;
            if (v14 < 0x10) {
                G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 0xc, v14, 0xf - v14);
                return;
            }
            v1->mUnk_2c[15]->mFlags = 0;
            FreePictureAnim(v1->mUnk_2c[15]);
            v15 = v1->mUnk_2c[15];
            SetPictureAnim(v15, v15->mImageIndex);
            data_020d4c70 = 7;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 7:
            for (v3 = 0; v3 < 4; v3++) {
                if (IsPicturePressed(v1->mUnk_2c[v3 + 7], 0) != 0) {
                    PlaySoundEffect(0x73);
                }
            }
            v17 = data_020d4c70;
            if (v17 != 9 && v17 != 1) {
                return;
            }
            StopSound(0x2e);
            for (v3 = 0; v3 < 0x14; v3++) {
                FreePictureAndClearPointer(&v1->mUnk_2c[v3]);
            }
            v1->mUnk_20 = 0x63;
            break;
        case 0x63:
            v1->mUnk_10 = 1;
            break;
    }
}
