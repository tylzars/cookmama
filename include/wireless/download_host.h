#pragma once

#include "types.h"
#include "code_02011324.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

s16 *ResetDownloadState(void);
void UpdateDownloadHost(void);
void StopDownloadHost(void);
s32 GetDownloadState(void);
void UpdateLinkLevelIcon(void);
