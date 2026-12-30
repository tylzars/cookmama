#pragma once

#include "types.h"
#include "wireless_scan_start.h"
#include "wireless_library_init_and_messaging.h"

struct StartConnectMessage;
struct StartScanMessage;
struct ScannedParent;
struct ScanBssDesc;
struct RandomState;

struct StartConnectMessage {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mResultCode;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mReplyState;
    /* a */ u16 mOwnAid;
};

struct StartScanMessage {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mResultCode;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mReplyState;
};

struct ScannedParent {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mBssid[6];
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
void EndScanCallback(WirelessMessage *message);
void StartConnectCallback(struct StartConnectMessage *message);
void ClearScannedParents(void);
void WirelessResetCallback(WirelessMessage *message, s32 unused);
void PowerOffCallback(WirelessMessage *message, s32 unused);
void PowerOnCallback(WirelessMessage *message);
void InitScanParam(void);
void DisableCallback(WirelessMessage *message, s32 unused);
void EnableCallback(WirelessMessage *message, s32 unused);
void StartScanCallback(struct StartScanMessage *message);

#include "wireless_power_and_parent_setup.h"

struct StartParentMessage;
struct PortReceiveMessage;
struct MeasureChannelMessage;
struct OwnerNickName;
struct OwnerInfoStart;
struct MacAddress;
struct AidDataBuffer;

struct StartParentMessage {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mResultCode;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mReplyState;
};

struct PortReceiveMessage {
    /* 00 */ u8 pad_00[0x2];
    /* 02 */ u16 mResultCode;
    /* 04 */ u16 mState;
    /* 06 */ u8 pad_06[0x6];
    /* 0c */ s32 mData;
    /* 10 */ u16 mLength;
    /* 12 */ u16 mAid;
};

struct MeasureChannelMessage {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mResultCode;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mChannel;
    /* a */ u16 mBusyRatio;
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

struct MacAddress {
    /* 0 */ u16 mHalfwords[3];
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
void SetParentParameterCallback(WirelessMessage *message);
void StartParentCallback(struct StartParentMessage *message);
void PortReceiveCallback(struct PortReceiveMessage *message);
void StoreAidData(u32 aid, s32 data, s32 size);
void StartMpCallback(WirelessMessage *message);
void MeasureChannelCallback(struct MeasureChannelMessage *message);
void IndicationCallback(WirelessMessage *message);
BOOL TryStartChannelMeasure(void);
void InitParentParameter(s32 ggid);
s32 PickRandomChannel(u16 mask);
s32 MeasureNextChannel(s32 first);

#include "wireless/wireless_link_level_and_static_init.h"
#include "cooking/recipes_and_cooking_progress.h"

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
