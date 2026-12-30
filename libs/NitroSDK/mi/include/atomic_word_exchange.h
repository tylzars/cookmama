#pragma once

#include "lock_word_and_bus_ownership.h"
#include "types.h"

s32 MI_SwapWord(u16 value, OSLockWord *lockWord);
