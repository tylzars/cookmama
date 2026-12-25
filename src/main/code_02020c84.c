#include "main/code_02020c84.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0201e4c8.h"
#include "main/code_02020884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 data_020ae218[3] = {7, 0xc, 0x12};
u8 data_020ae408[36] = "data/tonaki/bg/MG_bg54_a00b.NCLR";
s32 data_020d4360;
s32 data_020d4364;
s32 data_020d4368;
void (*data_020d436c)();
struct PictureFiles data_020d4370;
u8 data_020d43d8[104];
u8 data_020d4440[104];

void func_02021890(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    data_020d436c = 0;
    func_020217c0();
    func_02021744();
    func_020216cc();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_02021540, 0x10);
    v1->mUnk_00 = func_0202185c;
    v1->mUnk_14 = func_0202181c;
    SetDisplaysOn(1);
}

void func_0202185c(void) {
    struct Unk02008cf8B *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_020d436c;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = FadeOutToNextScene;
    }
}

void func_0202181c(void) {
    s32 v2;
    struct PictureFiles *v1;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    v1 = &data_020d4370;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

s32 func_020217c0(void) {
    s32 v1;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 4, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02021744(void) {
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg54_a00b.NCGR", 0, "data/tonaki/bg/MG_bg54_a00b.NSCR"}, 0, 1, 4},
    };

    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, data_020ae408);
    func_02038554();
}

void func_020216cc(void) {
    s32 v5;
    struct PictureFileNames b0[3] = {
        {{0, 0, "data/is/game/obj/MG041_sp00.NCBR", "data/is/game/obj/MG041_sp00.NCER",
          "data/is/game/obj/MG041_sp00.NANR", "data/is/game/obj/MG041_sp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG041_sp10.NCBR", "data/is/game/obj/MG041_sp10.NCER", 0,
          "data/is/game/obj/MG041_sp10.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_020383bc(0);
    for (v5 = 0; v5 < 3; v5++) {
        LoadPictureFiles(&b0[v5], &(&data_020d4370)[v5]);
    }
    LoadFontPalette(3);
}

void func_02021540(void) {
    struct TitleMenuWork *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    func_0206e764();
    v1 = GetCurrentTask();
    func_020197fc();
    v2 = v1->mState;
    switch (v2) {
        case 0:
            func_0202153c(v1);
            func_02019b4c(data_020d4440);
            func_020214a4();
            AddTask(func_02038288, 0x15);
            func_02038394(0x438);
            v1->mState = v1->mState + 1;
            break;
        case 1:
            if (IsIntroPlaying() != 0) {
                return;
            }
            func_02038384(1);
            v1->mState = v1->mState + 1;
            break;
        case 2:
            if (data_020d4364 != 0 && func_02038374() != 2) {
                return;
            }
            func_02038384(0);
            v1->mState = v1->mState + 1;
            break;
        case 3:
            func_02038384(0);
            v3 = data_020d4360;
            v4 = data_020d4368;
            v5 = 0;
            v6 = v3 * 0x64 / v4;
            if (v6 < 0x32) {
                v5 = 2;
            } else if (v6 < 0x50) {
                v5 = 1;
            } else if (v3 != v4) {
                v5 = 1;
            }
            func_02019818(v5);
            v1->mState = v1->mState + 1;
            break;
        case 4:
            if (func_02019808() == 3) {
                data_020d436c = func_02019c34;
                v1->mState = 0x63;
            }
            break;
    }
}

void func_0202153c(void) {}

void func_020214a4(void) {
    s32 v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Task *v4;

    v2 = func_020197fc();
    data_020d4360 = 0;
    v3 = data_020ae218[v2->mUnk_14];
    data_020d4364 = v3;
    data_020d4368 = v3;
    for (v1 = 0; v1 < data_020d4364; v1++) {
        v4 = AddTask(func_02020db0, 0x10);
        v4->mUnk_24 = v1;
        v4->mUnk_28 = data_020d4364;
    }
    AddTask(func_02021280, 0x10);
}

void func_02021280(void) {
    struct Unk0211399c *v1;
    struct Unk02021280X *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0206e770();
    v2 = GetCurrentTask();
    v3 = v2->mUnk_20;
    switch (v3) {
        case 0:
            v2->mUnk_54 = CreatePicture(1, data_020d43d8, 0xc, -1, 2);
            PlacePicture(v2->mUnk_54, 0x80, 0x68, 9);
            v2->mUnk_58 = CreatePicture(1, data_020d43d8, 0xd, -1, 0);
            PlacePicture(v2->mUnk_58, 0x80, 0x68, 9);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            if (v2->mUnk_2c != 0) {
                v2->mUnk_30 = v2->mUnk_30 + 1;
                v4 = v2->mUnk_30;
                v2->mUnk_30 = v4 + 1;
                if (v4 > 0x20) {
                    v2->mUnk_30 = 0x20;
                    v2->mUnk_2c = 0;
                } else {
                    v2->mUnk_48 = v2->mUnk_30 * 0xb6;
                }
            } else {
                v2->mUnk_30 = v2->mUnk_30 - 1;
                v5 = v2->mUnk_30;
                v2->mUnk_30 = v5 - 1;
                if (v5 < -0x20) {
                    v2->mUnk_30 = -0x20;
                    v2->mUnk_2c = 1;
                } else {
                    v2->mUnk_48 = v2->mUnk_30 * 0xb6;
                }
            }
            v2->mUnk_54->mAngle = v2->mUnk_48;
            if (v2->mUnk_3c != 0) {
                v2->mUnk_40 = v2->mUnk_40 + 1;
                if (v2->mUnk_40 > 0x1f) {
                    v2->mUnk_40 = 0x1f;
                    v2->mUnk_3c = 0;
                }
            } else {
                v2->mUnk_40 = v2->mUnk_40 - 1;
                if (v2->mUnk_40 < 0) {
                    v2->mUnk_40 = 0;
                    v2->mUnk_3c = 1;
                }
            }
            if (v1->mUnk_04 == 1 && v2->mUnk_34 == 0) {
                v2->mUnk_1c = 0x1f;
                v2->mUnk_34 = 1;
            }
            if (v2->mUnk_34 != 0) {
                v2->mUnk_1c = v2->mUnk_1c - 1;
                if (v2->mUnk_1c <= 0) {
                    v2->mUnk_20 = v2->mUnk_20 + 1;
                }
                SetPictureAlpha(v2->mUnk_54, v2->mUnk_1c);
                SetPictureAlpha(v2->mUnk_58, v2->mUnk_1c);
                return;
            }
            SetPictureAlpha(v2->mUnk_58, v2->mUnk_40);
            break;
    }
}

void func_02020db0(void) {
    struct Unk021139dc *v4;
    u16 v5;
    s32 v6;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    u16 v15;
    s32 v16;
    s32 v18;
    s32 v19;
    struct Unk0211399c *v1;
    struct Unk02020d60 *v2;

    v1 = func_0206e770();
    func_020197fc();
    v2 = GetCurrentTask();
    switch (v2->mUnk_20) {
        case 0:
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            v5 = (u32) ((v4->mUnk_00 >> 0x10) * 0x64) >> 0x10;
            v6 = v5 % 2 != 0 ? 3 : 8;
            v2->mUnk_48 = CreatePicture(1, data_020d43d8, (u16) v6, -1, 0);
            PlacePicture(v2->mUnk_48, (s16) func_02020d60(v2), 0x60, 0xa);
            v2->mUnk_44 = CreatePicture(1, data_020d43d8, v2->mUnk_48->mImageIndex + 1, -1, 0x82);
            PlacePicture(v2->mUnk_44, (s16) func_02020d60(v2), 0x60, 0xa);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            if (IsIntroPlaying() == 0) {
                v2->mUnk_20 = 3;
            }
            break;
        case 2:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v2->mUnk_44->mY += v2->mUnk_1c;
            if (v2->mUnk_44->mY < 0x6a) {
                return;
            }
            v2->mUnk_20 = 0x63;
            v2->mUnk_1c = 0;
            data_020d4364 = data_020d4364 - 1;
            break;
        case 3:
            if (IsPicturePressed(v2->mUnk_44, 0) != 0) {
                v2->mUnk_2c = v2->mUnk_44->mX;
                v2->mUnk_30 = v2->mUnk_44->mY;
                v2->mUnk_34 = v1->mUnk_00;
                v2->mUnk_38 = v1->mUnk_02;
                v2->mUnk_3c = 0;
                v2->mUnk_20 = v2->mUnk_20 + 1;
                return;
            }
            if (func_02038374() == 2) {
                v2->mUnk_20 = 0x63;
            }
            break;
        case 4:
            if (func_02038374() != 1) {
                v2->mUnk_20 = 0x63;
                return;
            }
            if (v1->mUnk_04 == 1) {
                v8 = v1->mUnk_00;
                v9 = v8 - v2->mUnk_34;
                if (v9 < 0) {
                    v9 = -v9;
                }
                if (v9 >= 0x14) {
                    return;
                }
                v10 = v1->mUnk_02;
                v11 = v10 - v2->mUnk_38;
                if (v11 < 0) {
                    v11 = -v11;
                }
                if (v11 >= 0x14) {
                    return;
                }
                v12 = v2->mUnk_44->mAngle;
                v13 = (u16) (FX_Atan2Idx(v10 - v2->mUnk_30, v8 - v2->mUnk_2c) - 0x4000);
                if (v1->mUnk_02 - v2->mUnk_38 > 0xe) {
                    v2->mUnk_40 = v2->mUnk_40 + 1;
                }
                if (v13 <= 0x4000 || v13 >= 0xc000) {
                    v14 = v2->mUnk_44;
                    v15 = v14->mAngle;
                    v16 = v15 - v13;
                    if ((v16 < 0 ? -v16 : v16) > 0x800) {
                        if ((v16 < 0 ? -v16 : v16) > 0x8000) {
                            if (v15 < v13) {
                                v18 = 0x10000 - v13;
                                v19 = v18 + v15;
                                if (v19 > 0x1000) {
                                    v14->mAngle = 0x10000 - (v19 - 0x1000);
                                } else {
                                    v14->mAngle = 0x10000 - v18;
                                }
                            } else {
                                v14->mAngle = v13;
                            }
                        } else if (v15 > v13) {
                            v2->mUnk_44->mAngle -= 0x800;
                        } else {
                            v2->mUnk_44->mAngle += 0x800;
                        }
                    } else {
                        if ((v16 < 0 ? -v16 : v16) > 0x400) {
                            v14->mAngle = v13;
                        }
                    }
                }
                if (v2->mUnk_44->mAngle != v12 || v2->mUnk_40 != 0) {
                    v2->mUnk_1c = v2->mUnk_1c + 1;
                    if (v2->mUnk_1c > 0xa) {
                        PlaySoundEffect(0x73);
                        v2->mUnk_1c = 0;
                    }
                    v2->mUnk_3c = v2->mUnk_3c + 1;
                    if (v2->mUnk_3c > 0x3c || (v2->mUnk_40 == 1 && v2->mUnk_3c > 0x28)) {
                        v2->mUnk_20 = 2;
                        v2->mUnk_4c = CreatePicture(1, &data_020d4370, -1, 0, 0x40);
                        PlacePicture(v2->mUnk_4c, v2->mUnk_44->mX, 0x60, 0xa);
                        PlaySoundEffect(0x74);
                        data_020d4360 = data_020d4360 + 1;
                    } else if (v2->mUnk_40 > 2) {
                        v2->mUnk_20 = 2;
                        v2->mUnk_48->mImageIndex += 2;
                        v2->mUnk_44->mImageIndex += 2;
                        v2->mUnk_4c = CreatePicture(1, &data_020d4370, -1, 1, 0x40);
                        PlacePicture(v2->mUnk_4c, v2->mUnk_44->mX, 0x60, 0xa);
                        PlaySoundEffect(0x24);
                    }
                }
                v2->mUnk_34 = v1->mUnk_00;
                v2->mUnk_38 = v1->mUnk_02;
                return;
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 3;
            v2->mUnk_44->mAngle = 0;
            break;
    }
}

s32 func_02020d60(struct Unk02020d60 *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_28;
    v2 = 0xdc / v1;
    v3 = 0x80 - v1 / 2 * v2;
    if (v1 % 2 == 0) {
        v3 += v2 / 2;
    }
    return v3 + a0->mUnk_24 * v2;
}

void func_02020c84(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    gPourPotRunning = TRUE;
    gPourPotNextScene = 0;
    gPourPotRemaining = 0x2710;
    gPourPotScore = 0;
    gPourMidPieceCount = 0;
    PourPotInitDisplay();
    PourPotLoadBg();
    PourPotLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(AdvancePourPot, 0x10);
    v1->mUnk_00 = PourPotUpdate;
    v1->mUnk_14 = PourPotExit;
    SetDisplaysOn(1);
}
