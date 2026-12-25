#pragma once

#include "types.h"
#include "main/code_02032a5c.h"

struct StewRecipe;
struct Unk020346a0Z;
struct CaptionTask;
struct Unk0210bc6c;
struct PanFryPictureSet;

#define NOTE_HIT 1
#define NOTE_MISSED 0x80
#define PANFRY_FLAG_FINISHED 1
#define PANFRY_FLAG_THROWN 2
#define PANFRY_FLAG_HAS_FOOD 4
#define PANFRY_FLAG_RAISED 8
#define PANFRY_FLAG_GRABBED 0x10
#define PANFRY_FLAG_SHORT_TOSS 0x20
#define PANFRY_FLAG_MISTAKE 0x80
#define PANFRY_FLAG_TOSSING 0x100
#define PANFRY_FLAG_ADD_DUE 0x400
#define PANFRY_FLAG_HAS_FOOD_DROP 0x800
#define PANFRY_FLAG_ADD_TAPPED 0x1000
#define PANFRY_FLAG_HAS_PAN_DROP 0x2000
#define PANFRY_FLAG_HAS_ADDED 0x4000
#define PANFRY_FLAG_PRESSED 0x8000
struct Unk020346a0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s16 mLandedFrames;
};

struct PanFryPictureSet {
    /* 000 */ struct Unk0210bc6c *mFoodPicture;
    /* 004 */ struct Unk0210bc6c *mUnk_04;
    /* 008 */ struct Unk0210bc6c *mUnk_08;
    /* 00c */ struct Unk0210bc6c *mUnk_0c;
    /* 010 */ struct Unk0210bc6c *mJudgePicture;
    /* 014 */ struct Unk0210bc6c *mTargetPicture;
    /* 018 */ struct Unk0210bc6c *mNoteIcons[20];
    /* 068 */ struct Unk0210bc6c *mNoteBars[20];
    /* 0b8 */ struct Unk0210bc6c *mUnk_b8;
    /* 0bc */ struct Unk0210bc6c *mUnk_bc;
    /* 0c0 */ struct Unk0210bc6c *mUnk_c0[6];
    /* 0d8 */ struct Unk0210bc6c *mPanPicture;
    /* 0dc */ struct Unk0210bc6c *mHeatLowerLeft;
    /* 0e0 */ struct Unk0210bc6c *mHeatLowerRight;
    /* 0e4 */ struct Unk0210bc6c *mHeatOuterLeft;
    /* 0e8 */ struct Unk0210bc6c *mHeatOuterRight;
    /* 0ec */ struct Unk0210bc6c *mHeatUpperLeft;
    /* 0f0 */ struct Unk0210bc6c *mHeatUpperRight;
    /* 0f4 */ struct Unk0210bc6c *mHeatMiddleLeft;
    /* 0f8 */ struct Unk0210bc6c *mHeatMiddleRight;
    /* 0fc */ struct Unk0210bc6c *mTossGuidePicture;
    /* 100 */ struct Unk0210bc6c *mHeatTrackPicture;
    /* 104 */ struct Unk0210bc6c *mHeatKnobPicture;
    /* 108 */ u8 pad_108[0x4];
    /* 10c */ struct Unk0210bc6c *mFoodDropPicture;
    /* 110 */ u8 pad_110[0x4];
    /* 114 */ struct Unk0210bc6c *mPanDropPicture;
    /* 118 */ struct Unk0210bc6c *mAddedPicture;
    /* 11c */ struct Unk0210bc6c *mWrongHeatPicture;
};

extern struct StewRecipe gStewRecipes[36];
extern struct StewNote gStewNotes[36][20];
extern struct CaptionTask *gCaptionTask;
extern struct Unk0210bc6c *gCaptionPicture;
extern s32 gCaptionText;
extern s32 gPanFryRecipeIndex;
extern struct PanFryPictureSet gPanFryPictures;

void StewInit(void);
s32 GetNoteScrollCount(s32 speed, s32 frame);
void ReleaseCaption(void);
void AdvanceCaption(void);
void ShowCaptionAt(u8 *text, s16 y);
void ShowCaption(u8 *text);
struct CaptionTask *CreateCaption(void *files, void *fontFiles);
BOOL UpdateHeatKnob(struct Unk0210bc6c **pictures, s16 *level, s32 prevLevel, s32 heatFirst, s32 trackIndex,
                    s32 knobIndex);
BOOL IsPanFryAddNote(s32 kind);
void AdvancePanFrySpreadFood(void);
void AdvancePanFryFadeDrop(void);
void AdvancePanFryDropOnFood(void);
void AdvancePanFryAddFood(void);
void AdvancePanFrySpread(void);
void AdvancePanFryDropOnPan(void);
