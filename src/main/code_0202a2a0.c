#include "main/code_0202a2a0.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_02028a64.h"
#include "main/code_020296cc.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 gInfoUEyeNclrName[36] = "data/is/menu/obj/info_U_eye.NCLR";
char gInfoD04Bg00NclrName[36] = "data/is/menu/bg/info_D04_bg00.NCLR";
u8 gInfoMenuEyePictures[104];

BOOL DoRectsOverlap(struct Rect *first, struct Rect *second) {
    if (first->mLeft <= second->mRight && first->mRight >= second->mLeft && first->mTop <= second->mBottom &&
        first->mBottom >= second->mTop) {
        return TRUE;
    }
    return FALSE;
}

void ClampS32(s32 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampS16(s16 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampU16(u16 *value, u32 low, u32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampS8(s8 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampU8(u8 *value, u32 low, u32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

BOOL IsPictureDown(void *picture, s32 blocked) {
    struct Unk0211399c *touch;
    struct Rect point;
    struct Rect rect;

    touch = func_0206e770();
    if (blocked != 0) {
        return FALSE;
    }
    if (touch->mUnk_04 == 1 && IsFadingIn() == 0) {
        GetPictureRect(picture, &rect);
        point.mRight = touch->mUnk_00;
        point.mLeft = point.mRight;
        point.mBottom = touch->mUnk_02;
        point.mTop = point.mBottom;
        return DoRectsOverlap(&point, &rect);
    }
    return FALSE;
}

BOOL IsPicturePressed(void *picture, s32 blocked) {
    struct Unk021139ac *touch;
    struct Rect point;
    struct Rect rect;

    touch = func_0206e764();
    if (blocked != 0) {
        return FALSE;
    }
    if (touch->mUnk_04 == 1 && IsFadingIn() == 0) {
        GetPictureRect(picture, &rect);
        point.mRight = touch->mUnk_00;
        point.mLeft = point.mRight;
        point.mBottom = touch->mUnk_02;
        point.mTop = point.mBottom;
        return DoRectsOverlap(&point, &rect);
    }
    return FALSE;
}

void InitInfoMenuMode0(void) {
    data_020d4ef4 = 0;
    InitInfoMenu();
}

void InitInfoMenuMode1(void) {
    data_020d4ef4 = 1;
    InitInfoMenu();
}

void InitInfoMenu(void) {
    struct Unk02008cf8B *task;

    func_0201955c(0);
    GetSaveData();
    task = GetCurrentTask();
    func_020197fc();
    data_020d4ee8 = NULL;
    data_020d4ef8 = 0;
    data_020d4f04 = 0;
    data_020d4f0c = 0;
    data_020d4efc = 0;
    func_02027e18();
    InitInfoMenuDisplay();
    LoadInfoMenuBackgrounds();
    LoadInfoMenuPictures();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(0);
    AddTask(AdvanceInfoMenu, 0x10);
    AddTask(AdvanceInfoMenuScroll, 0x10);
    task->mUnk_00 = CheckInfoMenuExit;
    task->mUnk_14 = ExitInfoMenu;
    SetDisplaysOn(1);
    PlayMusic(1);
}

void CheckInfoMenuExit(void) {
    struct Unk02008cf8B *task;
    void (*nextFunc)();

    task = GetCurrentTask();
    nextFunc = data_020d4ee8;
    if (nextFunc != NULL) {
        task->mUnk_1c = nextFunc;
        task->mUnk_00 = FadeOutToNextScene;
    }
}

void ExitInfoMenu(void) {
    s32 index;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = &data_020d4fb8;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 7);
}

s32 InitInfoMenuDisplay(void) {
    s32 powerControl;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void LoadInfoMenuBackgrounds(void) {
    struct BackgroundFileNames backgrounds[5] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/menu/bg/info_D03_bg03.NCGR", "data/is/menu/bg/info_D03_bg03.NCLR",
          "data/is/menu/bg/info_D03_bg03.NSCR"},
         0,
         0,
         1},
        {{2, "data/is/menu/bg/info_D04_bg00.NCGR", 0, "data/is/menu/bg/info_D04_bg00.NSCR"}, 0, 2, 3},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    if (data_020d4ef4 == 1) {
        LoadBackground(&backgrounds[0], NULL);
    } else {
        LoadBackground(&backgrounds[1], NULL);
    }
    LoadBackground(&backgrounds[2], NULL);
    LoadBackground(&backgrounds[3], NULL);
    LoadBackground(&backgrounds[4], NULL);
    LoadPaletteRange(0, 1, 1, 1, gInfoD04Bg00NclrName);
}

void LoadInfoMenuPictures(void) {
    s32 index;
    struct PictureFileNames pictureNames[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D04_oj00*.NCBR", "data/is/menu/obj/info_D04_oj000.NCER",
          "data/is/menu/obj/info_D04_oj000.NANR", "data/is/menu/obj/info_D04_oj000.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/is/menu/obj/info_U_eye.NCGR", 0, "data/is/menu/obj/info_U_eye.NCER",
          "data/is/menu/obj/info_U_eye.NANR"}},
        {{2, "data/is/menu/obj/level_icon.NCGR", 0, "data/is/menu/obj/level_icon.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };
    struct PictureFileNames modeNames[2] = {
        {{0, 0, "data/is/menu/obj/info_D05_oj00*.NCBR", "data/is/menu/obj/info_D05_oj000.NCER",
          "data/is/menu/obj/info_D05_oj000.NANR", "data/is/menu/obj/info_D05_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D04_oj00*.NCBR", "data/is/menu/obj/info_D04_oj000.NCER",
          "data/is/menu/obj/info_D04_oj000.NANR", "data/is/menu/obj/info_D04_oj000.NCLR"}},
    };

    if (data_020d4ef4 == 0) {
        func_020537dc(&pictureNames[1], &modeNames[0], 0x28);
    } else {
        func_020537dc(&pictureNames[1], &modeNames[1], 0x28);
    }
    for (index = 0; index < 7; index++) {
        LoadPictureFiles(&pictureNames[index], &(&data_020d4fb8)[index]);
    }
    LoadPaletteRange(1, 2, 5, 3, gInfoUEyeNclrName);
    LoadFontPalette(3);
}

void AdvanceInfoMenuScroll(void) {
    struct StepSelectScrollWork *task;
    s32 subScroll;
    s32 mainScroll;

    task = GetCurrentTask();
    task->mScrollFrames = task->mScrollFrames + 1;
    subScroll = -task->mScrollFrames;
    *(volatile s32 *) 0x400101c = 0x1ff & (subScroll / 4);
    mainScroll = task->mScrollFrames;
    *(volatile s32 *) 0x400001c = 0x1ff & (mainScroll / 4);
}

void AdvanceInfoMenu(void) {
    struct InfoMenuWork *task;
    struct Unk020d3328 *cooking;
    s32 mode;

    func_0206e764();
    task = GetCurrentTask();
    cooking = func_020197fc();
    switch (task->mState) {
        case 0:
            cooking->mUnk_1a = 0;
            data_020d4efc = 1;
            CreateInfoMenuPictures(task);
            AddTask(func_02028a64, 0x10);
            AddTask(func_02027fac, 0x10)->mUnk_24 = 3;
            AddTask(func_02027fac, 0x10)->mUnk_24 = 2;
            AddTask(func_02027fac, 0x10)->mUnk_24 = 0;
            task->mState = task->mState + 1;
            break;
        case 1:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(task->mUnk_44, 0x1000);
            SetPictureAnimSpeed(task->mUnk_4c, 0x1000);
            SetPictureAnimSpeed(task->mUnk_28, 0x2000);
            SetPictureAnimSpeed(task->mUnk_2c, 0x2000);
            PlaySoundEffect(5);
            task->mState = task->mState + 1;
            break;
        case 2:
            task->mStateFrames = task->mStateFrames + 1;
            if (task->mStateFrames == 1) {
                func_020296cc(data_020d4f08);
            }
            if (IsPictureAnimFinished(task->mUnk_28) != 1) {
                return;
            }
            PlaySoundEffect(0x15);
            mode = data_020d4ef4;
            data_020d4efc = 0;
            if (mode == 0 && data_020d4ef8 == 0) {
                func_0202a244();
            }
            task->mState = 0xa;
            break;
        case 0xa:
            if (data_020d4f0c != 1) {
                return;
            }
            data_020d4efc = 3;
            RestartPictureAnim(3, task->mUnk_28);
            RestartPictureAnim(3, task->mUnk_2c);
            SetPictureAnimSpeed(task->mUnk_28, 0x2000);
            SetPictureAnimSpeed(task->mUnk_2c, 0x2000);
            task->mStateFrames = 0;
            task->mState = 0x4d;
            PlaySoundEffect(0x16);
            break;
        case 0x4d:
            if (GetPictureAnimFrame(task->mUnk_28) == 6 && task->mStateFrames == 0) {
                PlaySoundEffect(6);
                task->mStateFrames = 1;
            }
            if (data_020d4efc == 6) {
                return;
            }
            if (IsPictureAnimFinished(task->mUnk_28) != 1) {
                return;
            }
            task->mStateFrames = task->mStateFrames + 1;
            if (task->mStateFrames > 8) {
                switch (data_020d4ef8) {
                    case 0:
                    case 2:
                    case 3:
                        PlaySoundEffect(5);
                        RestartPictureAnim(1, task->mUnk_28);
                        RestartPictureAnim(1, task->mUnk_2c);
                        data_020d4f0c = 0;
                        if (data_020d4ef8 == 3) {
                            AddTask(func_02029d08, 0x10);
                        } else if (data_020d4ef8 == 2) {
                            AddTask(func_02029b50, 0x10);
                        } else {
                            func_020296cc(data_020d4f08);
                        }
                        data_020d4efc = 5;
                        task->mState = 2;
                        break;
                    case 1:
                        AddTask(func_02029790, 0x10);
                        StopMusic();
                        task->mState = 0x58;
                        break;
                }
                break;
            }
            data_020d4efc = 4;
            break;
        case 0x58:
            if (GetDownloadState() == 1) {
                return;
            }
            PlaySoundEffect(5);
            RestartPictureAnim(1, task->mUnk_28);
            RestartPictureAnim(1, task->mUnk_2c);
            data_020d4f0c = 0;
            data_020d4efc = 5;
            task->mState = 2;
            break;
    }
}

void CreateInfoMenuPictures(struct InfoMenuWork *task) {
    task->mUnk_24 = CreatePicture(1, &data_020d4fb8, 4, -1, 0);
    PlacePicture(task->mUnk_24, 0x80, 0x60, 0x1d);
    task->mUnk_28 = CreatePicture(1, &data_020d4fb8, -1, 0, 0);
    PlacePicture(task->mUnk_28, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(task->mUnk_28, 0);
    task->mUnk_2c = CreatePicture(1, &data_020d4fb8, -1, 1, 0);
    PlacePicture(task->mUnk_2c, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(task->mUnk_2c, 0);
    if (data_020d4ef4 == 0) {
        task->mUnk_44 = CreatePicture(4, data_020d50f0, -1, 3, 0);
    } else {
        task->mUnk_44 = CreatePicture(4, data_020d50f0, -1, 4, 0);
    }
    PlacePicture(task->mUnk_44, 0x80, 0x60, 2);
    task->mEyePicture = CreatePicture(4, gInfoMenuEyePictures, -1, 0, 0x800);
    PlacePicture(task->mEyePicture, 0x80, 0x60, 0);
    task->mUnk_4c = CreatePicture(4, data_020d50f0, -1, 0, 0);
    PlacePicture(task->mUnk_4c, 0x80, 0x60, 3);
    SetPictureAnimSpeed(task->mUnk_44, 0);
    SetPictureAnimSpeed(task->mUnk_4c, 0);
}
