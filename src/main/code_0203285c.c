#include "main/code_0203285c.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "main/code_020335b0.h"

void StewCheckStir(void) {
    struct StewWork *work;
    struct TouchState *touch;
    s32 flags;
    s32 held;
    s32 *flagsPtr;
    s32 sideFlags;
    s32 sideBit;
    s32 leftX;
    s32 touchX;
    s32 rightX;
    s32 rereadTouchX;
    s32 newFlags;
    s32 swiped;
    s32 i;
    s32 set;
    struct RandomState *random;

    work = GetCurrentTask();
    touch = GetTouch();
    if (IsPictureDown((*(struct Unk0203285cU *) gStewPictures).mStirPicture, 0) != 0) {
        work->mFlags = work->mFlags | STEW_FLAG_STIR_HELD;
    }
    flags = work->mFlags;
    held = flags & STEW_FLAG_STIR_HELD;
    if (held == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        flagsPtr = &work->mFlags;
        work->mFlags = flags & 0xffdf;
        if ((work->mFlags & STEW_FLAG_SWIPED) != 0) {
            *flagsPtr = *flagsPtr & 0xfffd;
        }
        sideFlags = work->mFlags;
        sideBit = sideFlags & STEW_FLAG_SWIPED;
        if (sideBit != 0) {
            sideBit = sideFlags & 0xfffd;
            work->mFlags = sideBit;
        }
        return;
    }
    leftX = (*(struct Unk0203285cU *) gStewPictures).mStirPicture->mX - 3;
    touchX = touch->mX;
    if (touchX <= leftX) {
        work->mFlags = flags | STEW_FLAG_SWIPED;
    }
    rightX = (*(struct Unk0203285cU *) gStewPictures).mStirPicture->mX + 3;
    rereadTouchX = touch->mX;
    if (rereadTouchX >= rightX) {
        work->mFlags = work->mFlags | STEW_FLAG_SWIPED;
    }
    newFlags = work->mFlags;
    swiped = newFlags & STEW_FLAG_SWIPED;
    if (swiped == 0) {
        return;
    }
    if (swiped == 0) {
        return;
    }
    work->mFlags = newFlags & 0xffdf;
    work->mFlags = work->mFlags & 0xfffd;
    work->mFlags = work->mFlags & 0xfffd;
    work->mFlags = work->mFlags | STEW_FLAG_STIRRING;
    PlaySoundEffect(0x3c);
    SetPictureAnim((*(struct Unk0203285cU *) gStewPictures).mStirPicture, 0);
    (*(struct Unk0203285cU *) gStewPictures).mStirPicture->mPriority = 4;
    ((struct Unk020327f8Z *) AddTask(AdvanceStewStir, 0x15))->mStirFrames = 0;
    for (i = 0; i < work->mShownSetCount * 3; i++) {
        set = i / 3 + gStewRecipe->mFirstIngredient;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        SetPictureAnim((*(struct Unk0203285cU *) gStewPictures).mPictures[i + 0x3f],
                       set * 3 + 0xb + (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10));
    }
}
