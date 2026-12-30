#include "wireless/download_host.h"
#include "wireless/wireless_state.h"
#include "wireless/wireless_link_level_and_static_init.h"
#include "wireless/wireless_session.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "system/task_list_save_and_start_up.h"
#include "menu/info_pages.h"

const MBGameRegistry gDownloadRegistry = {
    "data/is/dl/Child_0.srl",
    L"Cooking Mama",
    L"Cooking Mama Demo Recipe",
    (const u8 *) "data/is/dl/game_icon.nbfc",
    (const u8 *) "data/is/dl/game_icon.nbfp",
    WIRELESS_GGID,
    5,
};

s16 gDownloadState;
s32 data_0210b19c;

s16 *ResetDownloadState(void) {
    gDownloadState = DOWNLOAD_STATE_IDLE;
    return &gDownloadState;
}

void UpdateDownloadHost(void) {
    s32 state;
    s32 childMask;

    state = GetWirelessState();
    switch (state) {
        case WIRELESS_SESSION_NONE:
            if (StartDownloadWireless(TRUE) == 1) {
                return;
            }
            gDownloadState = DOWNLOAD_STATE_STARTING;
            data_0210b19c = 0;
            break;
        case WIRELESS_SESSION_IDLE:
            if (StartMultiBootParent((u8 *) &gDownloadRegistry) != 0) {
                return;
            }
            StartMultiBootDownloads();
            break;
        case WIRELESS_SESSION_MULTIBOOT_ENTRY:
            gDownloadState = DOWNLOAD_STATE_SERVING;
            childMask = GetMultiBootChildMask(4);
            if (childMask == 0) {
                return;
            }
            BootMultiBootChild(GetLowestSetBit(childMask), FALSE);
            break;
    }
}

void StopDownloadHost(void) {
    gDownloadState = DOWNLOAD_STATE_STOPPED;
    SetWirelessState(WIRELESS_SESSION_NONE);
    StopDownloadWireless();
}

s32 GetDownloadState(void) {
    return gDownloadState;
}

void UpdateLinkLevelIcon(void) {
    struct LinkLevelIconWork *work;
    s32 state;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case LINK_ICON_WAIT_DOWNLOAD:
            if (gDownloadState == DOWNLOAD_STATE_IDLE) {
                return;
            }
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, GetLevelIconFiles(), 0, -1, 0);
            PlacePicture(work->mPicture, 0xf6, 0xb6, 0);
            work->mState = work->mState + 1;
            break;
        case LINK_ICON_SHOWN:
            if ((u16) GetWirelessState() != WIRELESS_SESSION_NONE) {
                SetPictureAlpha(work->mPicture, 0x1f);
                if (GetWirelessLinkLevel() < 4u) {
                    SetPictureCell(work->mPicture, GetWirelessLinkLevel());
                }
            } else {
                SetPictureAlpha(work->mPicture, 0);
            }
            if (gDownloadState == DOWNLOAD_STATE_STOPPED) {
                work->mState = work->mState + 1;
            }
            break;
        case LINK_ICON_REMOVE:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}
