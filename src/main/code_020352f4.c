#include "main/code_020352f4.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da04.h"
#include "main/code_0206d580.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

struct PanFryRecipe *gPanFryRecipe;

struct PanFryNoteList *gPanFryNoteList;
s16 gPanFryNoteStates[20];
struct PictureFiles gPanFryIc01Files;
struct PictureFiles gPanFryUp00Files;

u8 *gPanFryIngredientNames[5][12][5] = {
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
    {
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Egg", (u8 *) "Water", 0, 0, 0},
        {(u8 *) "Egg sunny side-up", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "Wine", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Crab and egg", (u8 *) "", 0, 0, 0},
        {(u8 *) "", (u8 *) "", 0, 0, 0},
        {(u8 *) "Seeds", (u8 *) "", 0, 0, 0},
        {(u8 *) "Tomato puree", (u8 *) "", 0, 0, 0},
    },
};

s16 gPanFryNoteDelays[6] = {0xfa, 0xc8, 0x50, 0x42, 0x3a, 0x2d};
s16 gPanFryNoteCells[12] = {0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 0x10, 0x17, 0x10, 0x10, 0x10, 0x10};

void PanFryPlay(void) {
    struct PanFryWork *work;
    s32 step;
    s32 stepCount;
    s32 isHit;
    s32 sawHeatNote;
    s32 isMissed;
    s32 prevLevel;
    struct CookingState *cooking;
    s32 bubbleCount;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    s32 level;
    s32 flags;
    s32 pressTimer;
    s32 interval;
    s32 frames;
    s32 stage;
    s32 next;
    s32 index;
    s32 isAdd;
    s32 buttonId;
    s32 note;
    s32 iconSlot;
    s32 barSlot;
    s32 scaleX;
    u32 scaled;
    s32 halfLength;
    s32 tossCount;
    struct Picture *panDropPicture;
    struct Picture *addedPicture;
    s32 kind;
    struct Unk02035084W *dropWork;
    s32 missedKind;
    s32 result;
    struct StageProgress *progress;
    s32 addFlags;
    s32 pressFlags;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    isHit = 0;
    sawHeatNote = 0;
    isMissed = 0;
    prevLevel = work->mHeatLevel;
    cooking = GetCooking();
    bubbleCount = IsPictureDown(gPanFryPictures.mFoodPicture, 0) != 0 ? 6 : 2;
    for (i = 0; i < bubbleCount; i++) {
        slot = i + 0x30;
        if (IsPictureAnimFinished(((struct Picture **) &gPanFryPictures)[slot]) != 0) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if ((u16) ((u32) (((u32) random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                SetPictureAnim(((struct Picture **) &gPanFryPictures)[slot], 6);
                randomX = GetRandomState();
                randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                ((struct Picture **) &gPanFryPictures)[slot]->mX =
                    (u16) ((u32) (((u32) randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
            }
        }
    }
    if (UpdateHeatKnob(&gPanFryPictures.mFoodPicture, &work->mHeatLevel, prevLevel, 0x37, 0x40, 0x41) == TRUE &&
        (work->mFlags & PANFRY_FLAG_HAS_FOOD) != 0) {
        StopSound(0x26);
        StopSound(0x27);
        StopSound(0x28);
        level = work->mHeatLevel;
        if (level == 0) {
            PlaySoundEffect(0x26);
        } else if (level == 1) {
            PlaySoundEffect(0x27);
        } else {
            PlaySoundEffect(0x28);
        }
    }
    flags = work->mFlags;
    if ((flags & PANFRY_FLAG_TOSSING) == 0 && (flags & PANFRY_FLAG_HAS_FOOD) != 0 &&
        work->mTossCount + work->mCookStage < 3) {
        PanFryCheckToss();
    }
    if ((work->mFlags & PANFRY_FLAG_TOSSING) == 0 && IsPicturePressed(gPanFryPictures.mFoodPicture, 0) != 0) {
        work->mFlags |= PANFRY_FLAG_PRESSED;
    }
    if ((work->mFlags & PANFRY_FLAG_ADD_DUE) != 0 &&
        work->mButtonIds[work->mIngredientIndex] == GetAndClosePressedButton()) {
        work->mFlags |= PANFRY_FLAG_ADD_TAPPED;
        work->mFlags &= 0xfbff;
    }
    pressTimer = work->mPressTimer;
    if (pressTimer > 0) {
        if (pressTimer == 0xf) {
            StopSound(0x29);
        }
        work->mPressTimer = work->mPressTimer - 1;
    }
    if (work->mPressTimer == 0 && (work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) == 0 &&
        IsPicturePressed(gPanFryPictures.mFoodPicture, 0) != 0) {
        StopSound(0x29);
        PlaySoundEffect(0x29);
        work->mPressTimer = 0x28;
    }
    work->mNoteFrames = work->mNoteFrames + 1;
    if (gPanFryRecipe->mCookStageMax > 0 && (work->mFlags & PANFRY_FLAG_HAS_FOOD) != 0) {
        work->mCookFrames = work->mCookFrames + 1;
        interval = 0x190 / gPanFryStage->mStageIndex;
        frames = work->mCookFrames;
        stage = frames / interval;
        if (frames % interval == 0 && stage <= gPanFryRecipe->mCookStageMax) {
            SetPictureCell(gPanFryPictures.mFoodPicture, (stage << 1) + 1);
            work->mCookStage = work->mCookStage + 1;
        }
    }
    next = work->mSpawnedCount;
    if (next < work->mNoteCount && work->mNoteFrames >= gPanFryNoteDelays[gPanFryStage->mStageIndex]) {
        ((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 6] = CreatePicture(
            PICTURE_KIND_SUB, &gPanFryUp00Files, gPanFryNoteCells[gPanFryNoteList->mNotes[(s16) next].mKind], -1, 0);
        PlacePicture(((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 6], 0xfa, 0xb4, 1);
        ((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 0x1a] =
            CreatePicture(PICTURE_KIND_SUB, &gPanFryUp00Files, 9, -1, PICTURE_SCALED);
        PlacePicture(((struct Picture **) &gPanFryPictures)[work->mSpawnedCount + 0x1a], 0xfa, 0xb4, 1);
        index = work->mSpawnedCount;
        ((struct Picture **) &gPanFryPictures)[index + 0x1a]->mScaleX = gPanFryNoteList->mNotes[(s16) index].mLength;
        isAdd = IsPanFryAddNote(gPanFryNoteList->mNotes[work->mSpawnedCount].mKind);
        if (isAdd == 1) {
            buttonId = FindFreeButtonSlot(isAdd);
            work->mButtonIds[work->mButtonCount] = buttonId;
            if (gPanFryNoteList->mNotes[work->mSpawnedCount].mKind != 7) {
                ShowDisabledButton(buttonId, &gPanFryIc01Files, 0xdc, (s16) ((buttonId << 5) + 0x14),
                                   work->mButtonCount);
            } else {
                ShowDisabledButton(buttonId, &gPanFryIc01Files, 0xdc, (s16) ((buttonId << 5) + 0x14), 2);
            }
            work->mButtonCount = work->mButtonCount + 1;
        }
        work->mSpawnedCount = work->mSpawnedCount + 1;
        work->mNoteFrames = 0;
    }
    stepCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
    for (step = 0; step < stepCount; step++) {
        for (note = work->mFirstNoteIndex; note < work->mSpawnedCount; note++) {
            iconSlot = note + 6;
            barSlot = note + 0x1a;
            scaleX = ((struct Picture **) &gPanFryPictures)[barSlot]->mScaleX;
            ((struct Picture **) &gPanFryPictures)[iconSlot]->mX--;
            scaled = scaleX << 8;
            halfLength = scaled >> 0x10;
            ((struct Picture **) &gPanFryPictures)[barSlot]->mX--;
            if (((struct Picture **) &gPanFryPictures)[barSlot]->mX - (scaled >> 0x10) - 2 == 0x28) {
                SetPictureCell(((struct Picture **) &gPanFryPictures)[barSlot], 0xa);
                if (IsPanFryAddNote(gPanFryNoteList->mNotes[note].mKind) == TRUE) {
                    work->mFlags |= PANFRY_FLAG_ADD_DUE;
                    EnableButton(work->mButtonIds[work->mIngredientIndex]);
                }
                if (gPanFryNoteList->mNotes[note].mKind == 4) {
                    PlacePicture(gPanFryPictures.mTossGuidePicture, 0x94, 0x8f, 1);
                }
                if (gPanFryNoteList->mNotes[note].mKind == 3) {
                    ShowYajiAnim0(0x81, 0x3d);
                }
            }
            if (gPanFryNoteStates[note] == 0) {
                if (((struct Picture **) &gPanFryPictures)[barSlot]->mX - halfLength - 2 <= 0x28 &&
                    halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX >= 0x28) {
                    switch (gPanFryNoteList->mNotes[note].mKind) {
                        case 3:
                            if ((work->mFlags & PANFRY_FLAG_PRESSED) != 0) {
                                SetYajiState(YAJI_STATE_HIDE2);
                                isHit = 1;
                            }
                            break;
                        case 4:
                            if ((work->mFlags & PANFRY_FLAG_TOSSING) != 0) {
                                SetPictureAnim(gPanFryPictures.mFoodPicture, work->mTossCount + 3);
                                tossCount = work->mTossCount;
                                isHit = 1;
                                if (tossCount < 2) {
                                    work->mTossCount = tossCount + 1;
                                }
                                work->mFlags ^= PANFRY_FLAG_SHORT_TOSS;
                                gPanFryPictures.mTossGuidePicture->mX = -0x32;
                            }
                            break;
                        case 5:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                gPanFryPictures.mFoodDropPicture =
                                    CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryIc01Files, 4, -1, 0);
                                PlacePicture(gPanFryPictures.mFoodDropPicture, 0x81, 0,
                                             (s16) (gPanFryPictures.mFoodPicture->mPriority - 1));
                                work->mFlags |= PANFRY_FLAG_HAS_FOOD_DROP;
                                ShowCaption(
                                    gPanFryIngredientNames[GetLanguage()][gPanFryRecipeIndex][work->mIngredientIndex]);
                                AddTask(AdvancePanFryDropOnFood, 0x15);
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case 7:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                panDropPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryIc01Files, 3, -1, 0);
                                gPanFryPictures.mPanDropPicture = panDropPicture;
                                PlacePicture(panDropPicture, 0x81, 0, 0xb);
                                ((struct Unk02035084W *) AddTask(AdvancePanFryDropOnPan, 0x15))->mFlags = &work->mFlags;
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case 6:
                        case 9:
                        case 0xa:
                        case 0xb:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                addedPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryIc01Files, 4, -1, 9);
                                gPanFryPictures.mAddedPicture = addedPicture;
                                PlacePicture(addedPicture, 0x81, 0, 0xb);
                                kind = gPanFryNoteList->mNotes[note].mKind;
                                dropWork =
                                    (struct Unk02035084W *) (kind == 0xa   ? AddTask(AdvancePanFryFadeDrop, 0x15)
                                                             : kind == 0xb ? AddTask(AdvancePanFrySpreadFood, 0x15)
                                                                           : AddTask(AdvancePanFrySpread, 0x15));
                                dropWork->mFlags = &work->mFlags;
                                dropWork->mTossFrames = 0;
                                ShowCaption(
                                    gPanFryIngredientNames[GetLanguage()][gPanFryRecipeIndex][work->mIngredientIndex]);
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case 8:
                            if ((work->mFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
                                gPanFryPictures.mAddedPicture =
                                    CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryIc01Files, -1, 0, 0);
                                PlacePicture(gPanFryPictures.mAddedPicture, 0x81, 0x3d,
                                             (s16) (gPanFryPictures.mFoodPicture->mPriority - 1));
                                ShowCaption(
                                    gPanFryIngredientNames[GetLanguage()][gPanFryRecipeIndex][work->mIngredientIndex]);
                                ((struct Unk02035084W *) AddTask(AdvancePanFryAddFood, 0x15))->mFlags = &work->mFlags;
                                isHit = 1;
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                        case 2:
                            if (work->mHeatLevel == 0) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = 0;
                            break;
                        case 1:
                            if (work->mHeatLevel == 1) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = 1;
                            break;
                        case 0:
                            if (work->mHeatLevel == 2) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = 2;
                            break;
                    }
                    if (isHit == 1) {
                        gPanFryNoteStates[note] = NOTE_HIT;
                        SetPictureAnim(gPanFryPictures.mJudgePicture, 1);
                        StopSound(8);
                        PlaySoundEffect(8);
                    }
                    if ((u16) gPanFryNoteList->mNotes[note].mKind <= 2) {
                        sawHeatNote = 1;
                    }
                }
            }
            if (halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX == 0x28) {
                SetPictureCell(((struct Picture **) &gPanFryPictures)[barSlot], 9);
                if (gPanFryNoteList->mNotes[note].mKind == 3) {
                    SetYajiState(YAJI_STATE_HIDE2);
                }
            }
            if (gPanFryNoteStates[note] == 0 &&
                halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX < 0x28) {
                isMissed = 1;
                gPanFryNoteStates[note] = NOTE_MISSED;
                work->mFlags |= PANFRY_FLAG_MISTAKE;
                SetPictureAnim(gPanFryPictures.mJudgePicture, 2);
                StopSound(0xa);
                PlaySoundEffect(0xa);
                missedKind = gPanFryNoteList->mNotes[note].mKind;
                if (missedKind == 4) {
                    gPanFryStage->mOutcome = 1;
                    RecordStepResultWrapper(2);
                    SetPictureAnim(gPanFryPictures.mFoodPicture, work->mTossCount + 6);
                    SetPictureAnim(gPanFryPictures.mUnk_0c, 1);
                    work->mUpdateCallback = PanFryWaitEnd;
                    return;
                }
                if (IsPanFryAddNote(missedKind) == TRUE || cooking->mCookMode == 4) {
                    gPanFryStage->mOutcome = 1;
                    if (gPanFryNoteList->mNotes[note].mKind == 9) {
                        SetPictureCell(gPanFryPictures.mFoodPicture, 9);
                    }
                    RecordStepResultWrapper(2);
                    work->mUpdateCallback = PanFryWaitEnd;
                    return;
                }
            }
            if (halfLength + ((struct Picture **) &gPanFryPictures)[barSlot]->mX <= -0x50) {
                FreePictureAndClearPointer(&((struct Picture **) &gPanFryPictures)[iconSlot]);
                FreePictureAndClearPointer(&((struct Picture **) &gPanFryPictures)[barSlot]);
                work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                if (work->mFirstNoteIndex >= work->mNoteCount) {
                    if ((work->mFlags & PANFRY_FLAG_MISTAKE) == 0) {
                        result = 0;
                        progress = gPanFryStage;
                        if (progress->mStageCount - 1 <= progress->mStageIndex) {
                            progress->mOutcome = 2;
                        }
                    } else {
                        result = 1;
                        gPanFryStage->mOutcome = result;
                    }
                    RecordStepResultWrapper(result);
                    work->mFlags |= PANFRY_FLAG_FINISHED;
                    work->mUpdateCallback = PanFryWaitEnd;
                    return;
                }
            }
        }
    }
    if (stepCount <= 0) {
        return;
    }
    if (sawHeatNote == 0 && work->mTargetHeatLevel != work->mHeatLevel) {
        work->mFlags |= PANFRY_FLAG_MISTAKE;
        if (gPanFryPictures.mWrongHeatPicture->mX == -0x32 && isMissed == 0) {
            StopSound(0xa);
            PlaySoundEffect(0xa);
        }
        gPanFryPictures.mWrongHeatPicture->mX = 0xb4;
        if (cooking->mCookMode == 4) {
            gPanFryStage->mOutcome = 1;
            RecordStepResultWrapper(2);
            work->mUpdateCallback = PanFryWaitEnd;
            return;
        }
    } else {
        gPanFryPictures.mWrongHeatPicture->mX = -0x32;
    }
    addFlags = work->mFlags;
    if ((addFlags & PANFRY_FLAG_ADD_TAPPED) != 0) {
        work->mFlags = addFlags & 0xefff;
    }
    pressFlags = work->mFlags;
    if ((pressFlags & PANFRY_FLAG_PRESSED) != 0) {
        work->mFlags = pressFlags & 0x7fff;
    }
}
