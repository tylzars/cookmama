#include "cell_drawing_and_background_setup.h"
#include "cell_transfer_state.h"
#include "display_init_mode_and_brightness.h"
#include "vram_bank_state_init.h"
#include "vram_load_2d_graphics.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "card_common_init_and_resource_lock.h"
#include "cell_renderer_drawing_and_matrix_stack.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "background_setup_and_oam_quads.h"
#include "oam_and_renderer.h"
#include "background_size.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "registers.h"

s32 gAffineBgAreaOver;

struct CellRenderer *gCurrentCellRenderer;

const u16 gBgExtPlttControlRegs[8] = {8, 10, 0, 0, 0x1008, 0x100a, 0, 0};

const struct BgModeTable gAffineBgModeTables[2] = {
    {{10, 2, 2, 4, 4, 4, 4, 10}},
    {{1, 1, 2, 1, 2, 9, 9, 9}},
};

const struct BgModeTable gAffineExtBgModeTables[2] = {
    {{13, 13, 13, 5, 5, 5, 5, 13}},
    {{3, 3, 4, 3, 4, 5, 11, 11}},
};

const struct BgSizeEntry gAffineExtBgSizes[4] = {
    {0x80, 0x80, 0},
    {0x100, 0x100, 1},
    {0x200, 0x200, 2},
    {0x400, 0x400, 3},
};

const struct BgSizeEntry gAffineBgSizes[4] = {
    {0x80, 0x80, 0},
    {0x100, 0x100, 1},
    {0x200, 0x200, 2},
    {0x400, 0x400, 3},
};

const struct BgSizeEntry gTextBgSizes[4] = {
    {0x100, 0x100, 0},
    {0x100, 0x200, 2},
    {0x200, 0x100, 1},
    {0x200, 0x200, 3},
};

const struct BgModeTable gTextBgModeTables[4] = {
    {{0, 1, 2, 3, 4, 5, 6, 8}},
    {{0, 1, 2, 3, 4, 5, 6, 8}},
    {{0, 1, 1, 3, 3, 3, 0, 8}},
    {{0, 0, 8, 0, 8, 8, 8, 8}},
};

void EndCellRender(void) {
    struct CellRenderer *renderer;

    renderer = gCurrentCellRenderer;
    if (renderer->mSurface->mTarget == CELL_SURFACE_3D) {
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_POP = 1;
        reg_G3_MTX_MODE = 1;
    } else {
        renderer->mCharNameBase = 0;
        gCurrentCellRenderer->mMtx = NULL;
        gCurrentCellRenderer->mAffineEntry = NULL;
    }
    gCurrentCellRenderer = NULL;
}

void DrawCell(NNSG2dCellDataWithBR *cell) {
    struct CellRenderer *renderer;
    struct RendererSurface *surface;
    void (*before)();
    s32 type;
    void (*after)();

    renderer = gCurrentCellRenderer;
    surface = renderer->mSurface;
    if (surface->mEnabled == FALSE) {
        return;
    }
    renderer->mVisible = TRUE;
    before = surface->mBeforeCellCallback;
    if (before != NULL) {
        before(gCurrentCellRenderer, cell);
    }
    if (gCurrentCellRenderer->mVisible != 0) {
        type = surface->mTarget;
        switch (type) {
            case CELL_SURFACE_3D:
                DrawCellQuads(surface, cell);
                break;
            case CELL_SURFACE_MAIN_OAM:
            case CELL_SURFACE_SUB_OAM:
                DrawCellOam(surface, cell);
                break;
            case CELL_SURFACE_NONE:
                break;
        }
    }
    after = surface->mAfterCellCallback;
    if (after == NULL) {
        return;
    }
    after(gCurrentCellRenderer, cell);
}

void DrawCellWithTransfer(NNSG2dCellDataWithBR *cell, s32 transfer) {
    struct CellRenderer *renderer;
    struct RendererSurface *surface;
    void (*before)();
    s32 type;
    struct CellTransferStateView *state;
    s32 drawType;
    void (*after)();

    renderer = gCurrentCellRenderer;
    surface = renderer->mSurface;
    if (surface->mEnabled == FALSE) {
        return;
    }
    renderer->mVisible = TRUE;
    before = surface->mBeforeCellCallback;
    if (before != NULL) {
        before(gCurrentCellRenderer, cell, &gCurrentCellRenderer);
    }
    if (gCurrentCellRenderer->mVisible != 0) {
        if (transfer != -1) {
            type = surface->mTarget;
            state = (struct CellTransferStateView *) NNSi_G2dGetCellTransferState(transfer);
            state->mSurfaceBits = (state->mSurfaceBits & ~(1 << type)) | (1 << type);
        }
        drawType = surface->mTarget;
        switch (drawType) {
            case CELL_SURFACE_3D:
                DrawCellQuads(surface, cell);
                break;
            case CELL_SURFACE_MAIN_OAM:
            case CELL_SURFACE_SUB_OAM:
                DrawCellOam(surface, cell);
                break;
            case CELL_SURFACE_NONE:
                break;
        }
    }
    after = surface->mAfterCellCallback;
    if (after == NULL) {
        return;
    }
    after(gCurrentCellRenderer, cell);
}

struct BgSizeEntry *FindBgSize(const struct BgSizeEntry *table, s32 width, s32 height) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (width <= table[i].mWidth && height <= table[i].mHeight) {
            return (struct BgSizeEntry *) &table[i];
        }
    }
    return (struct BgSizeEntry *) &table[3];
}

void SetMainBgModeForType(const struct BgModeTable *table) {
    s32 mode;
    s32 bit;
    s32 use3D;

    mode = table->mModes[reg_GX_DISPCNT & 7];
    bit = (reg_GX_DISPCNT & 8) != 0;
    use3D = bit != 0;
    if (mode >= 8) {
        mode -= 8;
    }
    GX_SetGraphicsMode(1, mode, use3D);
}

void SetSubBgModeForType(const struct BgModeTable *table) {
    s32 mode;

    mode = table->mModes[reg_GXS_DB_DISPCNT & 7];
    if (mode >= 8) {
        mode -= 8;
    }
    GXS_SetGraphicsMode(mode);
}

void UploadBgExtPltt(s32 bgIndex, struct PaletteDataView *pltt, struct PaletteSlotTable *slots) {
    s32 offset;
    void (*begin)(void);
    void (*end)(void);
    void (*load)(const void *, u32, u32);
    u32 size;
    s32 count;
    s32 index;

    offset = bgIndex << 0xd;
    DC_FlushRange(pltt->mRawData, pltt->mSzByte);
    if (bgIndex <= 3) {
        begin = GX_BeginLoadBGExtPltt;
        end = GX_EndLoadBGExtPltt;
        load = GX_LoadBGExtPltt;
    } else {
        begin = GXS_BeginLoadBGExtPltt;
        end = GXS_EndLoadBGExtPltt;
        load = GXS_LoadBGExtPltt;
        offset -= 0x8000;
    }
    if (slots) {
        switch (pltt->mFmt) {
            case QUAD_TEX_PLTT16:
                size = 0x20;
                break;
            case QUAD_TEX_PLTT256:
                size = 0x200;
                break;
            default:
                size = 0;
                break;
        }
        count = slots->mCount;
        for (index = 0; index < count; index++) {
            u8 *src;
            s32 slot;

            slot = slots->mSlots[index];
            src = pltt->mRawData + size * index;
            begin();
            load(src, offset + size * slot, size);
            end();
        }
        return;
    }
    begin();
    load(pltt->mRawData, offset, pltt->mSzByte);
    end();
}

void UploadBgStdPltt(s32 bgIndex, struct PaletteDataView *pltt, struct PaletteSlotTable *slots) {
    s32 address;
    u32 size;
    s32 count;
    s32 index;

    DC_FlushRange(pltt->mRawData, pltt->mSzByte);
    address = bgIndex <= 3 ? 0x5000000 : 0x5000400;
    if (slots) {
        switch (pltt->mFmt) {
            case QUAD_TEX_PLTT16:
                size = 0x20;
                break;
            case QUAD_TEX_PLTT256:
                size = 0x200;
                break;
            default:
                size = 0;
                break;
        }
        count = slots->mCount;
        for (index = 0; index < count; index++) {
            MI_DmaCopy16(GXi_DmaId, pltt->mRawData + size * index, (void *) (address + size * slots->mSlots[index]),
                         size);
        }
        return;
    }
    MI_DmaCopy16(GXi_DmaId, pltt->mRawData, (void *) address, pltt->mSzByte);
}

// Turns a BG number into the number of the extended palette slot it reads.
s32 GetBgExtPlttSlot(s32 bgIndex) {
    s32 offset;

    offset = gBgExtPlttControlRegs[bgIndex];
    if (offset == 0) {
        return bgIndex;
    }
    if ((*(u16 *) ((u8 *) offset + 0x4000000) & 0x2000) != 0) {
        bgIndex += 2;
    }
    return bgIndex;
}

void SetTextBgControl(s32 bgIndex, s32 sizeCode, s32 colorMode, s32 screenBase, s32 charBase) {
    s32 extSlot;
    s32 number;
    s32 banks;
    u16 *reg;

    number = bgIndex & 3;
    extSlot = 0;
    if (bgIndex <= 3) {
        banks = GetBgExtPlttVramBanks();
        if (banks != VRAM_BANK_BIT_F && banks != VRAM_BANK_BIT_E && banks != (VRAM_BANK_BIT_F | VRAM_BANK_BIT_G)) {
            extSlot = 1;
        }
        SetMainBgModeForType(&gTextBgModeTables[number]);
    } else {
        SetSubBgModeForType(&gTextBgModeTables[number]);
    }
    reg = gBgControlRegs[bgIndex];
    *reg = (*reg & 0x43) |
           (u16) ((sizeCode << 0xe) | (screenBase << 8) | (charBase << 2) | (extSlot << 0xd) | (colorMode << 7));
}

void SetAffineBgControl(s32 bgIndex, s32 sizeCode, s32 areaOver, s32 screenBase, s32 charBase) {
    u16 *reg;

    if (bgIndex <= 3) {
        SetMainBgModeForType(&gAffineBgModeTables[bgIndex - 2]);
    } else {
        SetSubBgModeForType(&gAffineBgModeTables[bgIndex - 6]);
    }
    reg = gBgControlRegs[bgIndex];
    *reg = (*reg & 0x43) | (u16) ((sizeCode << 0xe) | (screenBase << 8) | (charBase << 2) | (areaOver << 0xd));
}

void SetAffineExtBgControl(s32 bgIndex, s32 sizeCode, s32 areaOver, s32 screenBase, s32 charBase) {
    u16 *reg;

    if (bgIndex <= 3) {
        SetMainBgModeForType(&gAffineExtBgModeTables[bgIndex - 2]);
    } else {
        SetSubBgModeForType(&gAffineExtBgModeTables[bgIndex - 6]);
    }
    reg = gBgControlRegs[bgIndex];
    *reg = (*reg & 0x43) | (u16) ((sizeCode << 0xe) | (screenBase << 8) | (charBase << 2) | (areaOver << 0xd));
}

void SetupTextBg(s32 bgIndex, void *colorMode, s32 width, s32 height, s32 screenBase, s32 charBase) {
    SetTextBgControl(bgIndex, FindBgSize(gTextBgSizes, width, height)->mSizeCode, (s32) colorMode, screenBase,
                     charBase);
}

void SetupAffineBg(s32 bgIndex, s32 width, s32 height, s32 screenBase, s32 charBase) {
    SetAffineBgControl(bgIndex, FindBgSize(gAffineBgSizes, width, height)->mSizeCode, gAffineBgAreaOver, screenBase,
                       charBase);
}

void SetupAffineExtBg(s32 bgIndex, s32 width, s32 height, s32 screenBase, s32 charBase) {
    SetAffineExtBgControl(bgIndex, FindBgSize(gAffineExtBgSizes, width, height)->mSizeCode, gAffineBgAreaOver,
                          screenBase, charBase);
}

void UploadBgStdOrExtPltt(s32 bgIndex, s32 extended, struct PaletteDataView *pltt, struct PaletteSlotTable *slots) {
    if (extended != 0) {
        UploadBgExtPltt(GetBgExtPlttSlot(bgIndex), pltt, slots);
        return;
    }
    UploadBgStdPltt(bgIndex, pltt, slots);
}

void UploadBgPalette(s32 bgIndex, struct PaletteDataView *pltt, struct ScreenData *screen,
                     struct PaletteSlotTable *slots) {
    s32 format;
    s32 extEnabled;
    s32 extended;

    format = screen->mFormat;
    if (format == 0 && screen->mColorMode == 1) {
        extEnabled = bgIndex <= 3 ? (reg_GX_DISPCNT & 0x40000000) != 0 : (reg_GXS_DB_DISPCNT & 0x40000000) != 0;
        UploadBgStdOrExtPltt(bgIndex, extEnabled, pltt, slots);
        return;
    }
    extended = pltt->mFmt != QUAD_TEX_PLTT16 && format != 1;
    UploadBgStdOrExtPltt(bgIndex, extended, pltt, slots);
}

static inline u8 *CharBase(s32 bgIndex) {
    s32 charOffset;
    s32 base;

    charOffset = (*gBgControlRegs[bgIndex] & 0x3c) >> 2 << 0xe;
    if (bgIndex <= 3) {
        base = (reg_GX_DISPCNT & 0x7000000) >> 0x18 << 0x10;
        base += 0x6000000;
    } else {
        base = 0x6200000;
    }
    return (u8 *) (charOffset + base);
}

static inline void LoadChar(s32 bgIndex, void *source, s32 size, s32 offset) {
    MI_DmaCopy16(GXi_DmaId, source, CharBase(bgIndex) + offset, size);
}

void UploadBgChars(s32 bgIndex, struct CharsData *chars, struct CharPosition *position) {
    s32 offset;

    offset = 0;
    if (position) {
        s32 tiles = position->mRow * position->mCharsPerRow;
        s32 tileBytes = chars->mTexFormat == QUAD_TEX_PLTT256 ? 0x40 : 0x20;

        offset = tiles * tileBytes;
    }
    DC_FlushRange(chars->mData, chars->mSize);
    LoadChar(bgIndex, chars->mData, chars->mSize, offset);
}

static inline u8 *ScreenBase(s32 bgIndex) {
    s32 screenOffset;
    s32 base;

    screenOffset = (*gBgControlRegs[bgIndex] & 0x1f00) >> 8 << 0xb;
    if (bgIndex <= 3) {
        base = (reg_GX_DISPCNT & 0x38000000) >> 0x1b << 0x10;
        base += 0x6000000;
    } else {
        base = 0x6200000;
    }
    return (u8 *) (screenOffset + base);
}

void UploadBgScreen(s32 bgIndex, struct ScreenData *screen) {
    s32 height;
    s32 width;
    u16 *dest;
    s32 bgWidth;
    s32 bgHeight;

    dest = (u16 *) ScreenBase(bgIndex);
    width = screen->mWidth / 8;
    height = screen->mHeight / 8;
    GetBgScreenSize(&bgWidth, &bgHeight, bgIndex);
    if (bgWidth <= width) {
        width = bgWidth;
    }
    if (bgHeight <= height) {
        height = bgHeight;
    }
    DC_FlushRange(&screen->mData[0], screen->mSize);
    CopyScreenRect(dest, screen, 0, 0, 0, 0, bgWidth, width, height);
}

void SetupBgControl(s32 bgIndex, s32 format, void *colorMode, s32 width, s32 height, s32 screenBase, s32 charBase) {
    switch (format) {
        case SCREEN_FORMAT_TEXT:
            SetupTextBg(bgIndex, colorMode, width, height, screenBase, charBase);
            break;
        case SCREEN_FORMAT_AFFINE:
            SetupAffineBg(bgIndex, width, height, screenBase, charBase);
            break;
        case SCREEN_FORMAT_AFFINE_EXT:
            SetupAffineExtBg(bgIndex, width, height, screenBase, charBase);
            break;
    }
}

void CopyTextScreenRect(u16 *dest, struct ScreenData *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                        s32 width, s32 height) {
    u16 *data;
    s32 endY;
    u32 srcWidth;
    s32 lastY;
    s32 row;
    s32 endX;
    s32 tileWidth;
    s32 srcBlockRow;
    s32 destBlockRow;
    s32 column;
    s32 destColumn;
    s32 destRow;
    s32 limitY;

    data = &screen->mData[0];
    endY = srcY + height;
    srcWidth = screen->mWidth;
    destX = destX;
    lastY = endY;
    row = destY;
    endX = srcX + width;
    tileWidth = srcWidth >> 3;
    if (srcY >= endY) {
        return;
    }
    srcBlockRow = tileWidth << 5;
    destBlockRow = destWidth << 5;
    do {
        column = srcX;
        destColumn = destX;
        if (srcX < endX) {
            destRow = row;
            do {
                dest[destColumn % 0x20 +
                     ((destRow % 0x20 << 5) + (row / 0x20 * destBlockRow + (destColumn / 0x20 << 0xa)))] =
                    data[column % 0x20 + ((srcY % 0x20 << 5) + (srcY / 0x20 * srcBlockRow + (column / 0x20 << 0xa)))];
                column++;
                destColumn++;
            } while (column < endX);
        }
        srcY++;
        limitY = lastY;
        row++;
    } while (srcY < limitY);
}
