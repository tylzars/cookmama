#include "main/code_02021b44.h"
#include "code_020015b0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201f1a4.h"
#include "main/code_02021928.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020d4510[104];

void func_02021b44(void) {
    struct Unk021139ac *v1;
    struct Unk020d3328 *v2;
    struct Unk02021928Z *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;
    s32 v20;

    v1 = func_0206e764();
    v2 = func_020197fc();
    v3 = GetCurrentTask();
    v4 = v3->mUnk_20;
    switch (v4) {
        case 0:
            v5 = v3->mUnk_1c;
            if (v5 == 0) {
                func_02038384(0);
                v3->mUnk_14 = func_02021ae8;
                StopMusic();
            } else if (v5 == 0x1b) {
                StopSound(-1);
            } else if (v5 == 0x1c) {
                PlaySoundEffect(0x11);
            }
            v3->mUnk_1c++;
            if (v3->mUnk_1c <= 0x1e) {
                return;
            }
            PlayMusic(8);
            SetMusicVolume(v3->mUnk_34);
            PauseMusic(1);
            v3->mUnk_1c = 0;
            v3->mUnk_20 = -1;
            SetPictureAnimsPaused(4, 1);
            break;
        case -1:
            v3->mUnk_24 = 0xf - v3->mUnk_1c;
            v3->mUnk_28 = v3->mUnk_1c;
            ClampS32(&v3->mUnk_24, 0, 0xf);
            ClampS32(&v3->mUnk_28, 0, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, v3->mUnk_24, v3->mUnk_28);
            v3->mUnk_1c += 2;
            if (v3->mUnk_24 != 0) {
                return;
            }
            if (v3->mUnk_28 != 0xf) {
                return;
            }
            SetSubPicturesHidden(1);
            func_02037b8c();
            v3->mUnk_1c = 0;
            v3->mUnk_20 = 1;
            break;
        case 1:
            func_020219f4();
            func_02021928(v3);
            v3->mUnk_20++;
            if (v2->mUnk_16 == 4) {
                if (v2->mUnk_30.mUnk_04 != 0) {
                    if (v2->mUnk_36 != 0) {
                        SetupTextParams(0x16);
                        CreateTextFromTable(0x16, GetFontFiles(2));
                    } else {
                        SetupTextParams(v2->mUnk_3c[v2->mUnk_38].mUnk_04 + 0x13);
                        CreateTextFromTable(v2->mUnk_3c[v2->mUnk_38].mUnk_04 + 0x13, GetFontFiles(2));
                    }
                } else {
                    SetupTextParams(0x12);
                    CreateTextFromTable(0x12, GetFontFiles(2));
                }
            } else {
                SetupTextParams(v2->mUnk_3c[v2->mUnk_38].mUnk_04 + 0xf);
                CreateTextFromTable(v2->mUnk_3c[v2->mUnk_38].mUnk_04 + 0xf, GetFontFiles(2));
            }
            PlaySoundEffect(0x14 - v2->mUnk_3c[v2->mUnk_38].mUnk_04);
            break;
        case 2:
            if (GetPictureAnimFrame(v3->mUnk_3c) < 0xa) {
                if (v2->mUnk_16 != 4) {
                    return;
                }
                if (v2->mUnk_30.mUnk_04 != 0) {
                    return;
                }
            }
            v3->mUnk_44 = CreatePicture(4, &data_020d44a8, -1, 2, 0);
            PlacePicture(v3->mUnk_44, 0x80, 0x60, 1);
            if (v2->mUnk_16 == 4) {
                if (v2->mUnk_30.mUnk_04 == 0) {
                    v3->mUnk_48 = CreatePicture(4, &data_020d44a8, v2->mUnk_3c[v2->mUnk_38].mUnk_04 != 0, -1, 1);
                } else {
                    switch (v2->mUnk_3c[v2->mUnk_38].mUnk_04) {
                        case 0:
                            v8 = *(s32 *) (func_0201955c(func_020194f4(v2->mUnk_3c[v2->mUnk_38].mUnk_00))) == 0 ? 3 : 4;
                            break;
                        case 1:
                            v8 = v2->mUnk_36 != 0 ? 1 : 5;
                            break;
                        case 2:
                            v8 = 6;
                            break;
                    }
                    v3->mUnk_48 = CreatePicture(4, &data_020d44a8, v8, -1, 1);
                }
            } else {
                v3->mUnk_48 = CreatePicture(4, &data_020d44a8, v2->mUnk_3c[v2->mUnk_38].mUnk_04, -1, 1);
            }
            PlacePicture(v3->mUnk_48, 0x80, 0x60, 1);
            v3->mUnk_48->mScaleY = 0;
            v3->mUnk_20 = 3;
            v6 = (reg_GXS_DB_DISPCNT & 0x1f00) >> 8;
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | ((v6 & ~4) << 8);
            reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
            v3->mUnk_38 = CreatePicture(4, data_020d4510, -1, 0, 0);
            PlacePicture(v3->mUnk_38, 0x80, 0x60, 0);
            break;
        case 3:
            v3->mUnk_1c++;
            v9 = v3->mUnk_1c;
            if (v9 <= 9) {
                v13 = v3->mUnk_48;
                v13->mScaleY += 0x200;
            } else if (v9 <= 0xb) {
                v10 = v3->mUnk_48;
                v10->mScaleY -= 0x100;
            } else {
                v3->mUnk_48->mScaleY = 0x1000;
                v11 = v3->mUnk_48;
                v11->mScaleX = v11->mScaleY;
                v3->mUnk_1c = 0;
                v3->mUnk_20 = 0x63;
                v12 = v3->mUnk_40;
                SetPictureAnim(v12, v12->mImageIndex + 3);
                PauseMusic(0);
            }
            if (IsPictureAnimFinished(v3->mUnk_38) == 0) {
                return;
            }
            SetPictureAnim(v3->mUnk_38, 1);
            break;
        case 4:
            v3->mUnk_1c++;
            if (v3->mUnk_1c >= 9) {
                v3->mUnk_1c = 0;
                v3->mUnk_20 = 0x63;
            }
            if (IsPictureAnimFinished(v3->mUnk_38) == 0) {
                return;
            }
            SetPictureAnim(v3->mUnk_38, 1);
            break;
        case 0x63:
            v3->mUnk_34 += 4;
            ClampS32(&v3->mUnk_34, 0, 0x7f);
            SetMusicVolume(v3->mUnk_34);
            if (v3->mUnk_1c == 8) {
                switch (v2->mUnk_3c[v2->mUnk_38].mUnk_04) {
                    case 0:
                        SetMusicTempoRatio(0x100);
                        break;
                    case 1:
                        SetMusicTempoRatio(0xc0);
                        break;
                    case 2:
                        SetMusicTempoRatio(0x80);
                        break;
                }
            }
            if (v3->mUnk_2c != 0) {
                v14 = v3->mUnk_48;
                v14->mY = v14->mY - 1;
                v15 = v3->mUnk_48;
                v15->mScaleY -= 0x40;
                v16 = v3->mUnk_48;
                if ((u32) v16->mScaleX < 0xf40 || (u32) v16->mScaleY < 0xf40) {
                    v3->mUnk_2c = v3->mUnk_2c == 0;
                    v3->mUnk_30++;
                }
            } else {
                v17 = v3->mUnk_48;
                v17->mY = v17->mY + 1;
                v18 = v3->mUnk_48;
                v18->mScaleY += 0x40;
                v19 = v3->mUnk_48;
                if ((u32) v19->mScaleX > 0x10c0 || (u32) v19->mScaleY > 0x10c0) {
                    v3->mUnk_2c = v3->mUnk_2c == 0;
                    v3->mUnk_30++;
                }
            }
            if (IsPictureAnimFinished(v3->mUnk_38) != 0) {
                SetPictureAnim(v3->mUnk_38, 1);
            }
            v3->mUnk_1c++;
            if (v3->mUnk_1c >= 0x12c) {
                v2->mUnk_1a = 3;
            }
            if (v1->mUnk_04 == 1 && v3->mUnk_1c >= 0x3c) {
                v2->mUnk_1a = 3;
            }
            if (v2->mUnk_1a != 3) {
                return;
            }
            SetMusicVolume(0x7f);
            v20 = v2->mUnk_16;
            if (v20 == 1 || v20 == 3) {
                if (v2->mUnk_38 != v2->mUnk_3a - 1) {
                    StopMusic();
                }
            } else {
                StopMusic();
            }
            PlaySoundEffect(2);
            v3->mUnk_20 = 0xc7;
            break;
    }
}
