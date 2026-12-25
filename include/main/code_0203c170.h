#pragma once

#include "types.h"
#define SEPARATE_YOLK_DRAGGING 1
#define SEPARATE_YOLK_DROPPED 2
#define PLACE_ON_STICK_DRAGGING 1
#define PLACE_ON_STICK_FAILED 2
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk0202ae20;
struct Unk0203c170Z;
struct Unk0203c7a8Z;
struct Unk0203c90cZ;
struct Unk0203cae8Z;
struct Unk0203cb6cZ;
struct CookingState;
struct PictureFiles;
struct Unk0210bc6c;
struct PlaceOnStickPictures;
struct PlaceOnStickPiece;

struct Unk0203c170Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mGoal;
    /* 30 */ s32 mAmount;
    /* 34 */ s16 mSide;
};

struct Unk0203c7a8Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mGoal;
    /* 30 */ s32 mAmount;
};

struct Unk0203c90cZ {
    /* 0 */ s32 pad_00[7];
};

struct Unk0203cae8Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[11];
    /* 30 */ s16 mCorrectLimit;
    /* 32 */ u8 pad_32[0x38];
    /* 6a */ s16 mCorrectCount;
};

struct Unk0203cb6cZ {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mFlags;
    /* 26 */ s16 mStateFrames;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ s16 mStickCount;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s16 mCorrectLimit;
    /* 32 */ u8 pad_32[0x38];
    /* 6a */ s16 mCorrectCount;
};

struct PlaceOnStickPictures {
    /* 000 */ struct Unk0210bc6c *mPictures[66];
    /* 108 */ struct Unk0210bc6c *mUnk_108;
    /* 10c */ struct Unk0210bc6c *mPromptPicture;
};

struct PlaceOnStickPiece {
    /* 00 */ s16 mStickIndex;
    /* 02 */ s16 mStackPos;
    /* 04 */ s16 mKind;
    /* 06 */ s16 mTraySpot;
    /* 08 */ s32 mSpareAdded;
    /* 0c */ s32 mSnapLatch;
    /* 10 */ s32 mStacked;
    /* 14 */ s32 mTakenFromTray;
};

extern s16 gSeparateYolkClockFrameCounts[];
extern struct PictureFiles gSeparateYolkSp00Files;
extern struct PictureFiles gSeparateYolkUp00Files;
extern struct PictureFiles gSeparateYolkMainFontFiles;
extern struct PictureFiles gSeparateYolkFontFiles;
extern struct CookingState *gPlaceOnStickCooking;
extern s16 gPlaceOnStickTraySpotTaken[];
extern struct PlaceOnStickPictures gPlaceOnStickPictures;
extern struct PlaceOnStickPiece gPlaceOnStickPieces[];

void SeparateYolkPour(void);
void SeparateYolkPlay(void);
void SeparateYolkCreatePictures(void);
s32 SeparateYolkPrintTitle(void);
void SeparateYolkWaitStart(void);
void SeparateYolkStart(void);
void SeparateYolkRelease(void);
void SeparateYolkLoad(void);
s32 SeparateYolkLoadScreen(void);
void SeparateYolkExit(void);
void SeparateYolkInit(void);
BOOL PlaceOnStickDoPicturesOverlap(struct Unk0202ae20 *first, struct Unk0202ae20 *second);
void PlaceOnStickWaitEnd(void);
void PlaceOnStickSetResult(void);
void PlaceOnStickShowAnswer(void);
