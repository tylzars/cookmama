#pragma once

#include "types.h"
#include "multiboot_request_data_pieces.h"
#include "code_0200e04c.h"
#include "code_0200ee24.h"

#define MULTIBOOT_GAME_INFO_BLOCK_SIZE 0x62
#define MULTIBOOT_FIXED_BLOCK_COUNT_WITH_ICON 9
#define MULTIBOOT_FIXED_BLOCK_COUNT_NO_ICON 4
#define MULTIBOOT_GAME_INFO_LIFETIME 0x1771
#define MULTIBOOT_LOCKED_SCAN_COUNT_UNIT 0x16
#define MULTIBOOT_LOCK_TIME_COUNT 0x321
#define MULTIBOOT_LOCK_NOT_FOUND_LIMIT 4
#define MULTIBOOT_SEQUENCE_REPEAT_LIMIT 3
#define MULTIBOOT_USER_NAME_LENGTH 10

typedef struct MBUserInfo {
    /* 00 */ u8 mUnk_00 : 4;
    /* 00 */ u8 mUnk_00b : 4;
    /* 01 */ u8 mNameLength;
    /* 02 */ u16 mName[10];
} MBUserInfo;

typedef struct MBiCacheInfo {
    /* 00 */ u32 mSrc;
    /* 04 */ u32 mLen;
    /* 08 */ u32 mPtr;
    /* 0c */ u32 mState;
} MBiCacheInfo;

typedef struct Unk0200fbc4H {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mUnk_04[12];
    /* 10 */ u32 mUnk_10;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19[23];
    /* 30 */ MBiCacheInfo mUnk_30[4];
} Unk0200fbc4H;

typedef struct SegmentBuffer {
    /* 000 */ u8 mUnk_000[32];
    /* 020 */ u32 mUnk_020;
    /* 024 */ u32 mMainEntryAddress;
    /* 028 */ u32 mMainRamRange[2];
    /* 030 */ u32 mUnk_030;
    /* 034 */ u32 mSubEntryAddress;
    /* 038 */ u32 mSubRamRange[2];
    /* 040 */ u8 mUnk_040[32];
    /* 060 */ u32 mUnk_060;
    /* 064 */ u8 mUnk_064[28];
    /* 080 */ u32 mUnk_080;
    /* 084 */ u8 mUnk_084[220];
    /* 160 */ u8 mAuthCode[136];
    /* 1e8 */ Unk0200fbc4H mCacheList;
    /* 258 */ u32 mCardMapping[1];
} SegmentBuffer;

typedef struct Unk02012770B {
    /* 00 */ u8 mUnk_0_0 : 4;
    /* 00 */ u8 mUnk_0_4 : 4;
    /* 01 */ u8 mUnk_01[21];
} Unk02012770B;

typedef struct MbSegmentInfo {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c : 1;
} MbSegmentInfo;

typedef struct Unk0200fbc4 {
    /* 00 */ u8 mUnk_00[16];
    /* 10 */ MBiCacheInfo *mUnk_10;
    /* 14 */ Unk0200fbc4H *mUnk_14;
    /* 18 */ u8 mUnk_18[8];
} Unk0200fbc4;

typedef struct Unk0200fbc4C {
    /* 00 */ u32 mUnk_00[3];
    /* 0c */ u16 mUnk_0c[3];
    /* 12 */ u16 mUnk_12;
    /* 14 */ u8 *mUnk_14;
    /* 18 */ struct SegmentBuffer *mUnk_18;
} Unk0200fbc4C;

typedef struct Unk0200fbc4D {
    /* 000 */ u32 mUnk_000;
    /* 004 */ u32 mUnk_004;
    /* 008 */ u8 mUnk_008[4];
    /* 00c */ MbSegmentInfo mUnk_00c[3];
    /* 03c */ u8 mUnk_03c[136];
    /* 0c4 */ u8 mUnk_0c4[32];
    /* 0e4 */ u8 mUnk_0e4[1203];
    /* 597 */ u8 mUnk_597;
    /* 598 */ u8 mUnk_598;
    /* 599 */ u8 mUnk_599;
    /* 59a */ u8 mUnk_59a[10];
    /* 5a4 */ Unk0200fbc4C mUnk_5a4;
    /* 5c0 */ u16 mUnk_5c0;
    /* 5c2 */ u16 mUnk_5c2;
    /* 5c4 */ u16 mUnk_5c4;
    /* 5c6 */ u16 mUnk_5c6;
    /* 5c8 */ u16 mUnk_5c8;
    /* 5ca */ u8 mUnk_5ca;
    /* 5cb */ u8 mUnk_5cb;
    /* 5cc */ Unk0200fbc4H *mUnk_5cc;
    /* 5d0 */ u32 *mUnk_5d0;
} Unk0200fbc4D;

typedef struct Unk0200ff24 {
    /* 0000 */ u8 mUnk_0000[0x400];
    /* 0400 */ u8 mUnk_0400[0xf00];
    /* 1300 */ MBUserInfo mUnk_1300;
    /* 1316 */ u16 mUnk_1316;
    /* 1318 */ u32 mChunkSize;
    /* 131c */ u32 mUnk_131c;
    /* 1320 */ u32 mUnk_1320;
    /* 1324 */ u8 mUnk_1324[28];
    /* 1340 */ Unk02012770B mUnk_1340[15];
    /* 148a */ u16 mUnk_148a[15];
    /* 14a8 */ u32 mUnk_14a8[15];
    /* 14e4 */ void (*mStateCallback)(s32 a, s32 b, s32 c);
    /* 14e8 */ s32 mChildState[15];
    /* 1524 */ u8 mEntryCount;
    /* 1525 */ u8 mSendEntryIndex;
    /* 1526 */ s8 mEntryOfChild[15];
    /* 1535 */ u8 mAssignedChildCount;
    /* 1536 */ u16 mAssignedChildMask;
    /* 1538 */ MbRequestPieceBuf mParentPieceBuffer;
    /* 1754 */ u16 mUnk_1754[15];
    /* 1772 */ u8 mUnk_1772[22];
    /* 1788 */ Unk0200fbc4D mEntries[16];
    /* 74c8 */ u32 mUnk_74c8;
    /* 74cc */ u8 mUnk_74cc[20];
    /* 74e0 */ u8 mTaskThreadBuffer[2048];
    /* 7ce0 */ Unk0200fbc4 mTaskInfo;
} Unk0200ff24;

extern ScanParam gScanParams;

static inline s32 SetMPData_inline(s32 d) {
    return (u8) d;
}

s32 MBi_SetMPData(WirelessMessageCallback callback, u32 data, u16 dataSize, u16 unusedValue, u16 childMask);
void MBi_SetMaxScanTime(u16 a);
void MB_DisconnectChild(u32 childIndex);
