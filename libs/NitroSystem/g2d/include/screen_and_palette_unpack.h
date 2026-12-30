#pragma once

#include "types.h"

#define FONT_FILE_MAGIC 0x4e465452

typedef struct NNSG2dPaletteData {
    /* 00 */ u32 mFmt;
    /* 04 */ s32 mExtendedPlt;
    /* 08 */ u32 mSzByte;
    /* 0c */ void *mRawData;
} NNSG2dPaletteData;

typedef struct NNSG2dBinaryFileHeader {
    /* 00 */ u32 mSignature;
    /* 04 */ u16 mByteOrder;
    /* 06 */ u16 mVersion;
    /* 08 */ u8 mFileSize[4];
    /* 0c */ u16 mHeaderSize;
    /* 0e */ u16 mDataBlocks;
} NNSG2dBinaryFileHeader;

// The header of each part of a binary file: its kind, which FindPartByTag compares, and its size.
typedef struct NNSG2dBinaryBlockHeader {
    /* 00 */ u32 mKind;
    /* 04 */ u32 mSize;
} NNSG2dBinaryBlockHeader;

void NNS_G2dUnpackNCL(NNSG2dPaletteData *pPlttData);
BOOL GetUnpackedPaletteData(NNSG2dBinaryFileHeader *file, NNSG2dPaletteData **data);
u32 NNS_G2dGetUnpackedScreenData(NNSG2dBinaryFileHeader *pNscrFile, void *ppScrData);
