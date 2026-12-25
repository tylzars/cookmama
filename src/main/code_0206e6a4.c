#include "main/code_0206e6a4.h"
#include "code_02006440.h"
#include "code_0200a46c.h"
#include "code_0200a600.h"
#include "code_0200a714.h"
#include "code_0200a85c.h"
#include "code_0200a908.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053788.h"
#include "main/code_0206c3d4.h"
#include "touch_panel_calibration_and_sampling.h"
#include "main/code_0206f058.h"

#define TOUCH_MOVE_Y_MINUS 1
#define TOUCH_MOVE_Y_PLUS 2
#define TOUCH_MOVE_X_MINUS 4
#define TOUCH_MOVE_X_PLUS 8

struct NumberChars gNumberChars = {{"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"}, " "};
void (*gCutNextScene)();
s32 gCutKind;
struct CutParams *gCutParams;

u8 gTouchSampling;
u8 gTouchMoveBits;
struct TouchState gTouch;
TPData gTouchSampleBuffer[5];
struct RandomState gRandomState;
char gPaddedNumberText[16];
s32 gVramPoolBlockCounts[4];
struct VramPoolTable gVramPools;

void CutWaitEnd(void) {
    struct CutWork *work;
    struct CookingState *scene;
    s32 cuts;
    s32 limit;
    s32 tenfold;

    work = GetCurrentTask();
    scene = GetCooking();
    if (IsMeterCaughtUp() == FALSE) {
        return;
    }
    if (work->mStateFrames == 0xa) {
        if (scene->mCookMode == 4) {
            scene->mStage.mPoints = scene->mStage.mStageIndex;
            if (work->mCutCount == gCutParams->mCutLimit) {
                if (scene->mStage.mStageIndex == scene->mStage.mStageCount - 1) {
                    scene->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                scene->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            cuts = work->mCutCount;
            limit = gCutParams->mCutLimit;
            if (cuts == limit) {
                RecordStepResult(0);
            } else {
                tenfold = limit << 3;
                if (cuts >= tenfold / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gCutNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void CutSlice(void) {
    struct CutWork *work;
    s32 kind;
    s32 anim;
    struct Picture *piece;
    struct CutParams *params;
    struct CutParams *first;
    struct CutParams *second;
    s32 width;

    work = GetCurrentTask();
    work->mCutCount = work->mCutCount + 1;
    kind = gCutKind;
    if (kind == 3) {
        anim = work->mCutCount - 1;
        PlaySoundEffect(0x45);
    } else if (kind == 4 || kind == 1) {
        anim = work->mCutCount - 1;
        PlaySoundEffect(0x44);
    } else if (kind == 5) {
        anim = work->mCutCount <= 5 ? work->mCutCount - 1 : 0xa - work->mCutCount;
        PlaySoundEffect(0x44);
    } else if (kind == 7 || kind == 8) {
        anim = work->mCutCount <= 3 ? work->mCutCount - 1 : 3;
        PlaySoundEffect(0x44);
    } else {
        anim = work->mCutCount != 1;
        PlaySoundEffect(0x44);
    }
    piece = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSp10Files, 0, anim, 0);
    params = gCutParams;
    piece->mX = params->mWidth / 2 + 0x68 - params->mSliceWidth * (work->mCutCount - 1);
    piece->mY = gCutParams->mPieceOffsetY + 0x54;
    piece->mPriority = 0x3e - work->mCutCount;
    first = gCutParams;
    SetImagePictureRect(work->mFoodPicture, first->mX, first->mY,
                        (u16) (first->mWidth - first->mSliceWidth * work->mCutCount), first->mHeight);
    second = gCutParams;
    width = second->mSecondWidth;
    if (width == 0) {
        return;
    }
    SetImagePictureRect(work->mSecondFoodPicture, second->mSecondX, second->mSecondY,
                        (u16) (width - second->mSliceWidth * work->mCutCount), second->mSecondHeight);
}

void InitVramPool(s32 pool, s32 count, s32 size) {
    if (gVramPools.mPools[pool]) {
        return;
    }
    gVramPools.mPools[pool] = AllocMemory(count * 0x14, 0, 0x10);
    gVramPools.mPools[pool]->mOffset = 0;
    gVramPools.mPools[pool]->mSize = size;
    gVramPoolBlockCounts[pool] = count;
}

void FreeVramPool(s32 pool) {
    struct VramBlock *blocks;

    blocks = gVramPools.mPools[pool];
    if (!blocks) {
        return;
    }
    FreeMemory(blocks);
    gVramPools.mPools[pool] = NULL;
}

void FreeAllVramPools(void) {
    s32 pool;

    for (pool = 0; pool < 4; pool++) {
        FreeVramPool(pool);
    }
}

struct VramBlock *AllocVramBlock(s32 pool, u32 size) {
    struct VramBlock *block;
    struct VramBlock *rest;

    block = gVramPools.mPools[pool];
    if (block == NULL) {
        OS_Terminate();
    }
    while (TRUE) {
        if (block->mUsed == FALSE) {
            if (block->mSize == size) {
                block->mUsed = TRUE;
                break;
            }
            if (block->mSize > size) {
                rest = FindUnusedVramBlock(pool);
                rest->mPrev = block;
                rest->mNext = block->mNext;
                rest->mOffset = block->mOffset + size;
                rest->mSize = block->mSize - size;
                rest->mUsed = FALSE;
                if (block->mNext != NULL) {
                    block->mNext->mPrev = rest;
                }
                block->mNext = rest;
                block->mSize = size;
                block->mUsed = TRUE;
                break;
            }
        }
        if (block->mNext == NULL) {
            OS_Terminate();
        }
        block = block->mNext;
    }
    return block;
}

struct VramBlock *FindUnusedVramBlock(s32 pool) {
    struct VramBlock *blocks;
    s32 index;

    blocks = gVramPools.mPools[pool];
    for (index = 1; index < gVramPoolBlockCounts[pool]; index++) {
        if (!blocks[index].mPrev) {
            return &blocks[index];
        }
    }
    OS_Terminate();
    return NULL;
}

void FreeVramBlock(struct VramBlock *block) {
    struct VramBlock *next;
    struct VramBlock *after;
    struct VramBlock *prev;
    struct VramBlock *follow;

    block->mUsed = FALSE;
    next = block->mNext;
    if (next && next->mUsed == FALSE) {
        next->mPrev = NULL;
        block->mSize = block->mSize + block->mNext->mSize;
        block->mUsed = FALSE;
        block->mNext = block->mNext->mNext;
        after = block->mNext;
        if (after) {
            after->mPrev = block;
        }
    }
    prev = block->mPrev;
    if (!prev) {
        return;
    }
    if (prev->mUsed != FALSE) {
        return;
    }
    prev->mSize = prev->mSize + block->mSize;
    block->mPrev->mNext = block->mNext;
    follow = block->mNext;
    if (follow) {
        follow->mPrev = block->mPrev;
    }
    block->mPrev = NULL;
}

s32 SeedRandom(s32 seed) {
    gRandomState.mValue = seed;
    gRandomState.mMultiplier = 0x5d588b65;
    gRandomState.mIncrement = 0x269ec3;
    return seed;
}

struct RandomState *GetRandomState(void) {
    return &gRandomState;
}

void LoadFontFiles(s32 screens, struct PictureFiles *files) {
    struct PictureFileNames names = {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}};

    if ((screens & FONT_SCREEN_MAIN) != 0) {
        names.mSource.mTarget = PICTURE_TARGET_MAIN;
        LoadPictureFiles(&names, files);
    } else if ((screens & FONT_SCREEN_SUB) != 0) {
        names.mSource.mTarget = PICTURE_TARGET_SUB;
        LoadPictureFiles(&names, files);
    }
    LoadFontPalette(screens);
}

// Writes a number below 100000 as decimal text; padding 1 adds leading zeros, 2 leading spaces.
void *FormatPaddedNumber(s32 number, s32 padding) {
    s32 rest;
    s32 divisor;
    s32 started;
    s32 digit;
    s32 previous;

    rest = number;
    started = 0;
    divisor = 0x2710;
    MemsetWrapper(gPaddedNumberText, started, 0x10);
    while (TRUE) {
        digit = rest / divisor;
        if (digit == 0) {
            if (divisor == 1 || padding == NUMBER_PAD_ZERO || started == 1) {
                StrcatWrapper(gPaddedNumberText, gNumberChars.mDigits[0]);
            } else if (padding == NUMBER_PAD_SPACE) {
                StrcatWrapper(gPaddedNumberText, gNumberChars.mSpace);
            }
        } else {
            StrcatWrapper(gPaddedNumberText, gNumberChars.mDigits[digit]);
            started = 1;
        }
        rest = rest % divisor;
        if (divisor != 1) {
            previous = divisor;
            divisor = previous / 0xa;
            continue;
        }
        break;
    }
    return gPaddedNumberText;
}

u8 *InitTouchPanel(void) {
    TPCalibrateParam calibration;

    TP_Init();
    if (TP_GetUserInfo(&calibration) == 0) {
        OS_Terminate();
    } else {
        TP_SetCalibrateParam(&calibration);
    }
    gTouchSampling = FALSE;
    return &gTouchSampling;
}

u8 *StartTouchSampling(void) {
    TP_RequestAutoSamplingStartAsync(0, 4, gTouchSampleBuffer, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2) != 0) {
        OS_Terminate();
    }
    gTouchSampling = TRUE;
    return &gTouchSampling;
}

void UpdateTouch(void) {
    TPData sample;

    gTouch.mPrevX = gTouch.mX;
    gTouch.mPrevY = gTouch.mY;
    gTouch.mPrevTouch = gTouch.mTouch;
    gTouch.mPrevValidity = gTouch.mValidity;
    if (gTouchSampling == FALSE) {
        gTouch.mValidity = 0;
        gTouch.mTouch = gTouch.mValidity;
        gTouch.mY = gTouch.mTouch;
        gTouch.mX = gTouch.mY;
        return;
    }
    GetLatestTouchSample(&sample);
    if (sample.mTouch == 0) {
        gTouch.mValidity = 0;
        gTouch.mTouch = gTouch.mValidity;
        gTouch.mY = gTouch.mTouch;
        gTouch.mX = gTouch.mY;
    } else {
        if (sample.mValidity != 0) {
            gTouch.mValidity = 0;
            gTouch.mTouch = gTouch.mValidity;
            gTouch.mY = gTouch.mTouch;
            gTouch.mX = gTouch.mY;
        } else {
            *(TPData *) &gTouch = sample;
        }
    }
    *(TPData *) &gTouch.mPressedX = *(TPData *) &gTouch;
    if (gTouch.mPrevTouch == 1) {
        gTouch.mPressed = 0;
    }
    UpdateTouchMoveBits();
}

struct TouchState *GetTouch(void) {
    return &gTouch;
}

// The touch record whose touch flag is set only on the first frame of a touch.
struct TouchPoint *GetPressedTouch(void) {
    return (struct TouchPoint *) &gTouch.mPressedX;
}

void UpdateTouchMoveBits(void) {
    s32 touched;
    s32 prevX;
    s32 curX;
    s32 prevY;
    s32 curY;

    touched = gTouch.mTouch;
    gTouchMoveBits = 0;
    if (touched == 0) {
        return;
    }
    if (gTouch.mPrevTouch == 0) {
        return;
    }
    if (gTouch.mValidity != 0) {
        return;
    }
    if (gTouch.mPrevValidity != 0) {
        return;
    }
    prevX = gTouch.mPrevX;
    curX = gTouch.mX;
    if (curX > prevX + 1) {
        gTouchMoveBits |= TOUCH_MOVE_X_PLUS;
    } else if (curX < prevX - 1) {
        gTouchMoveBits |= TOUCH_MOVE_X_MINUS;
    }
    prevY = gTouch.mPrevY;
    curY = gTouch.mY;
    if (curY > prevY + 1) {
        gTouchMoveBits |= TOUCH_MOVE_Y_PLUS;
        return;
    }
    if (curY < prevY - 1) {
        gTouchMoveBits |= TOUCH_MOVE_Y_MINUS;
    }
}
