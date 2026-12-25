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
