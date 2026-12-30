#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct BreakEggWork;
struct Picture;
struct PictureFiles;
struct BreakEggPictures;
struct CookingState;

#define BREAK_EGG_HELD 1
#define BREAK_EGG_CRACKED 2
#define BREAK_EGG_OPENING 4
#define BREAK_EGG_TRACKING 0x10
#define BREAK_EGG_HIT_RIM 0x20
#define BREAK_EGG_WASTED 0x40
#define BREAK_EGG_CRACK_MOVE_SQUARED 0x190
#define BREAK_EGG_SMASH_MOVE_SQUARED 0xe10
#define BREAK_EGG_CRACK_HIT_COUNT 3

struct BreakEggPictures {
    /* 00 */ struct Picture *mPictures[4];
    /* 10 */ struct Picture *mEggPicture;
    /* 14 */ struct Picture *mContentsPicture;
    /* 18 */ struct Picture *mFrontPicture;
    /* 1c */ struct Picture *mOffsetPicture;
};

struct BreakEggWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mWaitFrames;
    /* 2c */ s32 mEggCount;
    /* 30 */ s16 mHitCount;
    /* 32 */ s16 mPrevEggX;
    /* 34 */ s16 mPrevEggY;
    /* 36 */ u16 mMaxMoveSquared;
};

extern s32 data_02110b6c;
extern struct CookingState *gBreakEggCooking;
extern struct BreakEggPictures gBreakEggPictures;
extern struct PictureFiles gBreakEggFiles[5];
extern s16 gBreakEggBowlBounds[];

void BreakEggWaitNextEgg(void);
void BreakEggSetResult(void);
void BreakEggWaitEnd(void);
void BreakEggDropContents(void);
BOOL BreakEggCrackEgg(u32 moveSquared);
void BreakEggTrackWeakHit(void);
void BreakEggHitRim(void);
void BreakEggDragEgg(void);
void BreakEggPlay(void);
void BreakEggCreatePictures(void);
void BreakEggCreateUpperPictures(void);
void BreakEggWaitStart(void);
void BreakEggStart(void);
void BreakEggRelease(void);
void BreakEggLoad(void);
s32 BreakEggLoadScreen(void);
void BreakEggExit(void);
void BreakEggInit(void);
