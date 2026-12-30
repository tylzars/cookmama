#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct TextParams;
s32 CreateTextFromTable(s32 index, void *files);
struct TextParams *SetupTextParams(s32 index);
struct TextParams *GetTextParams(s32 index);
