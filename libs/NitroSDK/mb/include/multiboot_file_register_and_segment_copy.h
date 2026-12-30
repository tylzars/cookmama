#pragma once

#include "types.h"
#include "multiboot_communication.h"

typedef struct MBGameRegistry {
    /* 00 */ const char *mRomFilePathp;
    /* 04 */ const u16 *mGameNamep;
    /* 08 */ const void *mGameIntroductionp;
    /* 0c */ const u8 *mIconCharPathp;
    /* 10 */ const u8 *mIconPalettePathp;
    /* 14 */ u32 mGgid;
    /* 18 */ u8 mMaxPlayerNum;
    /* 19 */ u8 mPad[3];
    /* 1c */ u8 mUserParam[0x20];
} MBGameRegistry;

typedef struct MBiSegmentHeaderInfo {
    /* 00 */ u32 mRomSrc;
    /* 04 */ u8 *mMemSrc;
    /* 08 */ u8 *mMemDst;
    /* 0c */ u32 mLen;
} MBiSegmentHeaderInfo;

void MBi_MakeDownloadFileInfo(DownloadFileEntry *record, SegmentBuffer *source);
BOOL MB_RegisterFile(u8 *rangeTable, SegmentBuffer *source);
void MBi_ReadSegmentHeader(MBiSegmentHeaderInfo *segmentHeader, u32 offsetStart, u32 offsetEnd, BOOL fillFlag);

extern const u32 MBi_defaultLoadSegList[];
