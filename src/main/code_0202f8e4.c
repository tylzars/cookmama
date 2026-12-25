#include "main/code_0202f8e4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_0201662c.h"
#include "main/code_020166bc.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_020263d4.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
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
struct PictureFiles gInfoPagesCldAndFontFiles[2];
struct PictureFiles gInfoPagesU03Files;
struct PictureFiles gInfoPagesU01Files;
struct PictureFiles gInfoPagesU02AndFontFiles[2];
s16 gDownloadState;
s32 data_0210b19c;

s16 *ResetDownloadState(void) {
    gDownloadState = 0;
    return &gDownloadState;
}

void UpdateDownloadHost(void) {
    s32 state;
    s32 childMask;

    state = GetWirelessState();
    switch (state) {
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
            childMask = GetMultiBootChildMask(4);
            if (childMask == 0) {
                return;
            }
            BootMultiBootChild(GetLowestSetBit(childMask), FALSE);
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
    struct LinkLevelIconWork *work;
    s32 state;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            if (gDownloadState == 0) {
                return;
            }
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, GetLevelIconFiles(), 0, -1, 0);
            PlacePicture(work->mPicture, 0xf6, 0xb6, 0);
            work->mState = work->mState + 1;
            break;
        case 1:
            if ((u16) GetWirelessState() != 0) {
                SetPictureAlpha(work->mPicture, 0x1f);
                if (GetWirelessLinkLevel() < 4u) {
                    SetPictureCell(work->mPicture, GetWirelessLinkLevel());
                }
            } else {
                SetPictureAlpha(work->mPicture, 0);
            }
            if (gDownloadState == 3) {
                work->mState = work->mState + 1;
            }
            break;
        case 2:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void InitInfoPages(void) {
    struct SceneTask *task;

    GetSingleStep(0);
    GetSaveData();
    task = GetCurrentTask();
    GetCooking();
    StopMusic();
    gInfoPagesNextScene = NULL;
    gInfoPagesAdvance = FALSE;
    InitInfoPagesDisplay();
    LoadInfoPagesBackgrounds();
    LoadInfoPagesSprites();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(FALSE);
    AddTask(UpdateInfoPagesSequence, 0x10);
    AddTask(ScrollInfoPagesBg, 0x10);
    task->mUpdateCallback = UpdateInfoPages;
    task->mExitCallback = ExitInfoPages;
    SetDisplaysOn(1);
}

void UpdateInfoPages(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gInfoPagesNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void ExitInfoPages(void) {
    s32 i;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = &gInfoPagesPictures;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 7);
}

s32 InitInfoPagesDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 9, 0x28, 0xc, 7);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

s32 LoadInfoPagesBackgrounds(void) {
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
    };

    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    return 0x5000000;
}

void LoadInfoPagesSprites(void) {
    s32 i;
    struct PictureFileNames names[7] = {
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

    for (i = 0; i < 7; i++) {
        LoadPictureFiles(&names[i], &(&gInfoPagesPictures)[i]);
    }
    LoadPaletteRange(1, 2, 6, 3, gInfoU01Oj02NclrName);
    LoadPaletteRange(1, 2, 4, 1, gInfoU02Oj00NclrName);
    LoadFontPalette(3);
}

void ScrollInfoPagesBg(void) {
    struct StepSelectScrollWork *work;
    s32 offset;

    work = GetCurrentTask();
    work->mScrollFrames = work->mScrollFrames + 1;
    offset = -work->mScrollFrames;
    *(volatile s32 *) 0x400101c = 0x1ff & (offset / 4);
}

void UpdateInfoPagesSequence(void) {
    struct TouchPoint *press;
    struct InfoPagesWork *work;
    s32 frames;

    press = GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    switch (work->mState) {
        case 0:
            PlayMusic(0);
            SetMusicTempoRatio(0xe0);
            CreateInfoPagesSprites(work);
            AddColumnSpriteTasks(0);
            work->mState = -1;
            break;
        case -1:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(work->mUnk_48, 0x1000);
            SetPictureAnimSpeed(work->mUnk_50, 0x1000);
            work->mStateFrames = 0;
            work->mState = 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames >= 0x3c) {
                SetPictureAnimSpeed(work->mTurnPicture, 0x1000);
                SetPictureAnimSpeed(work->mTurnPicture2, 0x1000);
                PlaySoundEffect(5);
                work->mState = work->mState + 1;
            }
        case 2:
            if (IsPictureAnimFinished(work->mTurnPicture) == TRUE) {
                work->mStateFrames = 0;
                work->mState = 0xa;
            }
            break;
        case 0xa:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames >= 0x78) {
                gInfoPagesAdvance = TRUE;
            }
            if (press->mPressed == TRUE) {
                PlaySoundEffect(2);
                work->mPageIndex = INFO_PAGES_SKIPPED;
                gInfoPagesAdvance = TRUE;
            }
            if (gInfoPagesAdvance != TRUE) {
                return;
            }
            RestartPictureAnim(3, work->mTurnPicture);
            RestartPictureAnim(3, work->mTurnPicture2);
            SetPictureAnimSpeed(work->mTurnPicture, 0x1000);
            SetPictureAnimSpeed(work->mTurnPicture2, 0x1000);
            work->mStateFrames = 0;
            work->mState = 0x4d;
            break;
        case 0x4d:
            if (GetPictureAnimFrame(work->mTurnPicture) != 6) {
                return;
            }
            PlaySoundEffect(6);
            work->mState = work->mState + 1;
            if (work->mPageIndex <= INFO_PAGES_LAST_PAGE) {
                return;
            }
            StopMusicEx(0x3c);
            break;
        case 0x4e:
            if (IsPictureAnimFinished(work->mTurnPicture) != TRUE) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 0x1e) {
                return;
            }
            if (work->mPageIndex < INFO_PAGES_LAST_PAGE) {
                PlaySoundEffect(5);
                work->mPageIndex = work->mPageIndex + 1;
                work->mPagePicture->mImageIndex = work->mPageIndex;
                RestartPictureAnim(1, work->mTurnPicture);
                RestartPictureAnim(1, work->mTurnPicture2);
                gInfoPagesAdvance = FALSE;
                work->mState = 2;
                return;
            }
            if (frames > 0x3c) {
                work->mState = 0x63;
                gInfoPagesNextScene = InitInfoMenuMode1;
            }
            break;
    }
}

void CreateInfoPagesSprites(struct InfoPagesWork *work) {
    work->mUnk_28 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoPagesPictures, 4, -1, 0);
    PlacePicture(work->mUnk_28, 0x80, 0x60, 0x1d);
    work->mTurnPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoPagesPictures, -1, 0, 0);
    PlacePicture(work->mTurnPicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mTurnPicture, 0);
    work->mTurnPicture2 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoPagesPictures, -1, 1, 0);
    PlacePicture(work->mTurnPicture2, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mTurnPicture2, 0);
    work->mPageIndex = 0;
    work->mPagePicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoPagesCldAndFontFiles, work->mPageIndex, -1, 0);
    PlacePicture(work->mPagePicture, 0x80, 0x60, 0x28);
    work->mUnk_48 = CreatePicture(PICTURE_KIND_SUB, &gInfoPagesU03Files, -1, 5, 0);
    PlacePicture(work->mUnk_48, 0x80, 0x60, 2);
    work->mUnk_4c = CreatePicture(PICTURE_KIND_SUB, &gInfoPagesU01Files, -1, 1, 0);
    PlacePicture(work->mUnk_4c, 0x40, 0x60, 0);
    work->mUnk_50 = CreatePicture(PICTURE_KIND_SUB, &gInfoPagesU03Files, -1, 0, 0);
    PlacePicture(work->mUnk_50, 0x80, 0x60, 3);
    SetPictureAnimSpeed(work->mUnk_48, 0);
    SetPictureAnimSpeed(work->mUnk_50, 0);
}

void AddColumnSpriteTasks(void) {
    s32 i;
    struct Task *task;

    i = 0;
    do {
        task = AddTask(UpdateColumnSprite, 0x10);
        task->mUnk_24 = i;
        i++;
        task->mUnk_28 = 0xa;
    } while (i < 0xa);
}

void UpdateColumnSprite(void) {
    struct ResultEffectWork *work;
    s32 state;
    u16 delayBound;
    struct RandomState *random;
    u16 delay;
    struct RandomState *secondRandom;
    struct RandomState *waitRandom;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            delayBound = work->mCount * 0x1e;
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if (delayBound == 0) {
                delay = random->mValue >> 0x10;
            } else {
                delay = (u32) ((random->mValue >> 0x10) * delayBound) >> 0x10;
            }
            work->mTimer = delay;
            secondRandom = GetRandomState();
            secondRandom->mValue = secondRandom->mMultiplier * secondRandom->mValue + secondRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((secondRandom->mValue >> 0x10) * 0xf0) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            work->mPictures[work->mIndex] = CreatePicture(PICTURE_KIND_SUB, gInfoPagesU02AndFontFiles, -1, 0xb, 0);
            PlacePicture(work->mPictures[work->mIndex], (s16) GetColumnSpriteX(work), 0x60, 1);
            RandomizePictureAnimTime(work->mPictures[work->mIndex]);
            work->mState = work->mState + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(work->mPictures[work->mIndex]) != TRUE) {
                return;
            }
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((waitRandom->mValue >> 0x10) * 0xf0) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case 3:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            SetPictureAnim(work->mPictures[work->mIndex], 0xb);
            work->mState = work->mState - 1;
            break;
    }
}

s32 GetColumnSpriteX(struct ResultEffectWork *work) {
    s32 count;
    s32 spacing;
    s32 left;

    count = work->mCount;
    spacing = 0x100 / count;
    left = 0x80 - count / 2 * spacing;
    if (count % 2 == 0) {
        left += spacing / 2;
    }
    return left + work->mIndex * spacing;
}
