#include "main/code_020517bc.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02050af8.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

struct BreakEggPictures gBreakEggPictures;

struct PictureFiles gBreakEggSp00Files;
struct PictureFiles gBreakEggSp10Files;

s16 gBreakEggBowlBounds[4];
struct PictureFiles gBreakEggUpperSp10Files;
struct PictureFiles gBreakEggMainFontFiles;
struct PictureFiles gBreakEggFontFiles;

void BreakEggLoad(void) {
    struct PictureFileNames pictureNames[5] = {
        {{0, 0, "data/tonaki/obj/MG016_sp00.NCBR", "data/tonaki/obj/MG016_sp00.NCER", "data/tonaki/obj/MG016_sp00.NANR",
          "data/tonaki/obj/MG016_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG016_sp10.NCBR", "data/tonaki/obj/MG016_sp10.NCER", "data/tonaki/obj/MG016_sp10.NANR",
          "data/tonaki/obj/MG016_sp10.NCLR"}},
        {{2, "data/tonaki/obj/MG016_sp10.NCGR", 0, "data/tonaki/obj/MG016_sp10.NCER", 0,
          "data/tonaki/obj/MG016_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gBreakEggSp00Files);
    LoadPictureFiles(&pictureNames[1], &gBreakEggSp10Files);
    LoadPictureFiles(&pictureNames[2], &gBreakEggUpperSp10Files);
    LoadPictureFiles(&pictureNames[3], &gBreakEggMainFontFiles);
    LoadPictureFiles(&pictureNames[4], &gBreakEggFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void BreakEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gBreakEggSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void BreakEggStart(void) {
    struct BreakEggStartWork *work;

    work = GetCurrentTask();
    work->mWaitFrames = 0;
    work->mFlags = 0;
    work->mHitCount = 0;
    BreakEggCreateUpperPictures();
    BreakEggCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x320);
    ShowPieceCounter(0x10, 3);
    work->mUpdateCallback = BreakEggWaitStart;
}

void BreakEggWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = BreakEggPlay;
}

void BreakEggCreateUpperPictures(void) {
    s32 i;

    PrintStepTitle(&gBreakEggFontFiles);
    for (i = 0; i < 3; i++) {
        gBreakEggPictures.mPictures[i + 1] = CreatePicture(PICTURE_KIND_SUB, &gBreakEggUpperSp10Files, 1, -1, PICTURE_SUB_OBJ_MODE);
        gBreakEggPictures.mPictures[i + 1]->mX = i * 0x14 + 0x14;
        gBreakEggPictures.mPictures[i + 1]->mY = 0xa0;
        gBreakEggPictures.mPictures[i + 1]->mAlpha = 0;
    }
}

void BreakEggCreatePictures(void) {
    gBreakEggPictures.mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp00Files, 0, -1, 0);
    PlacePicture(gBreakEggPictures.mPictures[0], 0x32, 0x8b, 0xa);
    gBreakEggPictures.mEggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp10Files, 1, -1, 0);
    PlacePicture(gBreakEggPictures.mEggPicture, 0xc8, 0x3c, 3);
    gBreakEggPictures.mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp00Files, 4, -1, 0);
    PlacePicture(gBreakEggPictures.mFrontPicture, 0xc8, 0x3c, (s16) (gBreakEggPictures.mEggPicture->mPriority - 1));
    gBreakEggPictures.mOffsetPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp00Files, 2, -1, 0);
    PlacePicture(gBreakEggPictures.mOffsetPicture, 0x120, 0x9c, (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
    gBreakEggPictures.mContentsPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp10Files, 0, -1, PICTURE_SUB_OBJ_MODE);
    PlacePicture(gBreakEggPictures.mContentsPicture, 0xc8, 0x3c, 0xb);
    gBreakEggPictures.mContentsPicture->mAlpha = 0;
    gBreakEggBowlBounds[2] = gBreakEggPictures.mPictures[0]->mX - 0x28;
    gBreakEggBowlBounds[0] = gBreakEggPictures.mPictures[0]->mX + 0x28;
    gBreakEggBowlBounds[1] = gBreakEggPictures.mPictures[0]->mY - 0x14;
    gBreakEggBowlBounds[3] = gBreakEggPictures.mPictures[0]->mY + 0x14;
    ShowYaji(0x8a, 0x56, 0, 2);
}

void BreakEggPlay(void) {
    struct BreakEggPlayWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;
    BOOL isOnEgg;
    s32 touchX;
    struct Picture *egg;
    s32 eggX;
    s32 touchY;
    s32 eggY;
    s32 *flags;
    struct Picture *frontBase;
    struct Picture *offsetBase;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    isOnEgg = FALSE;
    if (GetClockState() == CLOCK_TIME_UP && (work->mFlags & BREAK_EGG_CRACKED) == 0) {
        BreakEggSetResult();
        return;
    }
    touchX = touch->mX;
    if ((touchX - 0x10 > 0x6a || touch->mY < 0x6b) && touch->mTouch == 1) {
        egg = gBreakEggPictures.mEggPicture;
        eggX = egg->mX;
        if (eggX - 0x20 <= touchX && touchX <= eggX + 0x30) {
            touchY = touch->mY;
            eggY = egg->mY;
            if (eggY - 0x20 <= touchY && touchY <= eggY + 0x20) {
                isOnEgg = TRUE;
            }
        }
    }
    if (isOnEgg == TRUE) {
        work->mFlags = work->mFlags | BREAK_EGG_HELD;
        SetYajiState(YAJI_STATE_HIDE2);
        if (press->mPressed == 1) {
            gBreakEggPictures.mEggPicture->mX = touch->mX - 0x10;
            gBreakEggPictures.mEggPicture->mY = touch->mY;
            work->mPrevEggX = gBreakEggPictures.mEggPicture->mX;
            work->mPrevEggY = gBreakEggPictures.mEggPicture->mY;
        }
    }
    BreakEggDragEgg();
    if ((work->mFlags & BREAK_EGG_TRACKING) != 0) {
        BreakEggTrackWeakHit();
    }
    if ((work->mFlags & BREAK_EGG_CRACKED) != 0 && IsPictureAnimFinished(gBreakEggPictures.mEggPicture) != 0) {
        if ((work->mFlags & BREAK_EGG_OPENING) == 0) {
            SetPictureAnim(gBreakEggPictures.mFrontPicture, 0);
            SetPictureAnim(gBreakEggPictures.mEggPicture, 1);
            work->mFlags = work->mFlags | BREAK_EGG_OPENING;
        } else {
            work->mWaitFrames = 0;
            work->mFlags = work->mFlags & 0xfffd;
            flags = &work->mFlags;
            work->mFlags = work->mFlags & 0xfffb;
            if ((work->mFlags & BREAK_EGG_HELD) != 0) {
                *flags = *flags & 0xfffe;
            }
            gBreakEggPictures.mContentsPicture->mX = gBreakEggPictures.mEggPicture->mX;
            gBreakEggPictures.mContentsPicture->mY = gBreakEggPictures.mEggPicture->mY;
            gBreakEggPictures.mContentsPicture->mAlpha = 0x1f;
            work->mUpdateCallback = BreakEggDropContents;
        }
    }
    frontBase = gBreakEggPictures.mEggPicture;
    PlacePicture(gBreakEggPictures.mFrontPicture, frontBase->mX, frontBase->mY, (s16) (frontBase->mPriority - 1));
    offsetBase = gBreakEggPictures.mEggPicture;
    PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (offsetBase->mX + 0x58), (s16) (offsetBase->mY + 0x60),
                 (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
}

void BreakEggDragEgg(void) {
    struct BreakEggDragWork *work;
    struct TouchState *touch;
    s32 flags;
    s32 rimFlags;
    struct Picture *egg;
    struct Picture *movedEgg;
    s32 endFlags;

    work = GetCurrentTask();
    touch = GetTouch();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & BREAK_EGG_HELD) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags = flags & 0xfffe;
        return;
    }
    if (touch->mX > 0x80 && (flags & BREAK_EGG_HIT_RIM) != 0) {
        work->mFlags = flags & 0xffdf;
    }
    rimFlags = work->mFlags;
    if ((rimFlags & BREAK_EGG_CRACKED) == 0) {
        egg = gBreakEggPictures.mEggPicture;
        if (egg->mX > 0x56 && egg->mY < 0x75 && touch->mX - 0x20 <= 0x6a && touch->mY + 0x14 >= 0x6b &&
            (rimFlags & BREAK_EGG_HIT_RIM) == 0) {
            work->mFlags = rimFlags | BREAK_EGG_HIT_RIM;
            BreakEggHitRim();
        }
    }
    if (touch->mX - 0x10 > 0x6a || touch->mY < 0x6b) {
        work->mPrevEggX = gBreakEggPictures.mEggPicture->mX;
        work->mPrevEggY = gBreakEggPictures.mEggPicture->mY;
        gBreakEggPictures.mEggPicture->mX = touch->mX - 0x10;
        gBreakEggPictures.mEggPicture->mY = touch->mY;
        movedEgg = gBreakEggPictures.mEggPicture;
        if (movedEgg->mY < 0x3c) {
            movedEgg->mY = 0x3c;
        }
        return;
    }
    endFlags = work->mFlags;
    if ((endFlags & BREAK_EGG_HELD) != 0) {
        work->mFlags = endFlags & 0xfffe;
    }
}

void BreakEggHitRim(void) {
    struct BreakEggTrackWork *work;
    struct TouchState *touch;
    struct Picture *frontBase;
    struct Picture *offsetBase;
    s16 moveY;
    s16 moveX;
    u16 moveSquared;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mPrevEggX >= 0x80 && work->mPrevEggY <= 0x60) {
        gBreakEggPictures.mEggPicture->mX = 0x6a;
        gBreakEggPictures.mEggPicture->mY = 0x6b;
        frontBase = gBreakEggPictures.mEggPicture;
        PlacePicture(gBreakEggPictures.mFrontPicture, frontBase->mX, frontBase->mY, (s16) (frontBase->mPriority - 1));
        offsetBase = gBreakEggPictures.mEggPicture;
        PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (offsetBase->mX + 0x58), (s16) (offsetBase->mY + 0x60),
                     (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
    }
    moveY = touch->mY - work->mPrevEggY;
    moveX = touch->mX - 0x10 - work->mPrevEggX;
    moveSquared = moveX * moveX + moveY * moveY;
    if (moveSquared >= BREAK_EGG_CRACK_MOVE_SQUARED) {
        BreakEggCrackEgg(moveSquared);
    } else {
        work->mFlags = work->mFlags | BREAK_EGG_TRACKING;
        work->mMaxMoveSquared = 0;
        work->mWaitFrames = 0;
    }
    work->mFlags = work->mFlags & 0xfffe;
}

void BreakEggTrackWeakHit(void) {
    struct BreakEggTrackWork *work;
    struct TouchState *touch;
    s16 moveY;
    s16 moveX;
    u16 moveSquared;

    work = GetCurrentTask();
    touch = GetTouch();
    moveY = touch->mY - work->mPrevEggY;
    moveX = touch->mX - 0x10 - work->mPrevEggX;
    moveSquared = moveX * moveX + moveY * moveY;
    if (work->mMaxMoveSquared < moveSquared) {
        work->mMaxMoveSquared = moveSquared;
    }
    work->mWaitFrames = work->mWaitFrames + 1;
    if (work->mWaitFrames >= 5) {
        work->mFlags = work->mFlags ^ BREAK_EGG_TRACKING;
    }
}

BOOL BreakEggCrackEgg(u32 moveSquared) {
    struct BreakEggHitWork *work;

    work = GetCurrentTask();
    if (moveSquared >= BREAK_EGG_SMASH_MOVE_SQUARED) {
        work->mWaitFrames = 0;
        work->mHitCount = 0;
        SetPictureCell(gBreakEggPictures.mEggPicture, 3);
        work->mFlags = work->mFlags & 0xfffd;
        work->mFlags = work->mFlags & 0xfffe;
        gBreakEggPictures.mContentsPicture->mX = gBreakEggPictures.mEggPicture->mX;
        gBreakEggPictures.mContentsPicture->mY = gBreakEggPictures.mEggPicture->mY;
        gBreakEggPictures.mContentsPicture->mAlpha = 0x1f;
        PlaySoundEffect(0x5f);
        work->mUpdateCallback = BreakEggDropContents;
        return TRUE;
    }
    if (moveSquared >= BREAK_EGG_CRACK_MOVE_SQUARED) {
        work->mHitCount = work->mHitCount + 1;
        if (work->mHitCount >= BREAK_EGG_CRACK_HIT_COUNT) {
            work->mHitCount = 0;
            SetPictureAnim(gBreakEggPictures.mEggPicture, 0);
            work->mWaitFrames = 0;
            PlaySoundEffect(0x5e);
            work->mFlags = work->mFlags | BREAK_EGG_CRACKED;
        } else {
            PlaySoundEffect(0x5d);
            PlaySoundEffect(0x5d);
            PlaySoundEffect(0x5d);
        }
        return TRUE;
    }
    return FALSE;
}

void BreakEggDropContents(void) {
    struct BreakEggDropWork *work;

    work = GetCurrentTask();
    if (gBreakEggPictures.mContentsPicture->mY < 0xb4) {
        gBreakEggPictures.mContentsPicture->mY += 5;
        if (gBreakEggPictures.mContentsPicture->mX <= 0x56 && gBreakEggPictures.mContentsPicture->mX > 0xf &&
            gBreakEggPictures.mContentsPicture->mY >= 0x7f) {
            PlaySoundEffect(0x32);
            gBreakEggPictures.mContentsPicture->mAlpha = 0;
            IncrementPieceCounter();
            work->mEggCount++;
            if (work->mEggCount < 3 || gBreakEggCooking->mCookMode == 4) {
                work->mWaitFrames = 0;
                work->mUpdateCallback = BreakEggWaitNextEgg;
                return;
            }
            BreakEggSetResult();
        }
        return;
    }
    if (work->mWaitFrames == 0x14) {
        PlaySoundEffect(0x25);
        gBreakEggPictures.mContentsPicture->mAlpha = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        work->mFlags |= BREAK_EGG_WASTED;
        FreePictureAndClearPointer(&gBreakEggPictures.mEggPicture);
        gBreakEggPictures.mEggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp10Files, 1, -1, 0);
        PlacePicture(gBreakEggPictures.mEggPicture, 0xc8, 0x3c, 3);
        FreePictureAndClearPointer(&gBreakEggPictures.mFrontPicture);
        gBreakEggPictures.mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp00Files, 4, -1, 0);
        PlacePicture(gBreakEggPictures.mFrontPicture, gBreakEggPictures.mEggPicture->mX,
                     gBreakEggPictures.mEggPicture->mY, (s16) (gBreakEggPictures.mEggPicture->mPriority - 1));
        PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (gBreakEggPictures.mEggPicture->mX + 0x58),
                     (s16) (gBreakEggPictures.mEggPicture->mY + 0x60),
                     (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
        work->mWaitFrames = 0;
        work->mUpdateCallback = BreakEggPlay;
        return;
    }
    work->mWaitFrames++;
}
