#pragma once

#include "types.h"
#include "wireless/wireless_link_level_and_static_init.h"

void *FreeMultiBootFileBuffer(void);

u16 GetMultiBootChildMask(u32 index);

struct OwnerNickName;
struct MultiBootChildEvent;
struct MultiBootParentHeader;

struct MultiBootChildEvent {
    /* 0 */ u16 mErrorCode;
    /* 2 */ u8 pad_02[0x8];
    /* a */ u8 mMacAddress[6];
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
extern u8 gMultiBootWork[0xb100];

// Answers to a multiboot child (MB_CommResponseRequest).
#define MULTIBOOT_RESPONSE_SEND 2
#define MULTIBOOT_RESPONSE_BOOT 3
#define MULTIBOOT_RESPONSE_ACCEPT 1
#define MULTIBOOT_RESPONSE_REFUSE 0

// What GetMultiBootChildState returns.
#define MULTIBOOT_CHILD_NONE 0
#define MULTIBOOT_CHILD_CONNECTED 1
#define MULTIBOOT_CHILD_REQUESTED 2
#define MULTIBOOT_CHILD_DOWNLOAD_PENDING 3
#define MULTIBOOT_CHILD_DOWNLOADING 4
#define MULTIBOOT_CHILD_SENT 5
#define MULTIBOOT_CHILD_BOOTED 6
void StopDownloadWireless(void);
void BootMultiBootChild(s32 aid, s32 dropOthers);
void StartMultiBootDownloads(void);
void StartMultiBootChildDownload(s32 aid);
s32 StartDownloadWireless(s32 autoDownload);
void RefuseMultiBootChild(s32 aid);
s32 GetLowestSetBit(s32 mask);
BOOL RegisterMultiBootFile(u8 *registry);
s32 InitMultiBootParentComm(struct OwnerNickName *nickName, s32 nameLength, s32 favoriteColor);

#include "multiboot_communication.h"

struct MultiBootChildEvent;
struct MultiBootHeaderCopy;
struct MultiBootChildRecord;

struct MultiBootHeaderCopy {
    /* 0 */ s32 pad_00[1];
    /* 4 */ u16 mRequestedMask;
    /* 6 */ u16 mDownloadPendingMask;
    /* 8 */ u16 mDownloadStartedMask;
    /* a */ u16 mSendCompleteMask;
    /* c */ u16 mBootedMask;
    /* e */ u8 pad_0e[0x2];
};

struct MultiBootChildRecord {
    /* 00 */ MBUserInfo mUser;
    /* 16 */ u8 mMacAddress[6];
    /* 1c */ u16 mAid;
};

extern struct MultiBootChildRecord gMultiBootChildren[];

void MultiBootParentStateCallback(s32 aid, s32 code, struct MultiBootChildEvent *event);
s32 GetMultiBootChildState(s32 aid);
void AcceptMultiBootChildRequest(s32 aid);
