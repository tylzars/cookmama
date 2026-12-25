#pragma once

#include "types.h"
#include "main/code_0201c690.h"

#define BREAK_EGG_HELD 1
#define BREAK_EGG_CRACKED 2
#define BREAK_EGG_OPENING 4
#define BREAK_EGG_TRACKING 0x10
#define BREAK_EGG_HIT_RIM 0x20
#define BREAK_EGG_WASTED 0x40
#define BREAK_EGG_CRACK_MOVE_SQUARED 0x190
#define BREAK_EGG_SMASH_MOVE_SQUARED 0xe10
#define BREAK_EGG_CRACK_HIT_COUNT 3
struct PictureFileNames;
struct BreakEggDropWork;
struct BreakEggHitWork;
struct BreakEggTrackWork;
struct BreakEggDragWork;
struct BreakEggPlayWork;
struct Unk0210bc6c;
struct BreakEggStartWork;

struct BreakEggDropWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mWaitFrames;
    /* 2c */ s32 mEggCount;
};

struct BreakEggHitWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mWaitFrames;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s16 mHitCount;
};

struct BreakEggTrackWork {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mWaitFrames;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ s16 mPrevEggX;
    /* 34 */ s16 mPrevEggY;
    /* 36 */ u16 mMaxMoveSquared;
};

struct BreakEggDragWork {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mFlags;
    /* 28 */ u8 pad_28[0xa];
    /* 32 */ u16 mPrevEggX;
    /* 34 */ u16 mPrevEggY;
};

struct BreakEggPlayWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mWaitFrames;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ u16 mPrevEggX;
    /* 34 */ u16 mPrevEggY;
};

struct BreakEggStartWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mWaitFrames;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ u16 mHitCount;
};

extern s16 gBreakEggBowlBounds[];
extern struct PictureFiles gBreakEggUpperSp10Files;
extern struct PictureFiles gBreakEggMainFontFiles;
extern struct PictureFiles gBreakEggFontFiles;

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
