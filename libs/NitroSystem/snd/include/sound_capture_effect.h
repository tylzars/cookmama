#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"
#include "sound_system_init_and_update.h"

#define SOUND_CAPTURE_CHANNEL_BITS 0xa
#define SOUND_CAPTURE_UNIT_BITS 0x3

// File table entry: offset and size in the archive file, and the address it is loaded at.
typedef struct NNSSndArcFileInfo {
    /* 00 */ u32 mOffset;
    /* 04 */ u32 mSize;
    /* 08 */ void *mMem;
    /* 0c */ u32 mReserved;
} NNSSndArcFileInfo;

// The file table of a sound archive: mCount entries of file info (mFiles).
typedef struct NNSSndArcFat {
    /* 00 */ u8 mBlockHeader[8];
    /* 08 */ u32 mCount;
    /* 0c */ NNSSndArcFileInfo mFiles[1];
} NNSSndArcFat;

// Info block: offsets of the sequence, sequence archive, bank, wave archive, player and group tables.
typedef struct NNSSndArcInfo {
    /* 00 */ u8 mBlockHeader[8];
    /* 08 */ u32 mSeqOffset;
    /* 0c */ u32 mSeqArcOffset;
    /* 10 */ u32 mBankOffset;
    /* 14 */ u32 mWaveArcOffset;
    /* 18 */ u32 mPlayerInfoOffset;
    /* 1c */ u32 mGroupInfoOffset;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24;
} NNSSndArcInfo;

// Symbol block of a sound archive; only a pointer to it is kept.
typedef struct NNSSndArcSymbol NNSSndArcSymbol;

// The header of a sound archive file: where the symbol, info, FAT and file image blocks are.
typedef struct NNSSndArcHeader {
    /* 00 */ u8 mFileHeader[0x10];
    /* 10 */ u32 mSymbolDataOffset;
    /* 14 */ u32 mSymbolDataSize;
    /* 18 */ u32 mInfoOffset;
    /* 1c */ u32 mInfoSize;
    /* 20 */ u32 mFatOffset;
    /* 24 */ u32 mFatSize;
    /* 28 */ u32 mFileImageOffset;
    /* 2c */ u32 mFileImageSize;
} NNSSndArcHeader;

// Sound archive.
typedef struct NNSSndArc {
    /* 00 */ NNSSndArcHeader mHeader;
    /* 30 */ u32 mFileOpen;
    /* 34 */ FSFile mFile;
    /* 7c */ FSFileID mFileId;
    /* 84 */ NNSSndArcFat *mFat;
    /* 88 */ NNSSndArcSymbol *mSymbol;
    /* 8c */ NNSSndArcInfo *mInfo;
} NNSSndArc;

typedef void (*NNSSndCaptureCallback)(void *bufferL, void *bufferR, u32 len, u32 format, void *arg);

typedef struct CaptureParam {
    /* 00 */ u32 mActiveFlag;
    /* 04 */ u32 mType;
    /* 08 */ u32 mFormat;
    /* 0c */ u8 *mBufferL;
    /* 10 */ u8 *mBufferR;
    /* 14 */ u32 mBufLen;
    /* 18 */ u32 mUnk_18;
    /* 1c */ s32 mCurBuffer;
    /* 20 */ u32 mChBitMask;
    /* 24 */ u32 mPlayChBitMask;
    /* 28 */ u32 mCapBitMask;
    /* 2c */ s32 mAlarmNo;
    /* 30 */ s32 mInterval;
    /* 34 */ NNSSndCaptureCallback mCallback;
    /* 38 */ void *mCallbackArg;
    /* 3c */ NNSSndFader mFader;
    /* 4c */ u32 mFadeOutFlag;
    /* 50 */ s32 mVolume;
} CaptureParam;

void InitCaptureState(void);
void SymbolDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void FatDisposeCallback(void *mem, u32 size, void *data1, u32 data2);

#include "wireless_library_init_and_messaging.h"

extern OSMessageQueue sMesgQ;
extern CaptureParam sCapParam;

void NNSi_SndCaptureEndSleep(void);
void NNSi_SndCaptureBeginSleep(void);
void NNSi_SndCaptureStop(void);
void NNSi_SndCaptureMain(void);
