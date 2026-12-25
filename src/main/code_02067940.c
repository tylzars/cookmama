#include "fixed_arctangent.h"
#include "main/code_02067940.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02066cf4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

// SauteTossWork.mState: the drag of the pan handle.
#define SAUTE_TOSS_STATE_IDLE 0
#define SAUTE_TOSS_STATE_HELD 1
#define SAUTE_TOSS_STATE_RAISED 2
#define SAUTE_TOSS_STATE_ADDING 3
#define SAUTE_TOSS_STATE_TOSSING 4
void (*gSauteTossNextScene)();
s32 gSauteTossRecipeIndex;
struct SauteTossRecipe *gSauteTossRecipe;
struct PictureFiles gSauteTossKsp00Files;
struct PictureFiles gSauteTossSp10Files[1];

char *gSauteTossAddNames[5][12][2] = {
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
    {
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Curry powder"},
        {"Ketchup", "FALSE"},
        {"Ketchup", "FALSE"},
        {"Salt & Pepper", "FALSE"},
        {"FALSE", "FALSE"},
        {"Chili sauce", "Potato starch"},
        {"Wine", "Tomato puree"},
        {"FALSE", "FALSE"},
        {"FALSE", "FALSE"},
        {"Salt & Pepper", "Soy sauce"},
        {"Salt & Pepper", "Soy sauce"},
    },
};

void SauteTossCreatePictures(void) {
    struct SauteTossWork *work = GetCurrentTask();
    s32 i;
    s32 leftIndex;
    s32 rightIndex;
    s32 anim;
    s32 offsetX;
    s32 y;
    s16 offsetsX[3] = {0xe, 0x20, 0xe};
    s16 positionsY[3] = {0x77, 0x63, 0x6c};
    s32 anims[3] = {8, 11, 13};

    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossKsp00Files, 2, -1, 0);
    work->mPictures[0]->mX = 0x80;
    work->mPictures[0]->mY = 0x48;
    work->mPictures[0]->mPriority = 0x32;
    work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossKsp00Files, 5, -1, 0);
    work->mPictures[1]->mX = 0x80;
    work->mPictures[1]->mY = 0x48;
    work->mPictures[1]->mPriority = 0x2d;
    work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, gSauteTossSp00Files, 0, 2, 0);
    work->mPictures[2]->mX = 0x80;
    work->mPictures[2]->mY = 0x48;
    work->mPictures[2]->mPriority = 0x2b;
    work->mPictures[3] = CreatePicture(PICTURE_KIND_3D_CELL, gSauteTossSp10Files, 0, -1, 0);
    work->mPictures[3]->mX = 0x80;
    work->mPictures[3]->mY = 0x40;
    work->mPictures[3]->mPriority = 0x1e;
    for (i = 0, leftIndex = 4, rightIndex = 5; i < 3; i++) {
        anim = anims[i];
        work->mPictures[leftIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossKsp00Files, 0, anim, PICTURE_FLIP_X);
        offsetX = offsetsX[i];
        work->mPictures[leftIndex]->mX = 0x80 - offsetX;
        y = positionsY[i];
        work->mPictures[leftIndex]->mY = y;
        work->mPictures[leftIndex]->mPriority = i == 0 ? 0x28 : 0x37;
        work->mPictures[rightIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossKsp00Files, 0, anim, 0);
        work->mPictures[rightIndex]->mX = offsetX + 0x80;
        work->mPictures[rightIndex]->mY = y;
        work->mPictures[rightIndex]->mPriority = i == 0 ? 0x28 : 0x37;
        leftIndex += 2;
        rightIndex += 2;
    }
}

void SauteTossWaitStart(void) {
    struct SauteTossWork *work;
    s32 i;
    s32 y;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x27);
    ShowYaji(0x80, 0x88, 0, 0);
    i = 0;
    y = 0x20;
    do {
        if (gSauteTossRecipe->mAdds[i].mKind != 0) {
            ShowDisabledButton(i, gSauteTossSp00Files, 0xe0, y, i);
            work->mAddsRemaining++;
        }
        i++;
        y += 0x30;
    } while (i < 2);
    work->mUpdateCallback = SauteTossPlay;
}

void SauteTossPlay(void) {
    struct SauteTossWork *work;
    struct TouchState *touch;
    u32 touchX;
    s32 state;
    u32 touchY;
    s32 moveY;
    s32 cookFrames;
    s32 changedFrames;
    s32 newState;
    s32 endFrames;
    s32 liftFrames;
    s32 angle;
    s32 lift;
    s32 pressed;
    struct SauteTossAddWork *addTask;
    s32 puffFrames;
    s32 frames;
    s32 fullFrames;
    s32 newFrames;
    s32 cellFrames;
    s32 changedCellFrames;

    work = GetCurrentTask();
    touch = GetTouch();
    if (touch->mTouch == 1) {
        touchX = touch->mX;
        if (touchX >= 0x60 && touchX <= 0xa0) {
            state = work->mState;
            if (state == SAUTE_TOSS_STATE_IDLE) {
                touchY = touch->mY;
                if (touchY >= 0x60 && touchY <= 0xb8) {
                    SetYajiState(YAJI_STATE_HIDE2);
                    work->mState = SAUTE_TOSS_STATE_HELD;
                }
            } else {
                moveY = touch->mY - work->mPrevTouchY;
                if (state == SAUTE_TOSS_STATE_HELD) {
                    if (moveY <= -2) {
                        work->mState = SAUTE_TOSS_STATE_RAISED;
                    }
                } else if (state == SAUTE_TOSS_STATE_RAISED && moveY >= 2) {
                    work->mState = SAUTE_TOSS_STATE_TOSSING;
                    if (work->mFoodChanged != TRUE) {
                        cookFrames = work->mCookFrames;
                        SetPictureAnim(work->mPictures[3], cookFrames / 0xf0);
                    } else {
                        changedFrames = work->mCookFrames;
                        SetPictureAnim(work->mPictures[3], changedFrames / 0xf0 + 4);
                    }
                    PlaySoundEffect(0x2b);
                }
            }
            work->mPrevTouchY = touch->mY;
        }
    } else if ((u32) (work->mState - SAUTE_TOSS_STATE_HELD) <= 1) {
        SetYajiState(YAJI_STATE_BLINK_LATER);
        work->mState = SAUTE_TOSS_STATE_IDLE;
    }
    newState = work->mState;
    if (newState == SAUTE_TOSS_STATE_TOSSING) {
        if (IsPictureAnimFinished(work->mPictures[3]) == TRUE) {
            endFrames = work->mCookFrames;
            SauteTossSpawnPuffs(-(endFrames / 0xf0));
            PlaySoundEffect(0x29);
            SetYajiState(YAJI_STATE_BLINK_LATER);
            work->mState = SAUTE_TOSS_STATE_IDLE;
            work->mStateFrames = 0;
            return;
        }
        liftFrames = work->mStateFrames;
        if (liftFrames >= 0xa) {
            return;
        }
        work->mStateFrames = liftFrames + 1;
        angle = work->mStateFrames << 0xf;
        lift = FX_SinIdx(angle / 0xa) * 0x18;
        work->mPictures[2]->mY = 0x48 - lift / 0x1000;
        work->mPictures[1]->mY = work->mPictures[2]->mY;
        work->mPictures[0]->mY = work->mPictures[1]->mY;
        work->mPictures[3]->mY = work->mPictures[0]->mY - 8;
        return;
    }
    if (newState == SAUTE_TOSS_STATE_ADDING) {
        return;
    }
    pressed = GetAndClosePressedButton();
    if (pressed != -1) {
        ShowCaptionAt((u8 *) gSauteTossAddNames[GetLanguage()][gSauteTossRecipeIndex][pressed], 0x80);
        SetYajiState(YAJI_STATE_HIDE2);
        addTask = (struct SauteTossAddWork *) AddTask(SauteTossAddInit, 0x11);
        addTask->mWork = work;
        addTask->mIndex = pressed;
        work->mState = SAUTE_TOSS_STATE_ADDING;
        work->mAddsRemaining = work->mAddsRemaining - 1;
    } else {
        puffFrames = work->mCookFrames;
        SauteTossSpawnPuffs(puffFrames / 0xf0);
        frames = work->mCookFrames;
        if (frames < 0x2d0) {
            work->mCookFrames = frames + 1;
            if (work->mCookFrames == 0x2d0) {
                CloseButton(0);
                CloseButton(1);
                fullFrames = work->mCookFrames;
                SauteTossSpawnPuffs(-(fullFrames / 0xf0));
                SetYajiState(YAJI_STATE_HIDE2);
            }
            newFrames = work->mCookFrames;
            if (newFrames % 0xf0 == 0) {
                if (newFrames / 0xf0 == 1) {
                    EnableButton(0);
                    EnableButton(1);
                }
                FreePictureAnim(work->mPictures[3]);
                if (work->mFoodChanged != TRUE) {
                    cellFrames = work->mCookFrames * 0xa;
                    SetPictureCell(work->mPictures[3], cellFrames / 0xf0);
                } else {
                    changedCellFrames = work->mCookFrames * 0xa;
                    SetPictureCell(work->mPictures[3], changedCellFrames / 0xf0 + 0x28);
                }
            }
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mCookFrames != 0x2d0) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SauteTossWaitEnd;
}

void SauteTossWaitEnd(void) {
    struct SauteTossWork *work;
    s32 cookFrames;
    s32 level;
    s32 endFrames;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        if (work->mAddsRemaining == 0) {
            cookFrames = work->mCookFrames;
            level = cookFrames / 0xf0;
            if (level == 1) {
                RecordStepResult(0);
            } else if (level != 3) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        } else {
            RecordStepResult(2);
        }
    }
    endFrames = work->mCookFrames;
    SauteTossSpawnPuffs(endFrames / 0xf0);
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gSauteTossNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

static inline u16 SauteTossRandomBelow(struct RandomState *random, u16 bound) {
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return (u32) ((random->mValue >> 0x10) * bound) >> 0x10;
}

void SauteTossSpawnPuffs(s32 amount) {
    s32 level;
    struct SauteTossWork *work;
    struct Picture *puff;
    s32 anim;
    s32 i;
    s32 priority;
    s32 cell;
    s32 count;

    level = amount;
    work = GetCurrentTask();
    if (level == 0) {
        return;
    }
    if (level > 0) {
        if (SauteTossRandomBelow(GetRandomState(), 0x14) != 0) {
            return;
        }
        count = 1;
    } else {
        level *= -1;
        count = 5;
    }
    if (level == 3) {
        anim = 7;
    } else {
        anim = 6;
    }
    i = 0;
    if (count <= 0) {
        return;
    }
    priority = 0;
    cell = 0;
    do {
        puff = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteTossKsp00Files, cell, anim, PICTURE_FREE_AT_END);
        puff->mX = work->mPictures[3]->mX - ((u32) work->mPictures[3]->mWidth >> 1) +
                   SauteTossRandomBelow(GetRandomState(), work->mPictures[3]->mWidth);
        puff->mY = work->mPictures[3]->mY - ((u32) work->mPictures[3]->mHeight >> 1) +
                   SauteTossRandomBelow(GetRandomState(), work->mPictures[3]->mHeight);
        i++;
        puff->mPriority = priority;
    } while (i < count);
}

void SauteTossAddInit(void) {
    struct SauteTossAddWork *work;
    s32 index;

    work = GetCurrentTask();
    index = work->mIndex;
    if (gSauteTossRecipe->mAdds[index].mKind == 2) {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gSauteTossSp00Files, 0, 1, 0);
        work->mPicture->mX = 0x80;
        work->mPicture->mY = 0x48;
        work->mPicture->mPriority = 0x14;
    } else {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gSauteTossSp00Files, index + 2, -1, 0);
        work->mPicture->mX = 0x80;
        work->mPicture->mY = -0x10;
        work->mPicture->mPriority = 0x14;
        PlaySoundEffect(0x19);
    }
    work->mUpdateCallback = AdvanceSauteTossAdd;
}

void AdvanceSauteTossAdd(void) {
    struct SauteTossAddWork *work;
    s32 frames;
    s32 drop;
    struct SauteTossWork *playWork;
    s32 cookFrames;
    s32 changedFrames;
    struct SauteTossWork *changedWork;
    s32 newFrames;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        if (gSauteTossRecipe->mAdds[work->mIndex].mKind == 2) {
            return;
        }
        drop = FX_CosIdx((frames << 0xe) / 0x1e) * 0x58;
        work->mPicture->mY = 0x48 - drop / 0x1000;
        return;
    }
    if (gSauteTossRecipe->mAdds[work->mIndex].mChangesFood == 0) {
        playWork = work->mWork;
        if (playWork->mFoodChanged != TRUE) {
            cookFrames = playWork->mCookFrames;
            SetPictureAnim(playWork->mPictures[3], cookFrames / 0xf0);
        } else {
            changedFrames = playWork->mCookFrames;
            SetPictureAnim(playWork->mPictures[3], changedFrames / 0xf0 + 4);
        }
    } else {
        changedWork = work->mWork;
        newFrames = changedWork->mCookFrames;
        SetPictureAnim(changedWork->mPictures[3], newFrames / 0xf0 + 7);
        work->mWork->mFoodChanged = TRUE;
    }
    FreePictureAndClearPointer(&work->mPicture);
    if (gSauteTossRecipe->mAdds[work->mIndex].mKind != 3) {
        work->mRemoveRequested = TRUE;
    } else {
        SauteTossCreateFadePicture();
        work->mUpdateCallback = AdvanceSauteTossFadeOut;
        work->mIndex = 0;
        work->mStateFrames = 0;
    }
    work->mWork->mState = SAUTE_TOSS_STATE_TOSSING;
}
