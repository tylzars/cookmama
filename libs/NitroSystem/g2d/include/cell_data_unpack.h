#pragma once

#include "types.h"

#define CELL_ANIM_PLAY_ONCE 1
#define TEXT_CANVAS_FLAG_TOP 0x40
#define TEXT_CANVAS_FLAG_MIDDLE 0x80
#define TEXT_CANVAS_FLAG_BOTTOM 0x100
#define TEXT_CANVAS_FLAG_LEFT 0x200
#define TEXT_CANVAS_FLAG_CENTER 0x400
#define TEXT_CANVAS_FLAG_RIGHT 0x800

// Two words.
typedef struct NNSG2dCellVramTransferData {
    /* 00 */ u32 mSrcDataOffset;
    /* 04 */ u32 mSzByte;
} NNSG2dCellVramTransferData;

typedef struct NNSG2dVramTransferData {
    /* 00 */ u32 mSzByteMax;
    /* 04 */ NNSG2dCellVramTransferData *mPCellTransferDataArray;
} NNSG2dVramTransferData;

struct ExtendedCellBlock;

typedef struct NNSG2dCellDataBank {
    /* 00 */ u16 mNumCells;
    /* 02 */ u16 mCellBankAttr;
    /* 04 */ u32 mPCellDataArrayHead;
    /* 08 */ u32 mMappingMode;
    /* 0c */ NNSG2dVramTransferData *mPVramTransferData;
    /* 10 */ u32 mUnk_10;
    /* 14 */ struct ExtendedCellBlock *mExtendedBlock;
} NNSG2dCellDataBank;

typedef struct NNSG2dCellOAMAttrData {
    /* 00 */ u16 mAttr0;
    /* 02 */ u16 mAttr1;
    /* 04 */ u16 mAttr2;
} NNSG2dCellOAMAttrData;

// Cell of a cell bank: the count, the attribute entries, then the bounds (absent when bit 0 of the bank's mCellBankAttr
// is clear).
typedef struct NNSG2dCellDataWithBR {
    /* 00 */ u16 mNumOAMAttrs;
    /* 02 */ u16 mCellAttr;
    /* 04 */ NNSG2dCellOAMAttrData *mPOamAttrArray;
    /* 08 */ s16 mMaxX;
    /* 0a */ s16 mMaxY;
    /* 0c */ s16 mMinX;
    /* 0e */ s16 mMinY;
} NNSG2dCellDataWithBR;

NNSG2dCellDataWithBR *NNS_G2dGetCellDataByIdx(NNSG2dCellDataBank *bank, u32 idx);
