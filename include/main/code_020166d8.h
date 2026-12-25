#pragma once

#include "types.h"
#include "code_0200ee24.h"

struct Unk02016898;
struct Unk02016978;
struct Unk02016c40;
struct Unk02016ca4;
struct Unk02016cf8;
struct Unk02016ee0;
struct Unk02016f28;
struct Unk02016fa8;
struct ScannedParent;
struct ScanBssDesc;
struct RandomState;

struct Unk02016898 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016978 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02016c40 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016ca4 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016cf8 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016ee0 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016f28 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016fa8 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
};

struct ScannedParent {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mBssid;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ u8 mUnk_24;
    /* 25 */ u8 mUnk_25;
    /* 26 */ u8 pad_26[0x2];
};

struct ScanBssDesc {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u8 mBssid[0x6];
    /* 0a */ u8 pad_0a[0x32];
    /* 3c */ u16 mGameInfoLength;
    /* 3e */ u8 pad_3e[0x6];
    /* 44 */ s32 mGgid;
    /* 48 */ u8 pad_48[0x8];
    /* 50 */ u8 mUserGameInfo[0x70];
};

struct RandomState {
    /* 0 */ u32 mValue;
    /* 4 */ s32 mMultiplier;
    /* 8 */ s32 mIncrement;
};

extern u16 gDecidedChannel;
extern u16 gNextTgid;
extern u16 gScannedParentUsed[];
extern ScanParam gScanParam;
extern struct ScannedParent gScannedParents[];
extern struct ScanBssDesc gScanBssDesc;

void StopWireless(void);
s32 StartMultiBootParent(u8 *registry);
s32 SetWirelessState(s32 state);
s32 StartWireless(s32 mode, s32 state);
s32 GetNextTgid(void);
void EndScanCallback(struct Unk02016898 *message);
void StartConnectCallback(struct Unk02016978 *message);
void ClearScannedParents(void);
void WirelessResetCallback(struct Unk02016c40 *message, s32 unused);
void PowerOffCallback(struct Unk02016ca4 *message, s32 unused);
void PowerOnCallback(struct Unk02016cf8 *message);
void InitScanParam(void);
void DisableCallback(struct Unk02016ee0 *message, s32 unused);
void EnableCallback(struct Unk02016f28 *message, s32 unused);
void StartScanCallback(struct Unk02016fa8 *message);

#include "code_0200efa4.h"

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

#include "main/code_0201662c.h"
#include "main/code_02018efc.h"

struct WirelessWork;

extern s32 gSavedInterrupts;
extern u16 data_020c627c[];
extern u16 data_020c628c[];
extern struct WirelessWork gWirelessStorage;
extern u8 gWmSystemBuffer[];
extern void *gMultiBootFileBuffer;

void FinishWireless(void);
void InitWirelessWork(void);
s32 CompareBytes(u8 *first, u8 *second, s32 size);
void CopyBytes(void *dest, u8 *source, s32 size);
void RestoreSavedInterrupts(void);
void SaveAndDisableInterrupts(void);
