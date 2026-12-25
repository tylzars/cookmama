#include "main/code_0202f8e4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_0201662c.h"
#include "main/code_020166bc.h"
#include "main/code_020166d8.h"
#include "main/code_02018074.h"
#include "main/code_02018088.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d068.h"
#include "main/code_02027b44.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

const MBGameRegistry gDownloadRegistry = {
    "data/is/dl/Child_0.srl",
    L"Cooking Mama",
    L"Cooking Mama Demo Recipe",
    (const u8 *) "data/is/dl/game_icon.nbfc",
    (const u8 *) "data/is/dl/game_icon.nbfp",
    0x218,
    5,
};
u8 gInfoU01Oj02NclrName[36] = "data/is/menu/obj/info_U01_oj02.NCLR";
u8 gInfoU02Oj00NclrName[36] = "data/is/menu/obj/info_U02_oj00.NCLR";
s32 gInfoPagesAdvance;
void (*gInfoPagesNextScene)();
struct PictureFiles gInfoPagesPictures;
struct PictureFiles data_0210af28[2];
struct PictureFiles data_0210aff8;
struct PictureFiles data_0210b060;
struct PictureFiles data_0210b0c8[2];
s16 gDownloadState;
s32 data_0210b19c;

s16 *ResetDownloadState(void) {
    gDownloadState = 0;
    return &gDownloadState;
}

void UpdateDownloadHost(void) {
    s32 v1;
    s32 v2;

    v1 = GetWirelessState();
    switch (v1) {
        case 0:
            if (StartDownloadWireless(TRUE) == 1) {
                return;
            }
            gDownloadState = 1;
            data_0210b19c = 0;
            break;
        case 1:
            if (StartMultiBootParent((u8 *) &gDownloadRegistry) != 0) {
                return;
            }
            StartMultiBootDownloads();
            break;
        case 9:
            gDownloadState = 2;
            v2 = GetMultiBootChildMask(4);
            if (v2 == 0) {
                return;
            }
            BootMultiBootChild(GetLowestSetBit(v2), FALSE);
            break;
    }
}

void StopDownloadHost(void) {
    gDownloadState = 3;
    SetWirelessState(0);
    StopDownloadWireless();
}

s32 GetDownloadState(void) {
    return gDownloadState;
}

void UpdateLinkLevelIcon(void) {
    struct Unk02030368Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            if (gDownloadState == 0) {
                return;
            }
            v1->mUnk_30 = CreatePicture(4, GetLevelIconFiles(), 0, -1, 0);
            PlacePicture(v1->mUnk_30, 0xf6, 0xb6, 0);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if ((u16) GetWirelessState() != 0) {
                SetPictureAlpha(v1->mUnk_30, 0x1f);
                if (GetWirelessLinkLevel() < 4u) {
                    SetPictureCell(v1->mUnk_30, GetWirelessLinkLevel());
                }
            } else {
                SetPictureAlpha(v1->mUnk_30, 0);
            }
            if (gDownloadState == 3) {
                v1->mUnk_20 = v1->mUnk_20 + 1;
            }
            break;
        case 2:
            FreePictureAndClearPointer((&v1->mUnk_30));
            v1->mUnk_10 = 1;
            break;
    }
}

void InitInfoPages(void) {
    struct Unk02008cf8B *v1;

    GetSingleStep(0);
    GetSaveData();
    v1 = GetCurrentTask();
    GetCooking();
    StopMusic();
    gInfoPagesNextScene = NULL;
    gInfoPagesAdvance = 0;
    InitInfoPagesDisplay();
    LoadInfoPagesBackgrounds();
    LoadInfoPagesSprites();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(UpdateInfoPagesSequence, 0x10);
    AddTask(ScrollInfoPagesBg, 0x10);
    v1->mUnk_00 = UpdateInfoPages;
    v1->mUnk_14 = ExitInfoPages;
    SetDisplaysOn(1);
}

void UpdateInfoPages(void) {
    struct Unk02008cf8B *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = gInfoPagesNextScene;
    if (v2 != NULL) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = FadeOutToNextScene;
    }
}

void ExitInfoPages(void) {
    s32 v2;
    struct PictureFiles *v1;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    v1 = &gInfoPagesPictures;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

s32 InitInfoPagesDisplay(void) {
    s32 v1;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 9, 0x28, 0xc, 7);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

s32 LoadInfoPagesBackgrounds(void) {
    struct BackgroundFileNames b0[2] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
    };

    LoadBackground(&b0[0], NULL);
    LoadBackground(&b0[1], NULL);
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    return 0x5000000;
}

void LoadInfoPagesSprites(void) {
    s32 v5;
    struct PictureFileNames b4[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/title/obj/cld_D00_oj00*.NCBR", "data/is/title/obj/cld_D00_oj000.NCER", 0,
          "data/is/title/obj/cld_D00_oj000.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj02.NCGR", 0, "data/is/menu/obj/info_U01_oj02.NCER",
          "data/is/menu/obj/info_U01_oj02.NANR"}},
        {{2, "data/is/menu/obj/info_U02_oj00.NCGR", 0, "data/is/menu/obj/info_U02_oj00.NCER",
          "data/is/menu/obj/info_U02_oj00.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (v5 = 0; v5 < 7; v5++) {
        LoadPictureFiles(&b4[v5], &(&gInfoPagesPictures)[v5]);
    }
    LoadPaletteRange(1, 2, 6, 3, gInfoU01Oj02NclrName);
    LoadPaletteRange(1, 2, 4, 1, gInfoU02Oj00NclrName);
    LoadFontPalette(3);
}

void ScrollInfoPagesBg(void) {
    struct StepSelectScrollWork *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mScrollFrames = v1->mScrollFrames + 1;
    v2 = -v1->mScrollFrames;
    *(volatile s32 *) 0x400101c = 0x1ff & (v2 / 4);
}

void UpdateInfoPagesSequence(void) {
    struct TouchPoint *v1;
    struct Unk0202fb94Z *v2;
    s32 v5;

    v1 = GetPressedTouch();
    v2 = GetCurrentTask();
    GetCooking();
    switch (v2->mState) {
        case 0:
            PlayMusic(0);
            SetMusicTempoRatio(0xe0);
            CreateInfoPagesSprites(v2);
            AddColumnSpriteTasks(0);
            v2->mState = -1;
            break;
        case -1:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(v2->mUnk_48, 0x1000);
            SetPictureAnimSpeed(v2->mUnk_50, 0x1000);
            v2->mStateFrames = 0;
            v2->mState = 1;
            break;
        case 1:
            v2->mStateFrames = v2->mStateFrames + 1;
            if (v2->mStateFrames >= 0x3c) {
                SetPictureAnimSpeed(v2->mUnk_2c, 0x1000);
                SetPictureAnimSpeed(v2->mUnk_30, 0x1000);
                PlaySoundEffect(5);
                v2->mState = v2->mState + 1;
            }
        case 2:
            if (IsPictureAnimFinished(v2->mUnk_2c) == 1) {
                v2->mStateFrames = 0;
                v2->mState = 0xa;
            }
            break;
        case 0xa:
            v2->mStateFrames = v2->mStateFrames + 1;
            if (v2->mStateFrames >= 0x78) {
                gInfoPagesAdvance = 1;
            }
            if (v1->mPressed == 1) {
                PlaySoundEffect(2);
                v2->mUnk_24 = 0x3e7;
                gInfoPagesAdvance = 1;
            }
            if (gInfoPagesAdvance != 1) {
                return;
            }
            RestartPictureAnim(3, v2->mUnk_2c);
            RestartPictureAnim(3, v2->mUnk_30);
            SetPictureAnimSpeed(v2->mUnk_2c, 0x1000);
            SetPictureAnimSpeed(v2->mUnk_30, 0x1000);
            v2->mStateFrames = 0;
            v2->mState = 0x4d;
            break;
        case 0x4d:
            if (GetPictureAnimFrame(v2->mUnk_2c) != 6) {
                return;
            }
            PlaySoundEffect(6);
            v2->mState = v2->mState + 1;
            if (v2->mUnk_24 <= 0x15) {
                return;
            }
            StopMusicEx(0x3c);
            break;
        case 0x4e:
            if (IsPictureAnimFinished(v2->mUnk_2c) != 1) {
                return;
            }
            v2->mStateFrames = v2->mStateFrames + 1;
            v5 = v2->mStateFrames;
            if (v5 <= 0x1e) {
                return;
            }
            if (v2->mUnk_24 < 0x15) {
                PlaySoundEffect(5);
                v2->mUnk_24 = v2->mUnk_24 + 1;
                v2->mUnk_34->mImageIndex = v2->mUnk_24;
                RestartPictureAnim(1, v2->mUnk_2c);
                RestartPictureAnim(1, v2->mUnk_30);
                gInfoPagesAdvance = 0;
                v2->mState = 2;
                return;
            }
            if (v5 > 0x3c) {
                v2->mState = 0x63;
                gInfoPagesNextScene = InitInfoMenuMode1;
            }
            break;
    }
}

void CreateInfoPagesSprites(struct Unk0202fb94Z *a0) {
    a0->mUnk_28 = CreatePicture(1, &gInfoPagesPictures, 4, -1, 0);
    PlacePicture(a0->mUnk_28, 0x80, 0x60, 0x1d);
    a0->mUnk_2c = CreatePicture(1, &gInfoPagesPictures, -1, 0, 0);
    PlacePicture(a0->mUnk_2c, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(a0->mUnk_2c, 0);
    a0->mUnk_30 = CreatePicture(1, &gInfoPagesPictures, -1, 1, 0);
    PlacePicture(a0->mUnk_30, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(a0->mUnk_30, 0);
    a0->mUnk_24 = 0;
    a0->mUnk_34 = CreatePicture(1, data_0210af28, a0->mUnk_24, -1, 0);
    PlacePicture(a0->mUnk_34, 0x80, 0x60, 0x28);
    a0->mUnk_48 = CreatePicture(4, &data_0210aff8, -1, 5, 0);
    PlacePicture(a0->mUnk_48, 0x80, 0x60, 2);
    a0->mUnk_4c = CreatePicture(4, &data_0210b060, -1, 1, 0);
    PlacePicture(a0->mUnk_4c, 0x40, 0x60, 0);
    a0->mUnk_50 = CreatePicture(4, &data_0210aff8, -1, 0, 0);
    PlacePicture(a0->mUnk_50, 0x80, 0x60, 3);
    SetPictureAnimSpeed(a0->mUnk_48, 0);
    SetPictureAnimSpeed(a0->mUnk_50, 0);
}

void AddColumnSpriteTasks(void) {
    s32 v1;
    struct Task *v2;

    v1 = 0;
    do {
        v2 = AddTask(UpdateColumnSprite, 0x10);
        v2->mUnk_24 = v1;
        v1++;
        v2->mUnk_28 = 0xa;
    } while (v1 < 0xa);
}

void UpdateColumnSprite(void) {
    struct ResultEffectWork *v1;
    s32 v2;
    u16 v3;
    struct RandomState *v4;
    u16 v5;
    struct RandomState *v6;
    struct RandomState *v7;

    v1 = GetCurrentTask();
    v2 = v1->mState;
    switch (v2) {
        case 0:
            v3 = v1->mCount * 0x1e;
            v4 = GetRandomState();
            v4->mValue = v4->mMultiplier * v4->mValue + v4->mIncrement;
            if (v3 == 0) {
                v5 = v4->mValue >> 0x10;
            } else {
                v5 = (u32) ((v4->mValue >> 0x10) * v3) >> 0x10;
            }
            v1->mTimer = v5;
            v6 = GetRandomState();
            v6->mValue = v6->mMultiplier * v6->mValue + v6->mIncrement;
            v1->mTimer = (u16) ((u32) ((v6->mValue >> 0x10) * 0xf0) >> 0x10);
            v1->mState = v1->mState + 1;
            break;
        case 1:
            v1->mTimer = v1->mTimer - 1;
            if (v1->mTimer >= 0) {
                return;
            }
            v1->mPictures[v1->mIndex] = CreatePicture(4, data_0210b0c8, -1, 0xb, 0);
            PlacePicture(v1->mPictures[v1->mIndex], (s16) GetColumnSpriteX(v1), 0x60, 1);
            RandomizePictureAnimTime(v1->mPictures[v1->mIndex]);
            v1->mState = v1->mState + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(v1->mPictures[v1->mIndex]) != 1) {
                return;
            }
            v7 = GetRandomState();
            v7->mValue = v7->mMultiplier * v7->mValue + v7->mIncrement;
            v1->mTimer = (u16) ((u32) ((v7->mValue >> 0x10) * 0xf0) >> 0x10);
            v1->mState = v1->mState + 1;
            break;
        case 3:
            v1->mTimer = v1->mTimer - 1;
            if (v1->mTimer >= 0) {
                return;
            }
            SetPictureAnim(v1->mPictures[v1->mIndex], 0xb);
            v1->mState = v1->mState - 1;
            break;
    }
}

s32 GetColumnSpriteX(struct ResultEffectWork *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mCount;
    v2 = 0x100 / v1;
    v3 = 0x80 - v1 / 2 * v2;
    if (v1 % 2 == 0) {
        v3 += v2 / 2;
    }
    return v3 + a0->mIndex * v2;
}
