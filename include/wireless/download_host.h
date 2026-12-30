#pragma once

#include "types.h"
#include "multiboot_file_register_and_segment_copy.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

s16 *ResetDownloadState(void);
void UpdateDownloadHost(void);
void StopDownloadHost(void);
s32 GetDownloadState(void);
void UpdateLinkLevelIcon(void);

// Progress of hosting the demo download.
#define DOWNLOAD_STATE_IDLE 0
#define DOWNLOAD_STATE_STARTING 1
#define DOWNLOAD_STATE_SERVING 2
#define DOWNLOAD_STATE_STOPPED 3

// States of the link level icon task.
#define LINK_ICON_WAIT_DOWNLOAD 0
#define LINK_ICON_SHOWN 1
#define LINK_ICON_REMOVE 2
