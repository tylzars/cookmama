#include "main/code_0204a7e4.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02049618.h"
#include "main/code_0204a240.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

s16 gPanFryEggVariant;
struct PanFryEggNoteList *gPanFryEggNoteList;

s16 gPanFryEggNoteStates[20];

s16 gPanFryEggNoteCells[8] = {0xb, 0xc, 0xd, 0x10, 0x10, 0x13, 0xf, 0xe};

void PanFryEggPlay(void) {
    struct PanFryEggWork *work;
    s32 step;
    s32 scrollCount;
    s32 note;
    s32 oldHeatLevel;
    s32 isHit;
    s32 sawHeatNote;
    s32 isMissed;
    s32 pressTimer;
    s32 effectCount;
    struct RandomState *random;
    struct RandomState *randomX;
    s32 j;
    s32 effectSlot;
    struct Picture *eggPicture;
    s32 heatLevel;
    s32 flags;
    s32 cookFrames;
    s32 noteIndex;
    s32 spawned;
    s32 iconSlot;
    u32 shiftedScale;
    s32 barSlot;
    s32 scale;
    struct Picture *ingredientPicture;
    struct PanFryEggDropWork *drop;
    s32 halfWidth;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    oldHeatLevel = work->mHeatLevel;
    isHit = FALSE;
    sawHeatNote = FALSE;
    isMissed = FALSE;
    {
        char *eggNames[5] = {"Egg", "Egg", "Egg", "Egg", "Egg"};
        char *ingredientNames[5] = {"Ingredients", "Ingredients", "Ingredients", "Ingredients", "Ingredients"};
        char *chickenRiceNames[5] = {"Chicken Rice", "Chicken Rice", "Chicken Rice", "Chicken Rice", "Chicken Rice"};
        pressTimer = work->mPressTimer;
        if (pressTimer > 0) {
            if (pressTimer == 0xf) {
                StopSound(0x29);
            }
            work->mPressTimer = work->mPressTimer - 1;
        }
        if (work->mPressTimer == 0 && IsPicturePressed(gPanFryEggPictures.mPictures[0], 0) != 0) {
            StopSound(0x29);
            PlaySoundEffect(0x29);
            work->mPressTimer = 0x28;
        }
        if ((work->mFlags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            effectCount = IsPictureDown(gPanFryEggPictures.mPictures[0], 0) != 0 ? 6 : 2;
            for (j = 0; j < effectCount; j++) {
                effectSlot = j + 0x2e;
                if (IsPictureAnimFinished(gPanFryEggPictures.mPictures[effectSlot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        SetPictureAnim(gPanFryEggPictures.mPictures[effectSlot], 6);
                        randomX = GetRandomState();
                        randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                        gPanFryEggPictures.mPictures[effectSlot]->mX =
                            (u16) ((u32) ((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
        if (UpdateHeatKnob(gPanFryEggPictures.mPictures, &work->mHeatLevel, oldHeatLevel, 0x35, 0x3e, 0x3f) == TRUE &&
            (work->mFlags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            if (oldHeatLevel == 0) {
                StopSound(0x26);
            } else if (oldHeatLevel == 1) {
                StopSound(0x27);
            } else {
                StopSound(0x28);
            }
            heatLevel = work->mHeatLevel;
            if (heatLevel == 0) {
                PlaySoundEffect(0x26);
            } else if (heatLevel == 1) {
                PlaySoundEffect(0x27);
            } else {
                PlaySoundEffect(0x28);
            }
        }
        if ((work->mFlags & PANFRYEGG_FLAG_TOSSING) == 0 && gPanFryEggPictures.mPictures[0]->mScaleX == 0x1000) {
            PanFryEggCheckToss();
        }
        if ((work->mFlags & PANFRYEGG_FLAG_DRAGS_ON) != 0) {
            PanFryEggCheckTwoDrags();
        }
        if ((work->mFlags & PANFRYEGG_FLAG_TOSSING) == 0 && IsPicturePressed(gPanFryEggPictures.mPictures[0], 0) != 0) {
            work->mPressFlags |= PANFRYEGG_PRESS_FOOD;
        }
        if ((work->mFlags & PANFRYEGG_FLAG_ADD_DUE) != 0 && GetAndClosePressedButton() == 0) {
            work->mPressFlags |= PANFRYEGG_PRESS_ADD;
        }
        flags = work->mFlags;
        if ((flags & PANFRYEGG_FLAG_HAS_FOOD) != 0 && (flags & PANFRYEGG_FLAG_TOSSING) == 0) {
            if (gPanFryEggPictures.mPictures[0]->mScaleX < 0x1000) {
                gPanFryEggPictures.mPictures[0]->mScaleX += 0xc8;
            }
            if (gPanFryEggPictures.mPictures[0]->mScaleX > 0x1000) {
                gPanFryEggPictures.mPictures[0]->mScaleX = 0x1000;
            }
            cookFrames = work->mCookFrames;
            if (cookFrames < 0xc8) {
                work->mCookFrames = cookFrames + 1;
                if (work->mCookFrames == 0x64) {
                    SetPictureCell(gPanFryEggPictures.mPictures[0], 2);
                }
                if (work->mCookFrames == 0xc8) {
                    SetPictureCell(gPanFryEggPictures.mPictures[0], 3);
                }
            }
        }
        work->mNoteFrames = work->mNoteFrames + 1;
        noteIndex = work->mSpawnedCount;
        if (noteIndex < work->mNoteCount && work->mNoteFrames >= gPanFryEggNoteList->mNotes[(s16) noteIndex].mDelay) {
            gPanFryEggPictures.mPictures[work->mSpawnedCount + 4] = CreatePicture(
                PICTURE_KIND_SUB, &gPanFryEggUp00Files, gPanFryEggNoteCells[gPanFryEggNoteList->mNotes[(s16) noteIndex].mKind], -1, 0);
            PlacePicture(gPanFryEggPictures.mPictures[work->mSpawnedCount + 4], 0xfa, 0xb4, 1);
            gPanFryEggPictures.mPictures[work->mSpawnedCount + 0x18] = CreatePicture(PICTURE_KIND_SUB, &gPanFryEggUp00Files, 9, -1, PICTURE_SCALED);
            PlacePicture(gPanFryEggPictures.mPictures[work->mSpawnedCount + 0x18], 0xfa, 0xb4, 1);
            spawned = work->mSpawnedCount;
            gPanFryEggPictures.mPictures[spawned + 0x18]->mScaleX = gPanFryEggNoteList->mNotes[(s16) spawned].mLength;
            if (gPanFryEggNoteList->mNotes[work->mSpawnedCount].mKind == 3) {
                ShowDisabledButton(0, &gPanFryEggSp00Files, 0xdc, 0x14, 0);
            }
            if (gPanFryEggNoteList->mNotes[work->mSpawnedCount].mKind == 4) {
                ShowDisabledButton(0, &gPanFryEggSp00Files, 0xdc, 0x14, 1);
            }
            work->mSpawnedCount = work->mSpawnedCount + 1;
            work->mNoteFrames = 0;
        }
        scrollCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
        for (step = 0; step < scrollCount; step++) {
            for (note = work->mFirstNoteIndex; note < work->mSpawnedCount; note++) {
                iconSlot = note + 4;
                barSlot = note + 0x18;
                scale = gPanFryEggPictures.mPictures[barSlot]->mScaleX;
                gPanFryEggPictures.mPictures[iconSlot]->mX--;
                shiftedScale = scale << 8;
                halfWidth = shiftedScale >> 0x10;
                gPanFryEggPictures.mPictures[barSlot]->mX--;
                if (gPanFryEggPictures.mPictures[barSlot]->mX - (shiftedScale >> 0x10) - 2 == 0x28) {
                    SetPictureCell(gPanFryEggPictures.mPictures[barSlot], 0xa);
                    if ((u16) (s16) (gPanFryEggNoteList->mNotes[note].mKind - 3) <= 1) {
                        EnableButton(0);
                        work->mFlags |= PANFRYEGG_FLAG_ADD_DUE;
                    }
                    if (gPanFryEggNoteList->mNotes[note].mKind == 6) {
                        PlacePicture(gPanFryEggPictures.mTossGuidePicture, 0x94, 0x8f, 1);
                    }
                    if (gPanFryEggNoteList->mNotes[note].mKind == 7) {
                        ShowYajiAnim0(0x80, 0x47);
                    }
                }
                if (gPanFryEggNoteStates[note] == 0) {
                    if (gPanFryEggPictures.mPictures[barSlot]->mX - halfWidth - 2 <= 0x28 &&
                        halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX >= 0x28) {
                        switch (gPanFryEggNoteList->mNotes[note].mKind) {
                            case 7:
                                if ((work->mPressFlags & PANFRYEGG_PRESS_FOOD) != 0) {
                                    SetYajiState(YAJI_STATE_HIDE2);
                                    isHit = TRUE;
                                }
                                break;
                            case 6:
                                if ((work->mFlags & PANFRYEGG_FLAG_TOSSING) != 0) {
                                    SetPictureAnim(gPanFryEggPictures.mPictures[0], 2);
                                    isHit = TRUE;
                                    work->mFlags ^= PANFRYEGG_FLAG_SHORT_TOSS;
                                    gPanFryEggPictures.mTossGuidePicture->mX = -0x32;
                                }
                                break;
                            case 3:
                                if ((work->mPressFlags & PANFRYEGG_PRESS_ADD) != 0) {
                                    SetPictureCell(gPanFryEggPictures.mDropPicture, 3);
                                    eggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggSp00Files, -1, 1, 0);
                                    gPanFryEggPictures.mDropSourcePicture = eggPicture;
                                    PlacePicture(eggPicture, 0x94, 0, 0xb);
                                    drop = (struct PanFryEggDropWork *) AddTask(AdvancePanFryEggDrop, 0x15);
                                    drop->mFlags = &work->mFlags;
                                    drop->mLandAnimStarted = FALSE;
                                    drop->mHasLandAnim = FALSE;
                                    drop->mHeatLevel = &work->mHeatLevel;
                                    ShowCaption((u8 *) eggNames[GetLanguage()]);
                                    isHit = TRUE;
                                }
                                break;
                            case 4:
                                if ((work->mPressFlags & PANFRYEGG_PRESS_ADD) != 0) {
                                    SetPictureCell(gPanFryEggPictures.mDropPicture, 0xd);
                                    ingredientPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggSp00Files, -1, 1, 0);
                                    gPanFryEggPictures.mDropSourcePicture = ingredientPicture;
                                    PlacePicture(ingredientPicture, 0x94, 0, 0xb);
                                    drop = (struct PanFryEggDropWork *) AddTask(AdvancePanFryEggDrop, 0x15);
                                    drop->mFlags = &work->mFlags;
                                    drop->mLandAnimStarted = FALSE;
                                    drop->mHasLandAnim = TRUE;
                                    if (gPanFryEggVariant == 0) {
                                        ShowCaption((u8 *) ingredientNames[GetLanguage()]);
                                    } else {
                                        ShowCaption((u8 *) chickenRiceNames[GetLanguage()]);
                                    }
                                    isHit = TRUE;
                                }
                                break;
                            case 5:
                                if ((work->mFlags & PANFRYEGG_FLAG_DRAGS_ON) == 0) {
                                    PlacePicture(gPanFryEggPictures.mDragPicture, gPanFryEggPictures.mPictures[0]->mX,
                                                 (s16) (gPanFryEggPictures.mPictures[0]->mY - 0x1e),
                                                 (s16) (gPanFryEggPictures.mPictures[0]->mPriority - 1));
                                    work->mFlags |= PANFRYEGG_FLAG_DRAGS_ON;
                                }
                                if ((work->mFlags & PANFRYEGG_FLAG_DRAGGED_UP) != 0) {
                                    isHit = TRUE;
                                }
                                break;
                            case 2:
                                if (work->mHeatLevel == 0) {
                                    isHit = TRUE;
                                }
                                work->mTargetHeatLevel = 0;
                                break;
                            case 1:
                                if (work->mHeatLevel == 1) {
                                    isHit = TRUE;
                                }
                                work->mTargetHeatLevel = 1;
                                break;
                            case 0:
                                if (work->mHeatLevel == 2) {
                                    isHit = TRUE;
                                }
                                work->mTargetHeatLevel = 2;
                                break;
                        }
                        if (isHit == TRUE) {
                            gPanFryEggNoteStates[note] = PANFRYEGG_NOTE_HIT;
                            SetPictureAnim(gPanFryEggPictures.mJudgePicture, 1);
                            PlaySoundEffect(8);
                        }
                        if ((u16) gPanFryEggNoteList->mNotes[note].mKind <= 2) {
                            sawHeatNote = TRUE;
                        }
                    }
                }
                if (halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX == 0x28) {
                    SetPictureCell(gPanFryEggPictures.mPictures[barSlot], 9);
                    if (gPanFryEggNoteList->mNotes[note].mKind == 7) {
                        SetYajiState(YAJI_STATE_HIDE2);
                    }
                    if ((work->mFlags & PANFRYEGG_FLAG_ADD_DUE) != 0) {
                        work->mFlags &= 0xff7f;
                    }
                }
                if (gPanFryEggNoteStates[note] == 0 && halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX < 0x28) {
                    isMissed = TRUE;
                    gPanFryEggNoteStates[note] = PANFRYEGG_NOTE_PASSED;
                    work->mFlags |= PANFRYEGG_FLAG_MISTAKE;
                    SetPictureAnim(gPanFryEggPictures.mJudgePicture, 2);
                    PlaySoundEffect(0xa);
                    if ((u16) (s16) (gPanFryEggNoteList->mNotes[note].mKind - 3) <= 3) {
                        RecordStepResultWrapper(2);
                        work->mUpdateCallback = PanFryEggWaitEnd;
                        return;
                    }
                }
                if (halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX <= -0x50) {
                    FreePictureAndClearPointer((struct Picture **) &gPanFryEggPictures.mPictures[iconSlot]);
                    FreePictureAndClearPointer((struct Picture **) &gPanFryEggPictures.mPictures[barSlot]);
                    work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                    if (work->mFirstNoteIndex >= work->mNoteCount) {
                        RecordStepResultWrapper((work->mFlags & PANFRYEGG_FLAG_MISTAKE) != 0 ? 1 : 0);
                        work->mFlags |= PANFRYEGG_FLAG_FINISHED;
                        work->mUpdateCallback = PanFryEggWaitEnd;
                        return;
                    }
                }
            }
        }
        if (scrollCount <= 0) {
            return;
        }
        if (sawHeatNote == FALSE && work->mTargetHeatLevel != work->mHeatLevel) {
            work->mFlags |= PANFRYEGG_FLAG_MISTAKE;
            if (gPanFryEggPictures.mWrongHeatPicture->mX == -0x32 && isMissed == FALSE) {
                StopSound(0xa);
                PlaySoundEffect(0xa);
            }
            gPanFryEggPictures.mWrongHeatPicture->mX = 0xb4;
        } else {
            gPanFryEggPictures.mWrongHeatPicture->mX = -0x32;
        }
        work->mPressFlags = 0;
    }
}
