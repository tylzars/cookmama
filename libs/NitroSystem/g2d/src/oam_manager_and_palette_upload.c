#include "oam_manager_and_palette_upload.h"
#include "oam_and_renderer.h"
#include "display_init_mode_and_brightness.h"
#include "vram_load_2d_graphics.h"
#include "vram_load_3d_graphics.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "card_common_init_and_resource_lock.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "image_and_palette_proxies.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "menu/step_select.h"
#include "menu/result.h"

void (*gOamCopyFuncs[5])(void *, s32, s32) = {
    CopyToMainOam,
    CopyToSubOam,
};

u16 gNextOamOwnerId;
struct OamBuffers gOamBuffers[3];

void UploadPaletteProxy(NNSG2dPaletteData *palette, s32 address, s32 target, struct PaletteProxy *proxy) {
    void *data;
    s32 size;

    data = palette->mRawData;
    size = palette->mSzByte;
    DC_FlushRange(data, size);
    switch (target) {
        case PICTURE_TARGET_MAIN:
            if (palette->mExtendedPlt != 0) {
                GX_BeginLoadOBJExtPltt();
                GX_LoadOBJExtPltt(data, address, size);
                GX_EndLoadOBJExtPltt();
            } else {
                GX_LoadOBJPltt(data, address, size);
            }
            break;
        case PICTURE_TARGET_SUB:
            if (palette->mExtendedPlt != 0) {
                GXS_BeginLoadOBJExtPltt();
                GXS_LoadOBJExtPltt(data, address, size);
                GXS_EndLoadOBJExtPltt();
            } else {
                GXS_LoadOBJPltt(data, address, size);
            }
            break;
        case PICTURE_TARGET_3D:
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(data, address, size);
            GX_EndLoadTexPltt();
            break;
    }
    proxy->mFormat = palette->mFmt;
    proxy->mExtendedPltt = palette->mExtendedPlt;
    SetPaletteProxyAddress(proxy, target, address);
}

s32 LookupPaletteNumber(u16 *table, s32 index) {
    return table[index];
}

void CopyToSubOam(void *source, s32 offset, s32 size) {
    MIi_CpuCopy16(source, (void *) (offset + 0x7000400), size);
}

void CopyToMainOam(void *source, s32 offset, s32 size) {
    MIi_CpuCopy16(source, (void *) (offset + 0x7000000), size);
}

void InitOamBuffers(void) {
    MIi_CpuClear16(OAM_CLEARED_FILL, gOamBuffers[0].mOam, 0x400);
    MIi_CpuClear16(OAM_CLEARED_FILL, gOamBuffers[1].mOam, 0x400);
    MIi_CpuClear16(OAM_CLEARED_FILL, gOamBuffers[2].mOam, 0x400);
    MIi_CpuClear16(OAM_OWNER_FREE, gOamBuffers[0].mOamOwnerIds, 0x100);
    MIi_CpuClear16(OAM_OWNER_FREE, gOamBuffers[1].mOamOwnerIds, 0x100);
    MIi_CpuClear16(OAM_OWNER_FREE, gOamBuffers[2].mOamOwnerIds, 0x100);
    MIi_CpuClear16(OAM_OWNER_FREE, gOamBuffers[0].mAffineOwnerIds, 0x40);
    MIi_CpuClear16(OAM_OWNER_FREE, gOamBuffers[1].mAffineOwnerIds, 0x40);
    MIi_CpuClear16(OAM_OWNER_FREE, gOamBuffers[2].mAffineOwnerIds, 0x40);
}

static inline BOOL IsIdRangeFree(const u16 *ids, u16 first, u16 last, u16 freeId) {
    const u16 *entry;
    const u16 *end;

    entry = &ids[first];
    end = &ids[last];
    for (; entry <= end; entry++) {
        if (*entry != freeId) {
            return FALSE;
        }
    }
    return TRUE;
}

static inline BOOL IsSlotRangeValid(const struct OamSlotRange *range) {
    BOOL valid;

    valid = FALSE;
    if (range->mNext <= range->mLast + 1 && range->mFirst <= range->mLast) {
        valid = TRUE;
    }
    return valid;
}

static inline u16 GetSlotsRemaining(const struct OamSlotRange *range) {
    return IsSlotRangeValid(range) ? (u16) (-range->mNext + range->mLast + 1) : (u16) 0;
}

static inline BOOL HasEnoughSlots(u16 remaining, u32 needed) {
    u32 enough;

    enough = remaining >= needed;
    return enough;
}

static inline struct OamBuffers *GetOamBuffers(enum OamScreen screen) {
    return &gOamBuffers[screen];
}

static inline u16 *GetAffineOwnerIds(s32 screen) {
    return gOamBuffers[screen].mAffineOwnerIds;
}

static inline u16 *GetOamOwnerIds(s32 screen) {
    return gOamBuffers[screen].mOamOwnerIds;
}

BOOL ReserveOamRange(struct OamManager *manager, u16 first, u16 count, s32 screen) {
    u16 bound;
    u16 affineLast;
    u16 *affineIds;

    bound = first + (count - 1);
    if (IsIdRangeFree(GetOamOwnerIds(screen), first, bound, OAM_OWNER_FREE)) {
        manager->mOwnerId = gNextOamOwnerId++;
        manager->mOamRange.mFirst = first;
        manager->mOamRange.mLast = bound;
        manager->mOamRange.mNext = first;
        MIi_CpuClear16(manager->mOwnerId, &GetOamOwnerIds(screen)[first], (bound - first) * 2);
    } else {
        return FALSE;
    }
    bound = first >> 2;
    affineLast = count >> 2;
    affineLast = (u16) (first >> 2) + (affineLast - 1);
    affineIds = GetAffineOwnerIds(screen);
    if (IsIdRangeFree(affineIds, bound, affineLast, OAM_OWNER_FREE)) {
        manager->mAffineRange.mFirst = bound;
        manager->mAffineRange.mLast = affineLast;
        manager->mAffineRange.mNext = bound;
        MIi_CpuClear16(manager->mOwnerId, &affineIds[bound], (affineLast - bound) * 2);
    } else {
        return FALSE;
    }
    manager->mUseDma = TRUE;
    manager->mScreen = screen;
    return TRUE;
}

BOOL AddOamEntry(struct OamManager *manager, struct OamEntry *source, s32 affineIndex) {
    struct OamEntry *entry;

    if (HasEnoughSlots(GetSlotsRemaining(&manager->mOamRange), 1)) {
        entry = &GetOamBuffers(manager->mScreen)->mOam[manager->mOamRange.mNext];
        entry->mAttr0 = source->mAttr0;
        entry->mAttr1 = source->mAttr1;
        entry->mAttr2 = source->mAttr2;
        if (affineIndex != OAM_NO_AFFINE_INDEX) {
            if ((((struct OamAffineBits *) entry)->mAffineMode & 1) != 0) {
                ((struct OamAffineBits *) entry)->mAffineIndex = affineIndex;
            }
        }
        manager->mOamRange.mNext++;
        return TRUE;
    }
    return FALSE;
}

s32 AddOamAffine(struct OamManager *manager, struct MtxFx22 *mtx) {
    struct OamAffineSlot *affine;
    u16 index;

    if (HasEnoughSlots(GetSlotsRemaining(&manager->mAffineRange), 1)) {
        index = manager->mAffineRange.mNext;
        affine = &((struct OamAffineView *) GetOamBuffers(manager->mScreen))->mAffines[index];
        affine->mPA = mtx->mXx >> 4;
        affine->mPB = mtx->mXy >> 4;
        affine->mPC = mtx->mYx >> 4;
        affine->mPD = mtx->mYy >> 4;
        manager->mAffineRange.mNext++;
        return index;
    }
    return OAM_NO_AFFINE_INDEX;
}

static inline void UploadOamRange(struct OamManager *manager) {
    enum OamScreen screen;
    struct OamEntry *entries;
    u16 offset;
    u16 size;

    screen = manager->mScreen;
    entries = &GetOamBuffers(screen)->mOam[manager->mOamRange.mFirst];
    size = (manager->mOamRange.mLast - manager->mOamRange.mFirst + 1) * 8;
    offset = manager->mOamRange.mFirst * 8;
    DC_FlushRange(entries, size);
    switch (screen) {
        case 0:
            GX_LoadOAM(entries, offset, size);
            break;
        case 1:
            GXS_LoadOAM(entries, offset, size);
            break;
    }
}

static inline void CopyOamRange(struct OamManager *manager) {
    struct OamEntry *entry;
    u16 count;
    u16 offset;
    u16 i;
    void (*copy)(void *, s32, s32);

    entry = &GetOamBuffers(manager->mScreen)->mOam[manager->mOamRange.mFirst];
    count = manager->mOamRange.mLast - manager->mOamRange.mFirst + 1;
    offset = manager->mOamRange.mFirst * 8;
    copy = gOamCopyFuncs[manager->mScreen];
    for (i = 0; i < count; i++) {
        copy(entry, offset, 6);
        offset += 8;
        entry++;
    }
}

static inline void CopyOamAffineRange(struct OamManager *manager) {
    struct OamAffineSlot *affine;
    u16 count;
    u16 offset;
    u16 i;
    void (*copy)(void *, s32, s32);

    affine = &((struct OamAffineView *) GetOamBuffers(manager->mScreen))->mAffines[manager->mAffineRange.mFirst];
    count = manager->mAffineRange.mLast - manager->mAffineRange.mFirst + 1;
    offset = manager->mAffineRange.mFirst * 0x20;
    copy = gOamCopyFuncs[manager->mScreen];
    for (i = 0; i < count; i++) {
        copy(&affine->mPA, offset + 6, 2);
        copy(&affine->mPB, offset + 0xe, 2);
        copy(&affine->mPC, offset + 0x16, 2);
        copy(&affine->mPD, offset + 0x1e, 2);
        offset += 0x20;
        affine++;
    }
}

void UploadOamManager(struct OamManager *manager) {
    if (manager->mUseDma != 0) {
        UploadOamRange(manager);
    } else {
        CopyOamRange(manager);
        if (IsSlotRangeValid(&manager->mAffineRange)) {
            CopyOamAffineRange(manager);
        }
    }
}

static inline u32 GetOamRangeByteSize(const struct OamSlotRange *range) {
    return IsSlotRangeValid(range) ? (u16) (range->mLast - range->mFirst + 1) * 8 : 0;
}

void ResetOamManager(struct OamManager *manager) {
    struct OamEntry *entry;
    s32 size;
    u16 count;
    u16 i;

    if (manager->mUseDma != 0) {
        size = GetOamRangeByteSize(&manager->mOamRange);
        entry = &GetOamBuffers(manager->mScreen)->mOam[manager->mOamRange.mFirst];
        DC_InvalidateRange(entry, size);
        MI_DmaFill32(GXi_DmaId, entry, OAM_CLEARED_FILL, size);
    } else {
        entry = &GetOamBuffers(manager->mScreen)->mOam[manager->mOamRange.mFirst];
        count = manager->mOamRange.mLast - manager->mOamRange.mFirst + 1;
        for (i = 0; i < count; i++) {
            entry->mAttr0 = OAM_CLEARED_FILL;
            entry++;
        }
    }
    manager->mOamRange.mNext = manager->mOamRange.mFirst;
    manager->mAffineRange.mNext = manager->mAffineRange.mFirst;
}

void UploadAndResetOamManager(struct OamManager *manager) {
    UploadOamManager(manager);
    ResetOamManager(manager);
}
