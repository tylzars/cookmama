#include "main/code_0203089c.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da04.h"
#include "main/code_0206d580.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

struct PanFryRollEggGrabRect gPanFryRollEggGrabRect = {0x60, -1, 0xa0, 0x27};
s16 gPanFryRollEggNoteStates[20];

s16 gPanFryRollEggGrabOffsets[4] = {0x24, 0x1c, 0x10, 8};
s16 gPanFryRollEggNoteCells[6] = {0xb, 0xc, 0xd, 0x10, 0x11, 0};
struct PanFryRollEggNote gPanFryRollEggNotes[20] = {
    {PAN_FRY_ROLL_EGG_NOTE_ADD_EGG, 200, 0x1000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {PAN_FRY_ROLL_EGG_NOTE_HEAT_ONE, 200, 0x1000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {PAN_FRY_ROLL_EGG_NOTE_HEAT_TWO, 200, 0x1000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
};

void PanFryRollEggPlay(void) {
    struct PanFryRollEggWork *work;
    s32 step;
    s32 scrollCount;
    s32 isHit;
    s32 heatNoteAtMark;
    s32 justPassed;
    s32 prevHeatLevel;
    struct PanFryRollEggNote *note;
    long barSlot;
    s32 noteIndex;
    s32 flags;
    s32 sizzleCount;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *xRandom;
    s32 stopLevel;
    s32 playLevel;
    struct Picture *dropPicture;
    struct Picture *sourcePicture;
    struct Picture *fallingPicture;
    s32 landedLevel;
    struct Picture *eggPicture;
    u32 eggScale;
    s32 cookFrames;
    s32 spawned;
    s32 spawnedIndex;
    s32 iconSlot;
    struct Picture *iconPicture;
    s32 freeSlot;
    s32 barScale;
    struct Picture *barPicture;
    u32 shiftedScale;
    s32 halfWidth;
    struct Picture *movedBar;
    struct Picture *guidePicture;
    s32 barX;
    s32 kind;
    s32 rollCount;
    struct Picture *newSource;
    struct Picture *passingBar;
    s32 endFlags;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    isHit = FALSE;
    prevHeatLevel = work->mHeatLevel;
    {
        char *captions[5] = {"Egg", "Egg", "Egg", "Egg", "Egg"};

        heatNoteAtMark = FALSE;
        flags = work->mFlags;
        justPassed = FALSE;
        if ((flags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0) {
            sizzleCount = IsPictureDown(gPanFryRollEggPictures.mPictures[0], isHit) != 0 ? 6 : 2;
            for (i = 0; i < sizzleCount; i++) {
                slot = i + 0x2e;
                if (IsPictureAnimFinished(gPanFryRollEggPictures.mPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        SetPictureAnim(gPanFryRollEggPictures.mPictures[slot], 6);
                        xRandom = GetRandomState();
                        xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
                        gPanFryRollEggPictures.mPictures[slot]->mX =
                            (u16) ((u32) ((xRandom->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
        if (UpdateHeatKnob(gPanFryRollEggPictures.mPictures, &work->mHeatLevel, prevHeatLevel, 0x35, 0x3e, 0x3f) ==
                TRUE &&
            (work->mFlags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0) {
            stopLevel = prevHeatLevel;
            if (stopLevel == 0) {
                StopSound(0x26);
            } else if (stopLevel == 1) {
                StopSound(0x27);
            } else {
                StopSound(0x28);
            }
            playLevel = work->mHeatLevel;
            if (playLevel == 0) {
                PlaySoundEffect(0x26);
            } else if (playLevel == 1) {
                PlaySoundEffect(0x27);
            } else {
                PlaySoundEffect(0x28);
            }
        }
        if ((work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ROLL) == 0) {
            PanFryRollEggCheckDrag();
        }
        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_ADD_DUE) != 0 && GetAndClosePressedButton() == 0) {
            work->mPressFlags |= PAN_FRY_ROLL_EGG_PRESS_ADD;
        }
        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_DROPPING) != 0 &&
            IsPictureAnimFinished(gPanFryRollEggPictures.mPictures[0x41]) != 0) {
            dropPicture = gPanFryRollEggPictures.mPictures[0x40];
            if (dropPicture->mY < 0) {
                sourcePicture = gPanFryRollEggPictures.mPictures[0x41];
                PlacePicture(dropPicture, (s16) (sourcePicture->mX - 0x14), sourcePicture->mY,
                             (s16) (gPanFryRollEggPictures.mPictures[0]->mPriority - 1));
            }
            fallingPicture = gPanFryRollEggPictures.mPictures[0x40];
            fallingPicture->mY = fallingPicture->mY + 4;
            if (gPanFryRollEggPictures.mPictures[0x40]->mY >= 0x37) {
                FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[0x41]);
                StopSound(0x35);
                landedLevel = work->mHeatLevel;
                if (landedLevel == 0) {
                    PlaySoundEffect(0x26);
                } else if (landedLevel == 1) {
                    PlaySoundEffect(0x27);
                } else {
                    PlaySoundEffect(0x28);
                }
                gPanFryRollEggPictures.mPictures[0]->mY = 0x37;
                work->mFlags &= 0xfdff;
                work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_HAS_EGG;
                gPanFryRollEggPictures.mPictures[0x40]->mY = -0x32;
            }
        }
        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0 &&
            (work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ROLL) == 0) {
            eggPicture = gPanFryRollEggPictures.mPictures[0];
            eggScale = eggPicture->mScaleX;
            if (eggScale < 0x1000) {
                eggPicture->mScaleX = eggScale + 0xc8;
            } else {
                eggPicture->mScaleX = 0x1000;
            }
            cookFrames = work->mCookFrames;
            if (cookFrames < 0x64) {
                work->mCookFrames = cookFrames + 1;
                if (work->mCookFrames == 0x32) {
                    SetPictureCell(gPanFryRollEggPictures.mPictures[0], 2);
                }
                if (work->mCookFrames == 0x64) {
                    SetPictureCell(gPanFryRollEggPictures.mPictures[0], 3);
                }
            }
        }
        work->mNoteFrames = work->mNoteFrames + 1;
        spawned = work->mSpawnedCount;
        if (spawned < work->mNoteCount) {
            if (work->mNoteFrames >= gPanFryRollEggNotes[(s16) spawned].mDelay) {
                gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 4] =
                    CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggUpFiles,
                                  gPanFryRollEggNoteCells[gPanFryRollEggNotes[(s16) spawned].mKind], -1, 0);
                PlacePicture(gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 4], 0xfa, 0xb4, 1);
                gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 0x18] =
                    CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggUpFiles, 9, -1, PICTURE_SCALED);
                PlacePicture(gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 0x18], 0xfa, 0xb4, 1);
                spawnedIndex = work->mSpawnedCount;
                gPanFryRollEggPictures.mPictures[spawnedIndex + 0x18]->mScaleX =
                    gPanFryRollEggNotes[(s16) spawnedIndex].mLength;
                if (gPanFryRollEggNotes[(s16) work->mSpawnedCount].mKind == PAN_FRY_ROLL_EGG_NOTE_ADD_EGG) {
                    ShowDisabledButton(0, &gPanFryRollEggSp00Files, 0xdc, 0x14, 0);
                }
                work->mSpawnedCount = work->mSpawnedCount + 1;
                work->mNoteFrames = 0;
            }
        }
        scrollCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
        for (step = 0; step < scrollCount; step++) {
            noteIndex = work->mFirstNoteIndex;
            if (noteIndex < work->mSpawnedCount) {
                note = &gPanFryRollEggNotes[noteIndex];
                do {
                    iconSlot = noteIndex + 4;
                    barSlot = noteIndex + 0x18;
                    iconPicture = gPanFryRollEggPictures.mPictures[iconSlot];
                    freeSlot = iconSlot;
                    barScale = gPanFryRollEggPictures.mPictures[barSlot]->mScaleX;
                    iconPicture->mX = iconPicture->mX - 1;
                    barPicture = gPanFryRollEggPictures.mPictures[barSlot];
                    shiftedScale = barScale << 8;
                    halfWidth = shiftedScale >> 0x10;
                    barPicture->mX = barPicture->mX - 1;
                    movedBar = gPanFryRollEggPictures.mPictures[barSlot];
                    if (movedBar->mX - (shiftedScale >> 0x10) - 2 == 0x28) {
                        SetPictureCell(movedBar, 0xa);
                        if (note->mKind == PAN_FRY_ROLL_EGG_NOTE_ADD_EGG) {
                            EnableButton(0);
                            work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_ADD_DUE;
                        }
                        if (note->mKind == PAN_FRY_ROLL_EGG_NOTE_ROLL) {
                            guidePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggSp10Files, 0, 8, 0);
                            gPanFryRollEggPictures.mPictures[0x3d] = guidePicture;
                            PlacePicture(guidePicture, 0x80,
                                         (s16) (gPanFryRollEggPictures.mPictures[0]->mY -
                                                gPanFryRollEggGrabOffsets[work->mRollCount]),
                                         1);
                        }
                    }
                    if (gPanFryRollEggNoteStates[noteIndex] == 0) {
                        barX = gPanFryRollEggPictures.mPictures[barSlot]->mX;
                        if (barX - halfWidth - 2 <= 0x28 && halfWidth + barX >= 0x28) {
                            kind = note->mKind;
                            switch (kind) {
                                case PAN_FRY_ROLL_EGG_NOTE_ROLL:
                                    if ((work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ROLL) != 0) {
                                        SetPictureAnim(gPanFryRollEggPictures.mPictures[0], work->mRollCount << 1);
                                        rollCount = work->mRollCount;
                                        if (rollCount < 4) {
                                            work->mRollCount = rollCount + 1;
                                        }
                                        FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[0x3d]);
                                        gPanFryRollEggGrabRect.mTop = gPanFryRollEggPictures.mPictures[0]->mY -
                                                                      gPanFryRollEggGrabOffsets[work->mRollCount] -
                                                                      (work->mRollCount + 1) * 0x14;
                                        gPanFryRollEggGrabRect.mBottom = gPanFryRollEggPictures.mPictures[0]->mY -
                                                                         gPanFryRollEggGrabOffsets[work->mRollCount] +
                                                                         (work->mRollCount + 1) * 0x14;
                                        isHit = TRUE;
                                    }
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_ADD_EGG:
                                    if ((work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ADD) != 0) {
                                        SetPictureCell(gPanFryRollEggPictures.mPictures[0x40], 3);
                                        newSource = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggSp00Files, -1, 1, 0);
                                        gPanFryRollEggPictures.mPictures[0x41] = newSource;
                                        PlacePicture(newSource, 0x94, 0, 1);
                                        ShowCaption((u8 *) captions[GetLanguage()]);
                                        isHit = TRUE;
                                        work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_DROPPING;
                                    }
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_HEAT_ZERO:
                                    if (work->mHeatLevel == 0) {
                                        isHit = TRUE;
                                    }
                                    work->mTargetHeatLevel = 0;
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_HEAT_ONE:
                                    if (work->mHeatLevel == 1) {
                                        isHit = TRUE;
                                    }
                                    work->mTargetHeatLevel = 1;
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_HEAT_TWO:
                                    if (work->mHeatLevel == 2) {
                                        isHit = TRUE;
                                    }
                                    work->mTargetHeatLevel = 2;
                                    break;
                            }
                            if (isHit == TRUE) {
                                gPanFryRollEggNoteStates[noteIndex] = PAN_FRY_ROLL_EGG_NOTE_HIT;
                                SetPictureAnim(gPanFryRollEggPictures.mPictures[2], 1);
                                PlaySoundEffect(8);
                            }
                            if ((u16) note->mKind <= PAN_FRY_ROLL_EGG_NOTE_HEAT_ZERO) {
                                heatNoteAtMark = TRUE;
                            }
                        }
                    }
                    passingBar = gPanFryRollEggPictures.mPictures[barSlot];
                    if (halfWidth + passingBar->mX == 0x28) {
                        SetPictureCell(passingBar, 9);
                        endFlags = work->mFlags;
                        if ((endFlags & PAN_FRY_ROLL_EGG_FLAG_ADD_DUE) != 0) {
                            work->mFlags = endFlags & 0xf7ff;
                        }
                    }
                    if (gPanFryRollEggNoteStates[noteIndex] == 0 &&
                        halfWidth + gPanFryRollEggPictures.mPictures[barSlot]->mX < 0x28) {
                        justPassed = TRUE;
                        gPanFryRollEggNoteStates[noteIndex] = PAN_FRY_ROLL_EGG_NOTE_PASSED;
                        work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_MISTAKE;
                        SetPictureAnim(gPanFryRollEggPictures.mPictures[2], 2);
                        PlaySoundEffect(0xa);
                        if ((u16) (s16) (note->mKind - 3) <= 1) {
                            RecordStepResultWrapper(2);
                            work->mUpdateCallback = PanFryRollEggWaitEnd;
                            return;
                        }
                    }
                    if (halfWidth + gPanFryRollEggPictures.mPictures[barSlot]->mX <= -0x50) {
                        FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[freeSlot]);
                        FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[barSlot]);
                        work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                        if (work->mFirstNoteIndex >= work->mNoteCount) {
                            RecordStepResultWrapper((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_MISTAKE) != 0 ? 1 : 0);
                            work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_FINISHED;
                            work->mUpdateCallback = PanFryRollEggWaitEnd;
                            return;
                        }
                    }
                    note++;
                    noteIndex++;
                } while (noteIndex < work->mSpawnedCount);
            }
        }
        if (scrollCount <= 0) {
            return;
        }
        if (heatNoteAtMark == 0 && work->mTargetHeatLevel != work->mHeatLevel) {
            work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_MISTAKE;
            if (gPanFryRollEggPictures.mPictures[0x42]->mX == -0x32 && justPassed == 0) {
                StopSound(0xa);
                PlaySoundEffect(0xa);
            }
            gPanFryRollEggPictures.mPictures[0x42]->mX = 0xb4;
        } else {
            gPanFryRollEggPictures.mPictures[0x42]->mX = -0x32;
        }
        work->mPressFlags = 0;
    }
}
