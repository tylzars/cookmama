#include "main/code_02042e20.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_020422b4.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

u8 gRollDoughBgPaletteName[36] = "data/tonaki/bg/MG_bg54_a00b.NCLR";
struct PictureFiles gRollDoughSp10Files;
struct PictureFiles gRollDoughMainFontFiles;
struct PictureFiles gRollDoughFontFiles;

void RollDoughExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 4; i++) {
        (&gRollDoughPictures.mDoughPicture)[i] = NULL;
    }
    RollDoughRelease();
}

s32 RollDoughLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg54_a00b.NCGR", 0, "data/tonaki/bg/MG_bg54_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], 0);
    LoadBackground(&backgrounds[1], 0);
    LoadPaletteRange(0, 1, 5, 8, gRollDoughBgPaletteName);
    if (gRollDoughVariant != 2) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    }
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void RollDoughLoad(void) {
    struct PictureFileNames pictureNames[3] = {
        {{0, 0, "data/tonaki/obj/MG052_sp10.NCBR", "data/tonaki/obj/MG052_sp10.NCER", "data/tonaki/obj/MG052_sp10.NANR",
          "data/tonaki/obj/MG052_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gRollDoughVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gRollDoughSp10Files);
    LoadPictureFiles(&pictureNames[1], &gRollDoughMainFontFiles);
    LoadPictureFiles(&pictureNames[2], &gRollDoughFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void RollDoughRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRollDoughSp10Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void RollDoughStart(void) {
    struct RollDoughWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_28 = 0;
    work->mWidthLevel = 0;
    work->mHeightLevel = 0;
    work->mSidewaysCellToggle = 0;
    work->mUpDownCellToggle = 0;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x2ee);
    RollDoughPrintTitle();
    RollDoughCreatePictures();
    work->mUpdateCallback = RollDoughWaitStart;
}

void RollDoughWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = RollDoughPlay;
}

s32 RollDoughPrintTitle(void) {
    return PrintStepTitle(&gRollDoughFontFiles);
}

void RollDoughCreatePictures(void) {
    gRollDoughPictures.mDoughPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughSp10Files, 2, -1, PICTURE_SCALED);
    PlacePicture(gRollDoughPictures.mDoughPicture, 0x80, 0x60, 5);
    gRollDoughPictures.mDoughPicture->mScaleX = gRollDoughLayouts[gRollDoughVariant].mStartScaleX;
    gRollDoughPictures.mDoughPicture->mScaleY = gRollDoughLayouts[gRollDoughVariant].mStartScaleY;
    gRollDoughPictures.mFramePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughSp10Files, 5, -1, 0);
    PlacePicture(gRollDoughPictures.mFramePicture, 0x80, 0x60, 4);
    gRollDoughPictures.mUnk_0c = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughSp10Files, 0, -1, 0);
    PlacePicture(gRollDoughPictures.mUnk_0c, 0x80, 0x60, 4);
    gRollDoughPictures.mPinPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughSp10Files, 0x14, -1, 0);
    PlacePicture(gRollDoughPictures.mPinPicture, -0xc8, 0x60, 3);
}

void RollDoughPlay(void) {
    struct RollDoughWork *work;
    struct Picture *dough;
    s32 scaledWidth;
    struct TouchState *touch;
    u16 halfWidth;
    s32 scaledHeight;
    u16 halfHeight;
    s32 widthLevelCount;
    s32 heightLevelCount;
    s32 maxHalfWidth;
    s32 maxHalfHeight;
    s32 flags;
    s32 grabY;
    s32 touchY;
    s32 heightLevel;
    s32 grabX;
    s32 touchX;
    s32 widthLevel;

    work = GetCurrentTask();
    touch = GetTouch();
    dough = gRollDoughPictures.mDoughPicture;
    scaledWidth = dough->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth;
    halfWidth = scaledWidth / 0x1000;
    scaledHeight = dough->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight;
    halfHeight = scaledHeight / 0x1000;
    widthLevelCount = gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount;
    heightLevelCount = gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    maxHalfWidth = gRollDoughLayouts[gRollDoughVariant].mMaxHalfWidth;
    maxHalfHeight = gRollDoughLayouts[gRollDoughVariant].mMaxHalfHeight;
    if (GetClockState() == CLOCK_TIME_UP || halfWidth + halfHeight >= maxHalfWidth + maxHalfHeight) {
        RollDoughSetResult();
        return;
    }
    if (IsPicturePressed(gRollDoughPictures.mDoughPicture, FALSE) != FALSE) {
        work->mLastX = touch->mX;
        work->mLastY = touch->mY;
        work->mFlags = work->mFlags | ROLL_DOUGH_FLAG_GRABBED;
    }
    if (touch->mTouch != 1 || (work->mFlags & ROLL_DOUGH_FLAG_GRABBED) == 0) {
        flags = work->mFlags;
        if ((flags & ROLL_DOUGH_FLAG_GRABBED) != 0) {
            work->mFlags = flags & (0xffff & ~ROLL_DOUGH_FLAG_GRABBED);
        }
        return;
    }
    grabY = work->mLastY;
    touchY = touch->mY;
    if (touchY <= grabY - 8 || grabY + 8 <= touchY) {
        heightLevel = work->mHeightLevel;
        if (heightLevel >= heightLevelCount) {
            gRollDoughPictures.mFramePicture->mX = -0xc8;
        } else {
            SetPictureCell(gRollDoughPictures.mFramePicture, heightLevel + 6);
        }
        SetPictureCell(gRollDoughPictures.mPinPicture, work->mUpDownCellToggle + 0x14);
        gRollDoughPictures.mPinPicture->mX = 0x80;
        gRollDoughPictures.mPinPicture->mY = touch->mY;
        work->mUpdateCallback = RollDoughRollUpDown;
        return;
    }
    grabX = work->mLastX;
    touchX = touch->mX;
    if (touchX > grabX - 5 && grabX + 5 > touchX) {
        return;
    }
    widthLevel = work->mWidthLevel;
    if (widthLevel >= widthLevelCount) {
        gRollDoughPictures.mFramePicture->mX = -0xc8;
    } else {
        SetPictureCell(gRollDoughPictures.mFramePicture, widthLevel + 0xb);
    }
    SetPictureCell(gRollDoughPictures.mPinPicture, work->mSidewaysCellToggle + 0x12);
    gRollDoughPictures.mPinPicture->mX = touch->mX;
    gRollDoughPictures.mPinPicture->mY = 0x60;
    work->mUpdateCallback = RollDoughRollSideways;
}

void RollDoughRollSideways(void) {
    struct RollDoughWork *work;
    struct Picture *dough;
    s32 scaledWidth;
    struct TouchState *touch;
    u16 halfWidth;
    s32 scaledHeight;
    u16 halfHeight;
    s32 widthLevelCount;
    s32 heightLevelCount;
    s32 maxHalfWidth;
    s32 maxHalfHeight;
    s32 widthLevel;
    s32 flags;
    s32 rereadFlags;
    s32 endFlags;
    struct Picture *grownDough;
    s32 level;
    s32 doubledWidth;
    s32 nextLevel;
    s32 lastX;
    s32 pinX;

    work = GetCurrentTask();
    touch = GetTouch();
    dough = gRollDoughPictures.mDoughPicture;
    scaledWidth = dough->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth;
    halfWidth = scaledWidth / 0x1000;
    scaledHeight = dough->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight;
    halfHeight = scaledHeight / 0x1000;
    widthLevelCount = gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount;
    heightLevelCount = gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    maxHalfWidth = gRollDoughLayouts[gRollDoughVariant].mMaxHalfWidth;
    maxHalfHeight = gRollDoughLayouts[gRollDoughVariant].mMaxHalfHeight;
    if (GetClockState() == CLOCK_TIME_UP || halfWidth + halfHeight >= maxHalfWidth + maxHalfHeight) {
        RollDoughSetResult();
        return;
    }
    if (touch->mTouch != 1) {
        gRollDoughPictures.mPinPicture->mX = -0xc8;
        widthLevel = work->mWidthLevel;
        if (widthLevel < widthLevelCount && work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mFramePicture, 5);
        } else if (work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mFramePicture, 6);
        } else if (widthLevel < widthLevelCount) {
            SetPictureCell(gRollDoughPictures.mFramePicture, 0xb);
        }
        if (work->mWidthLevel < widthLevelCount || work->mHeightLevel < heightLevelCount) {
            gRollDoughPictures.mFramePicture->mX = 0x80;
        } else {
            gRollDoughPictures.mFramePicture->mX = -0xc8;
        }
        flags = work->mFlags;
        if ((flags & ROLL_DOUGH_FLAG_MIN_END) != 0) {
            work->mFlags = flags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        }
        rereadFlags = work->mFlags;
        if ((rereadFlags & ROLL_DOUGH_FLAG_MAX_END) != 0) {
            work->mFlags = rereadFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        }
        work->mUpdateCallback = RollDoughPlay;
        return;
    }
    gRollDoughPictures.mPinPicture->mX = touch->mX;
    if (gRollDoughPictures.mPinPicture->mX <= gRollDoughPictures.mDoughPicture->mX - halfWidth) {
        gRollDoughPictures.mPinPicture->mX = gRollDoughPictures.mDoughPicture->mX - halfWidth;
        work->mFlags |= ROLL_DOUGH_FLAG_MIN_END;
    } else if (gRollDoughPictures.mPinPicture->mX >= gRollDoughPictures.mDoughPicture->mX + halfWidth) {
        gRollDoughPictures.mPinPicture->mX = gRollDoughPictures.mDoughPicture->mX + halfWidth;
        work->mFlags |= ROLL_DOUGH_FLAG_MAX_END;
    }
    endFlags = work->mFlags;
    if ((endFlags & ROLL_DOUGH_FLAG_MIN_END) != 0 && (endFlags & ROLL_DOUGH_FLAG_MAX_END) != 0 &&
        halfWidth < maxHalfWidth) {
        work->mFlags = endFlags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        work->mFlags = work->mFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        PlaySoundEffect(0x1e);
        grownDough = gRollDoughPictures.mDoughPicture;
        grownDough->mScaleX = grownDough->mScaleX + 0x199;
        level = work->mWidthLevel;
        if (level < widthLevelCount) {
            doubledWidth =
                gRollDoughPictures.mDoughPicture->mScaleX * (gRollDoughLayouts[gRollDoughVariant].mHalfWidth << 1);
            if ((u16) (doubledWidth / 0x1000) >= gRollDoughPictures.mFramePicture->mWidth) {
                work->mWidthLevel = level + 1;
                nextLevel = work->mWidthLevel;
                if (nextLevel >= widthLevelCount) {
                    gRollDoughPictures.mFramePicture->mX = -0xc8;
                } else {
                    SetPictureCell(gRollDoughPictures.mFramePicture, nextLevel + 0xb);
                }
            }
        }
    }
    lastX = work->mLastX;
    pinX = gRollDoughPictures.mPinPicture->mX;
    if (pinX > lastX - 3 && lastX + 3 > pinX) {
        return;
    }
    work->mSidewaysCellToggle = work->mSidewaysCellToggle ^ 1;
    SetPictureCell(gRollDoughPictures.mPinPicture, work->mSidewaysCellToggle + 0x12);
    work->mLastX = gRollDoughPictures.mPinPicture->mX;
}

void RollDoughRollUpDown(void) {
    struct RollDoughWork *work;
    struct Picture *dough;
    s32 scaledWidth;
    struct TouchState *touch;
    s32 scaledHeight;
    u16 halfWidth;
    u16 halfHeight;
    s32 widthLevelCount;
    s32 heightLevelCount;
    s32 maxHalfWidth;
    s32 maxHalfHeight;
    s32 widthLevel;
    s32 flags;
    s32 rereadFlags;
    s32 endFlags;
    struct Picture *grownDough;
    s32 level;
    s32 doubledHeight;
    s32 nextLevel;
    s32 lastY;
    s32 pinY;

    work = GetCurrentTask();
    touch = GetTouch();
    dough = gRollDoughPictures.mDoughPicture;
    scaledWidth = dough->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth;
    halfWidth = scaledWidth / 0x1000;
    scaledHeight = dough->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight;
    halfHeight = scaledHeight / 0x1000;
    widthLevelCount = gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount;
    heightLevelCount = gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    maxHalfWidth = gRollDoughLayouts[gRollDoughVariant].mMaxHalfWidth;
    maxHalfHeight = gRollDoughLayouts[gRollDoughVariant].mMaxHalfHeight;
    if (GetClockState() == CLOCK_TIME_UP || halfWidth + halfHeight >= maxHalfWidth + maxHalfHeight) {
        RollDoughSetResult();
        return;
    }
    if (touch->mTouch != 1) {
        gRollDoughPictures.mPinPicture->mX = -0xc8;
        widthLevel = work->mWidthLevel;
        if (widthLevel < widthLevelCount && work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mFramePicture, 5);
        } else if (work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mFramePicture, 6);
        } else if (widthLevel < widthLevelCount) {
            SetPictureCell(gRollDoughPictures.mFramePicture, 0xb);
        }
        if (work->mWidthLevel < widthLevelCount || work->mHeightLevel < heightLevelCount) {
            gRollDoughPictures.mFramePicture->mX = 0x80;
        } else {
            gRollDoughPictures.mFramePicture->mX = -0xc8;
        }
        flags = work->mFlags;
        if ((flags & ROLL_DOUGH_FLAG_MIN_END) != 0) {
            work->mFlags = flags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        }
        rereadFlags = work->mFlags;
        if ((rereadFlags & ROLL_DOUGH_FLAG_MAX_END) != 0) {
            work->mFlags = rereadFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        }
        work->mUpdateCallback = RollDoughPlay;
        return;
    }
    gRollDoughPictures.mPinPicture->mY = touch->mY;
    if (gRollDoughPictures.mPinPicture->mY <= gRollDoughPictures.mDoughPicture->mY - halfHeight) {
        gRollDoughPictures.mPinPicture->mY = gRollDoughPictures.mDoughPicture->mY - halfHeight;
        work->mFlags |= ROLL_DOUGH_FLAG_MIN_END;
    } else if (gRollDoughPictures.mPinPicture->mY >= gRollDoughPictures.mDoughPicture->mY + halfHeight) {
        gRollDoughPictures.mPinPicture->mY = gRollDoughPictures.mDoughPicture->mY + halfHeight;
        work->mFlags |= ROLL_DOUGH_FLAG_MAX_END;
    }
    endFlags = work->mFlags;
    if ((endFlags & ROLL_DOUGH_FLAG_MIN_END) != 0 && (endFlags & ROLL_DOUGH_FLAG_MAX_END) != 0 &&
        halfHeight < maxHalfHeight) {
        work->mFlags = endFlags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        work->mFlags = work->mFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        PlaySoundEffect(0x1e);
        grownDough = gRollDoughPictures.mDoughPicture;
        grownDough->mScaleY = grownDough->mScaleY + 0x199;
        level = work->mHeightLevel;
        if (level < heightLevelCount) {
            doubledHeight =
                gRollDoughPictures.mDoughPicture->mScaleY * (gRollDoughLayouts[gRollDoughVariant].mHalfHeight << 1);
            if ((u16) (doubledHeight / 0x1000) >= gRollDoughPictures.mFramePicture->mHeight) {
                work->mHeightLevel = level + 1;
                nextLevel = work->mHeightLevel;
                if (nextLevel >= heightLevelCount) {
                    gRollDoughPictures.mFramePicture->mX = -0xc8;
                } else {
                    SetPictureCell(gRollDoughPictures.mFramePicture, nextLevel + 6);
                }
            }
        }
    }
    lastY = work->mLastY;
    pinY = gRollDoughPictures.mPinPicture->mY;
    if (pinY > lastY - 3 && lastY + 3 > pinY) {
        return;
    }
    work->mUpDownCellToggle = work->mUpDownCellToggle ^ 1;
    SetPictureCell(gRollDoughPictures.mPinPicture, work->mUpDownCellToggle + 0x14);
    work->mLastY = gRollDoughPictures.mPinPicture->mY;
}
