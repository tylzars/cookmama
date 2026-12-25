#pragma once

#include "types.h"

struct OwnerNickName;
struct MultiBootChildEvent;
struct MultiBootParentHeader;

struct MultiBootChildEvent {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x8];
    /* a */ u8 mUnk_0a;
    /* b */ u8 mUnk_0b;
    /* c */ u8 mUnk_0c;
    /* d */ u8 mUnk_0d;
    /* e */ u8 mUnk_0e;
    /* f */ u8 mUnk_0f;
};

struct MultiBootParentHeader {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mMask;
    /* 4 */ u16 mRequestedMask;
    /* 6 */ u16 mDownloadPendingMask;
    /* 8 */ u16 mDownloadStartedMask;
    /* a */ u16 mSendCompleteMask;
    /* c */ u16 mBootedMask;
};

extern const u8 gZeroBytes[];
extern s32 gMultiBootAutoDownload;
extern struct MultiBootParentHeader gMultiBootHeader;
extern u8 gMultiBootWork[];

// Answers to a multiboot child (MB_CommResponseRequest).
#define MULTIBOOT_RESPONSE_SEND 2
#define MULTIBOOT_RESPONSE_BOOT 3
#define MULTIBOOT_RESPONSE_ACCEPT 1
#define MULTIBOOT_RESPONSE_REFUSE 0
void StopDownloadWireless(void);
void BootMultiBootChild(s32 aid, s32 dropOthers);
void StartMultiBootDownloads(void);
void StartMultiBootChildDownload(s32 aid);
s32 StartDownloadWireless(s32 autoDownload);
void RefuseMultiBootChild(s32 aid);
s32 GetLowestSetBit(s32 mask);
BOOL RegisterMultiBootFile(u8 *registry);
s32 InitMultiBootParentComm(struct OwnerNickName *nickName, s32 nameLength, s32 favoriteColor);
