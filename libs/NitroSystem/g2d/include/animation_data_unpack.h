#pragma once

#include "types.h"

// Element of an animation sequence: mPContent is the address of the record of the frame, mFrames how long it lasts.
typedef struct NNSG2dAnimFrameData {
    /* 00 */ u32 mPContent;
    /* 04 */ u16 mFrames;
    /* 06 */ u16 mPad16;
} NNSG2dAnimFrameData;

// An animation sequence: its frame count, loop start frame, animation type, play mode and array of frames.
typedef struct NNSG2dAnimSequenceData {
    /* 00 */ u16 mNumFrames;
    /* 02 */ u16 mLoopStartFrameIdx;
    /* 04 */ u32 mAnimType;
    /* 08 */ u32 mPlayMode;
    /* 0c */ NNSG2dAnimFrameData *mPAnmFrameArray;
} NNSG2dAnimSequenceData;

typedef struct NNSG2dAnimDataSRT NNSG2dAnimDataSRT;
typedef struct ExtendedAnimBlock ExtendedAnimBlock;

typedef struct AnimBank {
    /* 00 */ u16 mNumSequences;
    /* 02 */ u16 mNumTotalFrames;
    /* 04 */ NNSG2dAnimSequenceData *mPSequenceArrayHead;
    /* 08 */ NNSG2dAnimFrameData *mPFrameArrayHead;
    /* 0c */ NNSG2dAnimDataSRT *mPAnimContents;
    /* 10 */ u32 mUnk_10;
    /* 14 */ ExtendedAnimBlock *mExtendedBlock;
} AnimBank;

struct NNSG2dAnimDataSRT {
    /* 00 */ u16 mIndex;
    /* 02 */ u16 mRotZ;
    /* 04 */ s32 mSx;
    /* 08 */ s32 mSy;
    /* 0c */ s16 mPx;
    /* 0e */ s16 mPy;
};

NNSG2dAnimSequenceData *NNS_G2dGetAnimSequenceByIdx(AnimBank *bank, u32 idx);
