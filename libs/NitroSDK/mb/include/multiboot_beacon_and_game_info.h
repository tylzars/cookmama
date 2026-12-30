#pragma once

#include "types.h"

// Values of GameInfoList.mState, the step of the beacon sender.
enum {
    GAME_INFO_SEND_STATE_IDLE = 0,
    GAME_INFO_SEND_STATE_PICK_ENTRY = 1,
    GAME_INFO_SEND_STATE_INIT_FIXED = 2,
    GAME_INFO_SEND_STATE_SEND_FIXED = 3,
    GAME_INFO_SEND_STATE_INIT_VOLATILE = 4,
    GAME_INFO_SEND_STATE_SEND_VOLATILE = 5,
    GAME_INFO_SEND_STATE_NO_ACTION = 6,
};

// GameInfoBlock.mDataAttr of a block with the part that changes while the game runs.
#define MULTIBOOT_DATA_ATTR_VOLATILE 2

typedef struct MBUserInfo {
    /* 00 */ u8 mFavoriteColor : 4;
    /* 00 */ u8 mChildNo : 4;
    /* 01 */ u8 mNameLength;
    /* 02 */ u16 mName[10];
} MBUserInfo;

typedef struct GameInfoBlock {
    /* 00 */ u32 mGgid;
    /* 04 */ u8 mDataAttr : 2;
    /* 04 */ u8 mFileNo : 6;
    /* 05 */ u8 mSeqNoFixed;
    /* 06 */ u8 mSeqNoVolat;
    /* 07 */ u8 mSequence;
    /* 08 */ u16 mChecksum;
    /* 0a */ u8 mFlagmentNoOrPlayerNum;
    /* 0b */ u8 mFlagmentMaxNum;
    /* 0c */ union {
        u16 mH;
        u8 mB;
    } mSizeOrPlayerFlag;
    /* 0e */ u16 mDataOrChangeFlag;
    /* 10 */ MBUserInfo mMember[4];
    /* 68 */ u8 mUserVolatData[8];
} GameInfoBlock;

typedef struct WMBssDesc {
    /* 00 */ u16 mLength;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 mBssid[6];
    /* 0a */ u16 mSsidLength;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 mUnk_12[0x2e];
    /* 40 */ u16 mUnk_40;
    /* 42 */ u8 mUnk_42[6];
    /* 48 */ u16 mUnk_48;
    /* 4a */ u8 mUnk_4a;
    /* 4b */ u8 mUnk_4b;
    /* 4c */ u8 mUnk_4c[0x74];
} WMBssDesc;

typedef struct GameInfoEntry {
    /* 000 */ u8 mIcon[0x220];
    /* 220 */ u8 mParent[0x16];
    /* 236 */ u8 mMaxPlayerNum;
    /* 237 */ u8 mUnk_237;
    /* 238 */ u16 mGameName[0x30];
    /* 298 */ u8 mGameIntroduction[0xc0];
    /* 358 */ u8 mNowPlayerNum;
    /* 359 */ u8 mUnk_359;
    /* 35a */ u16 mNowPlayerFlag;
    /* 35c */ u16 mChangePlayerFlag;
    /* 35e */ u8 mMember[0x14a];
    /* 4a8 */ u8 mUserVolatData[8];
    /* 4b0 */ u16 mBroadcastedPlayerFlag;
    /* 4b2 */ u8 mDataAttr;
    /* 4b3 */ u8 mSeqNoFixed;
    /* 4b4 */ u8 mSeqNoVolat;
    /* 4b5 */ u8 mFileNo;
    /* 4b6 */ u8 mPad[2];
    /* 4b8 */ u32 mGgid;
    /* 4bc */ struct GameInfoEntry *mNext;
    /* 4c0 */ WMBssDesc mBssDesc;
    /* 580 */ u32 mUnk_580;
    /* 584 */ u32 mUnk_584;
    /* 588 */ u16 mUnk_588;
    /* 58a */ s16 mUnk_58a;
    /* 58c */ u16 mUnk_58c;
    /* 58e */ u8 mUnk_58e;
    /* 58f */ u8 mUnk_58f;
} GameInfoEntry;

typedef struct GameInfoList {
    /* 00 */ GameInfoEntry *mFirst;
    /* 04 */ GameInfoEntry *mCurrent;
    /* 08 */ u8 *mSrcp;
    /* 0c */ u8 mState;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mSeqNoVolat;
    /* 0f */ u8 mFlagmentNo;
    /* 10 */ u8 mFlagmentMaxNum;
    /* 11 */ u8 mNextSequence;
} GameInfoList;

void MBi_InitSendVolatBeacon(void);
void MBi_SendFixedBeacon(u32 ggid, u16 tgid, u32 attr);
void MBi_InitSendFixedBeacon(void);
u32 MBi_ReadyBeaconSendStatus(void);
void MB_SendGameInfoBeacon(s32 ggid, u16 tgid, s32 attr);
void MBi_ClearSendStatus(void);
