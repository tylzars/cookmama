#include "graphics/vram_pool.h"
#include "system/random_font_files_and_number_text.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "terminate_by_endless_halt.h"
#include "touch_panel_init_and_auto_sampling.h"
#include "wireless/wireless_session.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "graphics/picture.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "touch_panel_calibration_and_sampling.h"

#define TOUCH_MOVE_Y_MINUS 1
#define TOUCH_MOVE_Y_PLUS 2
#define TOUCH_MOVE_X_MINUS 4
#define TOUCH_MOVE_X_PLUS 8

struct VramPoolTable gVramPools;
s32 gVramPoolBlockCounts[4];

void InitVramPool(s32 pool, s32 count, s32 size) {
    if (gVramPools.mPools[pool]) {
        return;
    }
    gVramPools.mPools[pool] = AllocMemory(count * sizeof(struct VramBlock), 0, 0x10);
    gVramPools.mPools[pool]->mOffset = 0;
    gVramPools.mPools[pool]->mSize = size;
    gVramPoolBlockCounts[pool] = count;
}

void FreeVramPool(s32 pool) {
    struct VramBlock *blocks;

    blocks = gVramPools.mPools[pool];
    if (!blocks) {
        return;
    }
    FreeMemory(blocks);
    gVramPools.mPools[pool] = NULL;
}

void FreeAllVramPools(void) {
    s32 pool;

    for (pool = 0; pool < 4; pool++) {
        FreeVramPool(pool);
    }
}

struct VramBlock *AllocVramBlock(s32 pool, u32 size) {
    struct VramBlock *block;
    struct VramBlock *rest;

    block = gVramPools.mPools[pool];
    if (block == NULL) {
        OS_Terminate();
    }
    while (TRUE) {
        if (block->mUsed == FALSE) {
            if (block->mSize == size) {
                block->mUsed = TRUE;
                break;
            }
            if (block->mSize > size) {
                rest = FindUnusedVramBlock(pool);
                rest->mPrev = block;
                rest->mNext = block->mNext;
                rest->mOffset = block->mOffset + size;
                rest->mSize = block->mSize - size;
                rest->mUsed = FALSE;
                if (block->mNext != NULL) {
                    block->mNext->mPrev = rest;
                }
                block->mNext = rest;
                block->mSize = size;
                block->mUsed = TRUE;
                break;
            }
        }
        if (block->mNext == NULL) {
            OS_Terminate();
        }
        block = block->mNext;
    }
    return block;
}

struct VramBlock *FindUnusedVramBlock(s32 pool) {
    struct VramBlock *blocks;
    s32 index;

    blocks = gVramPools.mPools[pool];
    for (index = 1; index < gVramPoolBlockCounts[pool]; index++) {
        if (!blocks[index].mPrev) {
            return &blocks[index];
        }
    }
    OS_Terminate();
    return NULL;
}

void FreeVramBlock(struct VramBlock *block) {
    struct VramBlock *next;
    struct VramBlock *after;
    struct VramBlock *prev;
    struct VramBlock *follow;

    block->mUsed = FALSE;
    next = block->mNext;
    if (next && next->mUsed == FALSE) {
        next->mPrev = NULL;
        block->mSize = block->mSize + block->mNext->mSize;
        block->mUsed = FALSE;
        block->mNext = block->mNext->mNext;
        after = block->mNext;
        if (after) {
            after->mPrev = block;
        }
    }
    prev = block->mPrev;
    if (!prev) {
        return;
    }
    if (prev->mUsed != FALSE) {
        return;
    }
    prev->mSize = prev->mSize + block->mSize;
    block->mPrev->mNext = block->mNext;
    follow = block->mNext;
    if (follow) {
        follow->mPrev = block->mPrev;
    }
    block->mPrev = NULL;
}
