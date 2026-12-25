#include "main/code_0204028c.h"
#include "code_02003d08.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203fac4.h"
#include "main/code_02053080.h"
#define COOK_AMOUNT_DRAGGING 1
#define COOK_AMOUNT_SECOND_ANIM 2
#define COOK_AMOUNT_SWITCHED_ON 4
#define COOK_AMOUNT_TOLD 8
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

s32 gCookAmountPieceCounts[2] = {0xa, 5};
struct StageProgress *gCookAmountStage;
s16 gCookAmountPieceInPan[10];
struct Unk0210bc6c *gCookAmountPictures[0x20];
struct PictureFiles gCookAmountKsp00Files;

char gCookAmountFriedFormat[8] = "%s : %s";
char gCookAmountAnswerFormat[8] = "%s : %s";
char gCookAmountNextText[32];

void CookAmountShowAmounts(void) {
    struct CookAmountTextWork *work = GetCurrentTask();
    s32 i;
    char *texts[5][5] = {
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0}, {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0}, {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
        {"%n #for Papa", "%n #for you", "to ?", "to ?", 0},
    };
    char *closing[5] = {"Cook for $everyone!", "Cook for $everyone!", "Cook for $everyone!", "Cook for $everyone!",
                        "Cook for $everyone!"};

    func_020537c4(gCookAmountNextText, 0x20, 0x20);
    work->mTextFrames = work->mTextFrames + 1;
    for (i = 1; i < work->mAmountCount; i++) {
        if (work->mTextFrames == i * 0x64) {
            func_020537ac(gCookAmountNextText, texts[GetLanguage()][i - 1]);
            InsertNumber((char *) gCookAmountNextText, work->mAmounts[i]);
            SetBubbleText(gCookAmountNextText);
            return;
        }
    }
    if (work->mTextFrames == work->mAmountCount * 0x64) {
        SetBubbleText(closing[GetLanguage()]);
    }
    if (work->mTextFrames != (work->mAmountCount + 1) * 0x64) {
        return;
    }
    HideBubble();
    ShowYajiAnim0(0x14, 0x96);
    *work->mFlagsPtr |= COOK_AMOUNT_TOLD;
    work->mRemoveRequested = TRUE;
}

void CookAmountPlay(void) {
    struct Unk020408f4Z *work;
    struct TouchState *touch;
    s32 flags;
    s32 i;
    s32 index;
    s32 dragged;
    struct Unk0210bc6c *piece;
    s32 held;
    s32 column;
    struct Unk0210bc6c *added;
    s32 k;

    work = GetCurrentTask();
    touch = GetTouch();
    flags = work->mFlags;
    if ((flags & COOK_AMOUNT_TOLD) == 0) {
        return;
    }
    if ((flags & COOK_AMOUNT_DRAGGING) == 0) {
        for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
            index = i + 1;
            if (IsPicturePressed(gCookAmountPictures[index], 0) != 0) {
                PlaySoundEffect(0xb);
                work->mDraggedIndex = i;
                work->mFlags = work->mFlags | COOK_AMOUNT_DRAGGING;
                gCookAmountPictures[index]->mPriority = 0;
                return;
            }
        }
    } else {
        dragged = work->mDraggedIndex + 1;
        if (touch->mTouch != 1) {
            work->mFlags = flags & 0xfffe;
            piece = gCookAmountPictures[dragged];
            if (CookAmountIsInPan(piece->mX, piece->mY) == 0) {
                held = work->mDraggedIndex;
                column = held % 5;
                PlacePicture(gCookAmountPictures[held + 1], (held / 5 << 4) + 0xe1 - (column << 1),
                             0x84 - (column << 4), 1);
                gCookAmountPieceInPan[work->mDraggedIndex] = 0;
                return;
            }
            gCookAmountPieceInPan[work->mDraggedIndex] = 1;
            gCookAmountPictures[work->mDraggedIndex + 1]->mPriority = 5;
            SetPicturePrioritiesByY(gCookAmountPictures, gCookAmountPieceCounts[gCookAmountVariant], 1, 5);
            PlaySoundEffect(0x29);
            return;
        }
        gCookAmountPictures[dragged]->mX = touch->mX;
        gCookAmountPictures[dragged]->mY = touch->mY;
    }
    if (IsNearPicturePressed(gCookAmountPictures[0x1b], 0xc, 0xc) == FALSE) {
        return;
    }
    SetPictureCell(gCookAmountPictures[0x1b], 0x14);
    work->mFlags = work->mFlags | COOK_AMOUNT_SWITCHED_ON;
    SetYajiState(2);
    StopSound(0x26);
    PlaySoundEffect(0x38);
    PlaySoundEffect(0x28);
    if (gCookAmountVariant == 0) {
        work->mUpdateCallback = CookAmountWaitSwitchAnims;
        added = CreatePicture(1, &gCookAmountSp00Files, -1, 0, 0);
        gCookAmountPictures[0x17] = added;
        PlacePicture(added, 0x77, 0x14, 1);
    } else {
        gCookAmountPictures[0x1a]->mPriority = 3;
        work->mUpdateCallback = CookAmountCloseLid;
    }
    k = 0;
    work->mStateFrames = k;
    do {
        if (k < 2) {
            SetPictureAnim(gCookAmountPictures[k + 0x13], 8);
        } else {
            SetPictureAnim(gCookAmountPictures[k + 0x13], 0xb);
        }
        k++;
    } while (k < 4);
}

void CookAmountWaitSwitchAnims(void) {
    struct Unk020408f4Z *work;
    struct Unk0210bc6c *added;
    struct Unk0210bc6c *reference;

    work = GetCurrentTask();
    if ((work->mFlags & COOK_AMOUNT_SECOND_ANIM) == 0) {
        if (IsPictureAnimFinished(gCookAmountPictures[0x17]) == 0) {
            return;
        }
        added = CreatePicture(1, &gCookAmountSp01Files, -1, 0, 8);
        reference = gCookAmountPictures[0x1f];
        gCookAmountPictures[0xb] = added;
        PlacePicture(added, 0x59, 0x3b, reference->mPriority - 1);
        PlaySoundEffect(0x29);
        work->mFlags = work->mFlags | COOK_AMOUNT_SECOND_ANIM;
        return;
    }
    if (IsPictureAnimFinished(gCookAmountPictures[0xb]) == 0) {
        return;
    }
    gCookAmountPictures[0x1a]->mPriority = 3;
    FreePictureAndClearPointer(&gCookAmountPictures[0x17]);
    work->mUpdateCallback = CookAmountCloseLid;
}

void CookAmountCloseLid(void) {
    struct Unk020408f4Z *work;
    s32 panX;
    struct Unk0210bc6c *lid;
    s32 lidX;
    struct Unk0210bc6c *moved;
    s32 frames;
    struct Unk0210bc6c *added;

    work = GetCurrentTask();
    panX = gCookAmountPictures[0x12]->mX;
    lid = gCookAmountPictures[0x1a];
    lidX = lid->mX;
    if (lidX > panX) {
        lid->mX = lidX - 5;
    } else {
        lid->mX = panX;
    }
    moved = gCookAmountPictures[0x1a];
    frames = work->mStateFrames;
    moved->mY = moved->mY + (frames / 2 - 0xa);
    work->mStateFrames = work->mStateFrames + 1;
    if (gCookAmountPictures[0x1a]->mY < 0x31) {
        return;
    }
    if (gCookAmountVariant == 0) {
        added = CreatePicture(1, &gCookAmountSp00Files, -1, 5, 0);
        gCookAmountPictures[0] = added;
        PlacePicture(added, 0x59, 0x36, 1);
    }
    work->mStateFrames = 0;
    work->mUpdateCallback = CookAmountFry;
}

void CookAmountFry(void) {
    s32 j;
    struct Unk020408f4Z *work;
    s32 frames;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames >= 0x12c) {
        work->mStateFrames = 0;
        if (gCookAmountVariant == 0) {
            FreePictureAndClearPointer(&gCookAmountPictures[0xb]);
            SetPictureAnim(gCookAmountPictures[0], 6);
            gCookAmountPictures[0]->mPriority = gCookAmountPictures[0x1f]->mPriority - 1;
        } else {
            gCookAmountPictures[0] = CreatePicture(1, &gCookAmountSp00Files, -1, 6, 0);
            PlacePicture(gCookAmountPictures[0], 0x59, 0x36, gCookAmountPictures[0x1f]->mPriority - 1);
        }
        for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
            if (gCookAmountPieceInPan[i] == 1) {
                SetPictureCell(gCookAmountPictures[i + 1], 1);
            }
        }
        for (j = 0; j < 4; j++) {
            FreePictureAndClearPointer((&gCookAmountPictures[j + 0x13]));
        }
        work->mUpdateCallback = CookAmountShowResult;
        PlaySoundEffect(0x37);
        return;
    }
    if (frames % 0x64 != 0) {
        return;
    }
    if (gCookAmountVariant != 0) {
        return;
    }
    SetPictureAnim(gCookAmountPictures[0], 5 - frames / 0x64);
    gCookAmountPictures[0xb]->mAlpha -= 0xc;
}

void CookAmountShowResult(void) {
    struct Unk020408f4Z *work = GetCurrentTask();
    s32 i;
    s32 result;
    s32 miss;
    char text[64];
    char *friedLabels[5] = {"No. fried", "No. fried", "No. fried", "No. fried", "No. fried"};
    s16 wanted = 0;
    s16 inPan = 0;
    char *answerLabels[5] = {"Answer", "Answer", "Answer", "Answer", "Answer"};

    gCookAmountPictures[0x1a]->mY -= 2;
    if (gCookAmountPictures[0x1a]->mY >= -0x32) {
        return;
    }
    for (i = 0; i < work->mAmountCount; i++) {
        wanted += work->mAmounts[i];
    }
    for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
        if (gCookAmountPieceInPan[i] == 1) {
            inPan++;
        }
    }
    if (inPan == wanted) {
        result = 0;
        if (gCookAmountStage->mStageCount - 1 <= gCookAmountStage->mStageIndex) {
            gCookAmountStage->mOutcome = 2;
        }
    } else {
        miss = inPan - wanted;
        if (miss < 0) {
            miss = -miss;
        }
        if (miss == 1) {
            result = 1;
            gCookAmountStage->mOutcome = result;
        } else {
            result = 2;
            gCookAmountStage->mOutcome = 1;
        }
    }
    gCookAmountPictures[0x1d] = CreatePicture(1, &gCookAmountKsp00Files, 7, -1, 0);
    PlacePicture(gCookAmountPictures[0x1d], 0x80, 0x63, 1);
    OS_SPrintf(text, gCookAmountFriedFormat, friedLabels[GetLanguage()], BuildNumberString(inPan));
    CreateText(3, 0x80, 0x63, 0, &gCookAmountMainFontFiles, (u8 *) text, -1, 0x10, 1);
    gCookAmountPictures[0x1e] = CreatePicture(1, &gCookAmountKsp00Files, 7, -1, 0);
    PlacePicture(gCookAmountPictures[0x1e], 0x80, 0x81, 1);
    OS_SPrintf(text, gCookAmountAnswerFormat, answerLabels[GetLanguage()], BuildNumberString(wanted));
    CreateText(3, 0x80, 0x81, 0, &gCookAmountMainFontFiles, (u8 *) text, -1, 0x10, 1);
    RecordStepResultWrapper(result);
    work->mUpdateCallback = CookAmountWaitEnd;
}
