#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"
#include "sound_system_init_and_update.h"
#include "sound_stream_and_sequence_player_setup.h"
#include "sound_archive_item_loading.h"

#define HEAP_FLAG_ALLOC_HOOK 0x400
#define HEAP_FLAG_FREE_HOOK 0x800
#define HEAP_FLAG_LOCK_ANY_PROC_MODE 0x2000
#define HEAP_FLAG_HALT_ON_ZERO_RESULT 0x4000

typedef struct DecoderState {
    /* 00 */ s16 mSample;
    /* 02 */ u8 mStepIndex;
    /* 03 */ u8 mUnk_03;
} DecoderState;

// A stream player: its stream, file, fader and the active, play, start and fade out flags.
typedef struct NNSSndStrmPlayer {
    /* 00 */ NNSSndStrm mStream;
    /* 5c */ FSFile mFile;
    /* a4 */ u32 mUnk_a4;
    /* a8 */ u8 mHeader[0x18];
    /* c0 */ u8 mSampleFormat;
    /* c1 */ u8 mLoopFlag;
    /* c2 */ u8 mChannelCount;
    /* c3 */ u8 mUnk_c3;
    /* c4 */ u16 mSampleRate;
    /* c6 */ u16 mChannelTimer;
    /* c8 */ u32 mLoopStart;
    /* cc */ u8 mUnk_cc[4];
    /* d0 */ u32 mDataOffset;
    /* d4 */ u32 mBlockCount;
    /* d8 */ u32 mBlockSize;
    /* dc */ u32 mBlockSamples;
    /* e0 */ u32 mLastBlockSize;
    /* e4 */ u32 mLastBlockSamples;
    /* e8 */ NNSSndFader mFader;
    /* f8 */ DecoderState mDecoderState[4];
    /* 108 */ u8 mUnk_108[8];
    /* 110 */ s32 mActiveFlag : 1;
    /* 110 */ s32 mPlayFlag : 1;
    /* 110 */ s32 mStartFlag : 1;
    /* 110 */ s32 mFadeOutFlag : 1;
    /* 110 */ s32 mSkipPending : 1;
    /* 110 */ s32 mEndFlag : 1;
    /* 110 */ s32 mMonoFlag : 1;
    /* 110 */ s32 mUnk_110_7 : 25;
    /* 114 */ s32 mFinishCounter;
    /* 118 */ s32 mPrepareFlag;
    /* 11c */ s32 mCommandCount;
    /* 120 */ s32 mAllocChannelCount;
    /* 124 */ u8 mChannelCapacity;
    /* 125 */ u8 mUnk_125;
    /* 126 */ u8 mPlayerChannelNo[6];
    /* 12c */ void *mBuffer;
    /* 130 */ u32 mBufferSize;
    /* 134 */ void (*mDataCallback)(s32 status, s32 numChannels, void *buffer[], s32 len, s32 format, s32 arg);
    /* 138 */ s32 mDataCallbackArg;
    /* 13c */ BOOL (*mNextStrmCallback)(s32 status, u32 *current, u32 *next, void *arg);
    /* 140 */ void *mNextStrmArg;
    /* 144 */ s32 mStrmNo;
    /* 148 */ s32 mPlayerNo;
    /* 14c */ struct NNSSndStrmPlayer **mHandle;
    /* 150 */ s32 mPrio;
    /* 154 */ s32 mInitVolume;
    /* 158 */ s32 mVolume;
    /* 15c */ u32 mPlayPosition;
    /* 160 */ u8 mUnk_160[4];
    /* 164 */ s32 (*mCloseCallback)();
    /* 168 */ u8 mUnk_168[4];
    /* 16c */ s32 (*mStopCallback)();
} NNSSndStrmPlayer;

// A command in a stream thread's mCommandList or in sFreeCommandList: its link and the stream player it belongs to.
typedef struct LoadCommand {
    /* 00 */ u8 mLink[8];
    /* 08 */ struct NNSSndStrmPlayer *mPlayer;
    /* 0c */ s32 mStatus;
    /* 10 */ s32 mChannelCount;
    /* 14 */ void *mBuffers[6];
    /* 2c */ s32 mLength;
} LoadCommand;

// Entry of a sequence archive: where the sequence data starts and its playback settings.
typedef struct NNSSndSeqArcSeqInfo {
    /* 00 */ u32 mOffset;
    /* 04 */ NNSSndSeqParam mParam;
} NNSSndSeqArcSeqInfo;

// Player entry of the info block: playable sequences, allocatable channels and heap size.
typedef struct NNSSndArcPlayerInfo {
    /* 00 */ u8 mSeqMax;
    /* 02 */ u16 mAllocChBitFlag;
    /* 04 */ u32 mHeapSize;
} NNSSndArcPlayerInfo;

BOOL StartSeqArc(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndSeqArcSeqInfo *sound,
                 NNSSndSeqArc *seqArc, u32 seqArcNo, u32 index);
BOOL StartSeq(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndArcSeqInfo *info, s32 seqNo);
BOOL NNS_SndArcPlayerStartSeqArc(NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index);
BOOL NNS_SndArcPlayerStartSeq(NNSSndSeqPlayer **handle, s32 seqNo);
BOOL NNS_SndArcPlayerSetup(NNSSndHeap *heap);
void FreeCommandBuffer(LoadCommand *command);
