#pragma once

#include "types.h"
#define SEPARATE_YOLK_DRAGGING 1
#define SEPARATE_YOLK_DROPPED 2
#define PLACE_ON_STICK_DRAGGING 1
#define PLACE_ON_STICK_FAILED 2
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFileNames;
struct Unk0203c90cZ;
struct CookingState;
struct PictureFiles;
struct Picture;
struct PlaceOnStickPictures;
struct PlaceOnStickPiece;

struct Unk0203c90cZ {
    /* 0 */ s32 pad_00[7];
};

struct PlaceOnStickPictures {
    /* 000 */ struct Picture *mPictures[66];
    /* 108 */ struct Picture *mUnk_108;
    /* 10c */ struct Picture *mPromptPicture;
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
BOOL PlaceOnStickDoPicturesOverlap(struct Picture *first, struct Picture *second);
void PlaceOnStickWaitEnd(void);
void PlaceOnStickSetResult(void);
void PlaceOnStickShowAnswer(void);
