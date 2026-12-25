#pragma once

#include "types.h"
#include "code_02012770.h"

typedef struct MBGameRegistry {
    /* 00 */ u32 mRomFilePathp;
    /* 04 */ const u16 *mGameNamep;
    /* 08 */ const void *mGameIntroductionp;
    /* 0c */ const u8 *mIconCharPathp;
    /* 10 */ const u8 *mIconPalettePathp;
    /* 14 */ u32 mGgid;
    /* 18 */ u8 mMaxPlayerNum;
} MBGameRegistry;

typedef struct MBiSegmentHeaderInfo {
    /* 00 */ u32 mRomSrc;
    /* 04 */ u8 *mMemSrc;
    /* 08 */ u8 *mMemDst;
    /* 0c */ u32 mLen;
} MBiSegmentHeaderInfo;

void MBi_MakeDownloadFileInfo(Unk0200fbc4D *record, SegmentBuffer *source);
s32 MB_RegisterFile(u8 *rangeTable, SegmentBuffer *source);
void MBi_ReadSegmentHeader(MBiSegmentHeaderInfo *segmentHeader, u32 offsetStart, u32 offsetEnd, s32 fillFlag);
