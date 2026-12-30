#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_communication.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_state.h"
#include "wireless/wireless_session.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/deep_fry.h"
#include "system/touch.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"
#include "file_command_translation.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "file_open_and_close.h"
#include "file_lookup_open_and_read_request.h"
#include "multiboot_file_register_and_segment_copy.h"
#include "multiboot_segment_read.h"
#include "thread_scheduler.h"
#include "wireless_callback_registration.h"
#include "dma_busy_and_transfer_wait.h"
#include "wireless/wireless_link_level_and_static_init.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_next_group_id.h"
#include "system/memory_and_string_wrappers.h"

struct MultiBootChildRecord gMultiBootChildren[4];

void AcceptMultiBootChildRequest(s32 aid) {
    u16 keepMask;

    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_ACCEPT) != 0) {
        return;
    }
    keepMask = ~(1 << aid);
    SaveAndDisableInterrupts();
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    RestoreSavedInterrupts();
    MB_DisconnectChild(aid);
}

s32 GetMultiBootChildState(s32 aid) {
    u16 aidBit;
    struct MultiBootHeaderCopy header;

    SaveAndDisableInterrupts();
    aidBit = 1 << aid;
    if ((gMultiBootHeader.mMask & aidBit) == 0) {
        RestoreSavedInterrupts();
        return MULTIBOOT_CHILD_NONE;
    }
    MI_CpuCopy8(&gMultiBootHeader, &header, 0xe);
    RestoreSavedInterrupts();
    if ((header.mRequestedMask & aidBit) != 0) {
        return MULTIBOOT_CHILD_REQUESTED;
    }
    if ((header.mDownloadPendingMask & aidBit) != 0) {
        return MULTIBOOT_CHILD_DOWNLOAD_PENDING;
    }
    if ((header.mDownloadStartedMask & aidBit) != 0) {
        return MULTIBOOT_CHILD_DOWNLOADING;
    }
    if ((header.mSendCompleteMask & aidBit) != 0) {
        return MULTIBOOT_CHILD_SENT;
    }
    return (header.mBootedMask & aidBit) != 0 ? MULTIBOOT_CHILD_BOOTED : MULTIBOOT_CHILD_CONNECTED;
}

void MultiBootParentStateCallback(s32 aid, s32 code, struct MultiBootChildEvent *event) {
    u16 keepMask;
    u8 *childUser;
    u16 errorKeepMask;

    switch (code) {
        case MULTIBOOT_PARENT_CHILD_CONNECTED:
            if (GetWirelessState() != WIRELESS_SESSION_MULTIBOOT_ENTRY) {
                return;
            }
            gMultiBootHeader.mMask = gMultiBootHeader.mMask | (1 << aid);
            gMultiBootChildren[aid - 1].mMacAddress[0] = event->mMacAddress[0];
            gMultiBootChildren[aid - 1].mMacAddress[1] = event->mMacAddress[1];
            gMultiBootChildren[aid - 1].mMacAddress[2] = event->mMacAddress[2];
            gMultiBootChildren[aid - 1].mMacAddress[3] = event->mMacAddress[3];
            gMultiBootChildren[aid - 1].mMacAddress[4] = event->mMacAddress[4];
            gMultiBootChildren[aid - 1].mMacAddress[5] = event->mMacAddress[5];
            gMultiBootChildren[aid - 1].mAid = aid;
            return;
        case MULTIBOOT_PARENT_CHILD_DISCONNECTED:
            if (GetMultiBootChildState(aid) == MULTIBOOT_CHILD_BOOTED) {
                return;
            }
            keepMask = ~(1 << aid);
            SaveAndDisableInterrupts();
            gMultiBootHeader.mMask &= keepMask;
            gMultiBootHeader.mRequestedMask &= keepMask;
            gMultiBootHeader.mDownloadPendingMask &= keepMask;
            gMultiBootHeader.mDownloadStartedMask &= keepMask;
            gMultiBootHeader.mSendCompleteMask &= keepMask;
            gMultiBootHeader.mBootedMask &= keepMask;
            RestoreSavedInterrupts();
            return;
        case MULTIBOOT_PARENT_CHILD_REQUESTED:
            if (GetWirelessState() != WIRELESS_SESSION_MULTIBOOT_ENTRY &&
                GetWirelessState() != WIRELESS_SESSION_MULTIBOOT_SENDING) {
                RefuseMultiBootChild(aid);
                return;
            }
            gMultiBootHeader.mMask = gMultiBootHeader.mMask & ~(1 << aid);
            gMultiBootHeader.mRequestedMask = gMultiBootHeader.mRequestedMask | (1 << aid);
            AcceptMultiBootChildRequest(aid);
            childUser = MB_CommGetChildUser(aid);
            if (childUser == NULL) {
                return;
            }
            MI_CpuCopy8(childUser, &gMultiBootChildren[aid - 1], sizeof(MBUserInfo));
            return;
        case MULTIBOOT_PARENT_CHILD_WAITING:
            gMultiBootHeader.mRequestedMask = gMultiBootHeader.mRequestedMask & ~(1 << aid);
            gMultiBootHeader.mDownloadPendingMask = gMultiBootHeader.mDownloadPendingMask | (1 << aid);
            if (gMultiBootAutoDownload != FALSE) {
                StartMultiBootChildDownload(aid);
                return;
            }
            if (GetWirelessState() != WIRELESS_SESSION_MULTIBOOT_SENDING) {
                return;
            }
            StartMultiBootChildDownload(aid);
            return;
        case MULTIBOOT_PARENT_DOWNLOAD_STARTED:
            gMultiBootHeader.mDownloadPendingMask = gMultiBootHeader.mDownloadPendingMask & ~(1 << aid);
            gMultiBootHeader.mDownloadStartedMask = gMultiBootHeader.mDownloadStartedMask | (1 << aid);
            return;
        case MULTIBOOT_PARENT_DOWNLOAD_DONE:
            gMultiBootHeader.mDownloadStartedMask = gMultiBootHeader.mDownloadStartedMask & ~(1 << aid);
            gMultiBootHeader.mSendCompleteMask = gMultiBootHeader.mSendCompleteMask | (1 << aid);
            SetWirelessState(WIRELESS_SESSION_MULTIBOOT_ENTRY);
            return;
        case MULTIBOOT_PARENT_CHILD_BOOTED:
            gMultiBootHeader.mSendCompleteMask = gMultiBootHeader.mSendCompleteMask & ~(1 << aid);
            gMultiBootHeader.mBootedMask = gMultiBootHeader.mBootedMask | (1 << aid);
            if (gMultiBootHeader.mSendCompleteMask != 0) {
                return;
            }
            if (GetWirelessState() != WIRELESS_SESSION_MULTIBOOT_BOOTING) {
                return;
            }
            MB_EndToIdle();
            return;
        case MULTIBOOT_PARENT_ENDED:
            FreeMultiBootFileBuffer();
            if (GetWirelessState() == WIRELESS_SESSION_MULTIBOOT_BOOTING) {
                SetWirelessState(WIRELESS_SESSION_MULTIBOOT_BOOTED);
                return;
            }
            SetWirelessState(WIRELESS_SESSION_NONE);
            return;
        case MULTIBOOT_PARENT_ERROR:
            switch (event->mErrorCode) {
                case MULTIBOOT_ERROR_RECOVERABLE:
                    if (GetWirelessState() == WIRELESS_SESSION_MULTIBOOT_SENDING) {
                        SetWirelessState(WIRELESS_SESSION_MULTIBOOT_ENTRY);
                    }
                    errorKeepMask = ~(1 << aid);
                    SaveAndDisableInterrupts();
                    gMultiBootHeader.mMask &= errorKeepMask;
                    gMultiBootHeader.mRequestedMask &= errorKeepMask;
                    gMultiBootHeader.mDownloadPendingMask &= errorKeepMask;
                    gMultiBootHeader.mDownloadStartedMask &= errorKeepMask;
                    gMultiBootHeader.mSendCompleteMask &= errorKeepMask;
                    gMultiBootHeader.mBootedMask &= errorKeepMask;
                    RestoreSavedInterrupts();
                    break;
                case 1:
                case 2:
                case MULTIBOOT_ERROR_FATAL:
                    SetWirelessState(WIRELESS_SESSION_ERROR);
                    break;
            }
            return;
        case MULTIBOOT_PARENT_STARTED:
        case MULTIBOOT_PARENT_CHILD_REFUSED:
        case MULTIBOOT_PARENT_CHILD_ENTERED:
        case MULTIBOOT_PARENT_BOOT_ACKED:
        case MULTIBOOT_PARENT_ENTRY_FULL:
            break;
        default:
            OS_Terminate();
            break;
    }
}

s32 gMultiBootAutoDownload;
struct MultiBootParentHeader gMultiBootHeader;

const u8 gZeroBytes[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u16 *gMultiBootMaskPointers[6] = {
    &gMultiBootHeader.mMask,
    &gMultiBootHeader.mRequestedMask,
    &gMultiBootHeader.mDownloadPendingMask,
    &gMultiBootHeader.mDownloadStartedMask,
    &gMultiBootHeader.mSendCompleteMask,
    &gMultiBootHeader.mBootedMask,
};
SegmentBuffer *gMultiBootFileBuffer;

static inline void clearChildBit(s32 aidBit) {
    u16 keepMask = ~aidBit;

    SaveAndDisableInterrupts();
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    RestoreSavedInterrupts();
}

static inline void dropChild(s32 aid, s32 aidBit) {
    clearChildBit(aidBit);
    MB_DisconnectChild(aid);
}

s32 InitMultiBootParentComm(struct OwnerNickName *nickName, s32 nameLength, s32 favoriteColor) {
    s32 tgid;
    MBUserInfo userInfo;

    MI_CpuCopy8(nickName, userInfo.mName, nameLength << 1);
    userInfo.mUnk_00 = (u8) favoriteColor;
    userInfo.mNameLength = nameLength;
    userInfo.mChildNo = 0;
    MI_CpuCopy8(gZeroBytes, &gMultiBootHeader, 0xe);
    tgid = GetNextTgid();
    MI_CpuFill8(gMultiBootWork, 0, sizeof(gMultiBootWork));
    if (MB_Init((u32) gMultiBootWork, &userInfo, WIRELESS_GGID, tgid, 2) != 0) {
        return -1;
    }
    MB_SetParentCommParam(0x100, 4);
    MB_CommSetParentStateCallback((void (*)()) MultiBootParentStateCallback);
    SetWirelessState(WIRELESS_SESSION_IDLE);
    return 0;
}

BOOL RegisterMultiBootFile(u8 *registry) {
    s32 size;
    void *buffer;
    FSFile file;

    SetWirelessState(WIRELESS_SESSION_MULTIBOOT_ENTRY);
    if (*(s32 *) (registry) == 0) {
        SetWirelessState(WIRELESS_SESSION_ERROR);
        return FALSE;
    }
    FS_InitFile(&file);
    if (FS_OpenFile(&file, *(char **) registry) == 0) {
        SetWirelessState(WIRELESS_SESSION_ERROR);
        return FALSE;
    }
    size = MB_GetSegmentLength(&file);
    if (size == 0) {
        SetWirelessState(WIRELESS_SESSION_ERROR);
        return FALSE;
    }
    buffer = AllocMemory(size, 0, 0x10);
    gMultiBootFileBuffer = buffer;
    if (buffer == NULL) {
        return FALSE;
    }
    if (MB_ReadSegment(&file, buffer, size) == 0) {
        FS_CloseFile(&file);
    }
    if (MB_RegisterFile(registry, gMultiBootFileBuffer) == 0) {
        FS_CloseFile(&file);
        SetWirelessState(WIRELESS_SESSION_ERROR);
        return FALSE;
    }
    FS_CloseFile(&file);
    return TRUE;
}

s32 GetLowestSetBit(s32 mask) {
    u16 bit;

    for (bit = 0; bit < 0x10; bit++) {
        if ((mask & (1 << bit)) != 0) {
            return (u16) (s32) bit;
        }
    }
    return 0;
}

void RefuseMultiBootChild(s32 aid) {
    s32 keepMask;

    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_REFUSE) == 0) {
        dropChild(aid, 1 << aid);
        return;
    }
    SaveAndDisableInterrupts();
    keepMask = ~(1 << aid);
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    RestoreSavedInterrupts();
}

s32 StartDownloadWireless(s32 autoDownload) {
    gMultiBootAutoDownload = autoDownload;
    return StartWireless(WIRELESS_MODE_DOWNLOAD_PARENT, WIRELESS_SESSION_STARTING);
}

void StartMultiBootChildDownload(s32 aid) {
    u16 aidBit;
    s32 keepMask;

    aidBit = 1 << aid;
    if ((gMultiBootHeader.mDownloadPendingMask & aidBit) == 0) {
        return;
    }
    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_SEND) == 0) {
        dropChild(aid, 1 << aid);
        return;
    }
    SaveAndDisableInterrupts();
    keepMask = ~aidBit;
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask |= aidBit;
    RestoreSavedInterrupts();
}

void StartMultiBootDownloads(void) {
    u16 aid;
    s32 started;
    s32 aidBit;
    s32 pending;

    started = 0;
    for (aid = 0; aid < 0x10; aid++) {
        aidBit = 1 << aid;
        pending = gMultiBootHeader.mDownloadPendingMask & aidBit;
        if (pending != 0) {
            if (gMultiBootAutoDownload != FALSE) {
                if (GetMultiBootChildState(aid) == MULTIBOOT_CHILD_CONNECTED) {
                    dropChild(aid, aidBit);
                }
            } else if ((gMultiBootHeader.mRequestedMask & aidBit) == 0) {
                if (pending == 0) {
                    dropChild(aid, aidBit);
                } else {
                    StartMultiBootChildDownload(aid);
                    started = 1;
                }
            }
        }
    }
    if (started == 0) {
        return;
    }
    SetWirelessState(WIRELESS_SESSION_MULTIBOOT_SENDING);
}

// Boots the child if its send is complete; dropOthers first disconnects the other children.
void BootMultiBootChild(s32 aid, s32 dropOthers) {
    u16 other;
    s32 otherBit;
    s32 aidBit;

    if (dropOthers != FALSE) {
        for (other = 0; other < 0x10; other++) {
            if (other != aid) {
                otherBit = 1 << other;
                if ((gMultiBootHeader.mMask & otherBit) != 0 || (gMultiBootHeader.mRequestedMask & otherBit) != 0 ||
                    (gMultiBootHeader.mDownloadPendingMask & otherBit) != 0 ||
                    (gMultiBootHeader.mDownloadStartedMask & otherBit) != 0 ||
                    (gMultiBootHeader.mSendCompleteMask & otherBit) != 0) {
                    dropChild(other, otherBit);
                }
            }
        }
    }
    aidBit = 1 << aid;
    if ((gMultiBootHeader.mSendCompleteMask & aidBit) == 0) {
        return;
    }
    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_BOOT) == 0) {
        dropChild(aid, aidBit);
    }
    if (dropOthers == FALSE) {
        return;
    }
    SetWirelessState(WIRELESS_SESSION_MULTIBOOT_BOOTING);
}

void StopDownloadWireless(void) {
    FreeMultiBootFileBuffer();
    StopWireless();
}

u16 GetMultiBootChildMask(u32 index) {
    return *gMultiBootMaskPointers[index];
}

u8 gMultiBootWork[45312];

void *FreeMultiBootFileBuffer(void) {
    void *buffer;

    buffer = gMultiBootFileBuffer;
    if (!buffer) {
        return buffer;
    }
    FreeMemory(buffer);
    gMultiBootFileBuffer = NULL;
    return &gMultiBootFileBuffer;
}
