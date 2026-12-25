#pragma once

#include "code_0200efa4.h"
#include "types.h"

struct Unk02017360;
struct Unk02017434;
struct Unk020175e4;
struct Unk020177bc;
struct Unk0201790c;
struct OwnerNickName;
struct OwnerInfoStart;
struct Unk02017b00;
struct MacAddress;
struct AidDataBuffer;

struct Unk02017360 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02017434 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
};

struct Unk020175e4 {
    /* 00 */ u8 pad_00[0x2];
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x6];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
};

struct Unk020177bc {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk0201790c {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct OwnerNickName {
    /* 00 */ s32 pad_00[5];
    /* 14 */ u16 mNickNameLength;
    /* 16 */ u8 pad_16[0x3a];
};

struct OwnerInfoStart {
    /* 0 */ u8 pad_00[0x1];
    /* 1 */ u8 mFavoriteColor;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02017b00 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct MacAddress {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x2];
};

struct AidDataBuffer {
    /* 0 */ u16 mHalfwords[256];
};

extern u16 gLowestBusyRatio;
extern u16 gLowestBusyChannelMask;
extern u32 gChannelRandomSeed;
extern ParentParameter gParentParameter;
extern u8 gMpSendBuffer[];
extern u8 gMpReceiveBuffer[];
extern struct AidDataBuffer gAidDataBuffers[];

s32 FindOrAddScannedParent(void);
void AdvanceScanChannel(void);
BOOL IsOwnGameParent(void);
void SetParentParameterCallback(struct Unk02017360 *message);
void StartParentCallback(struct Unk02017434 *message);
void PortReceiveCallback(struct Unk020175e4 *message);
void StoreAidData(u32 aid, s32 data, s32 size);
void StartMpCallback(struct Unk020177bc *message);
void MeasureChannelCallback(struct Unk0201790c *message);
void IndicationCallback(struct Unk02017b00 *message);
BOOL TryStartChannelMeasure(void);
void InitParentParameter(s32 ggid);
s32 PickRandomChannel(u16 mask);
s32 MeasureNextChannel(s32 first);
