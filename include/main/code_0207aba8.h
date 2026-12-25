#pragma once

#include "types.h"
#include "cell_data_unpack.h"

struct CellRenderer;
struct CellTransferStateView;
struct ScreenData;
struct Unk0207aba8B;
struct Unk0207ae64;
struct Unk0207ae64B;
struct Unk0207af10B;
struct Unk0207b398;
struct PaletteSlotTable;
struct BgSizeEntry;
struct BgModeTable;

struct CellTransferStateView {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ s32 mSurfaceBits;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk0207b398 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ s32 mUnk_08;
    /* c */ u8 *mUnk_0c;
};

struct PaletteSlotTable {
    /* 0 */ u16 mCount;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 *mSlots;
};

struct BgSizeEntry {
    /* 0 */ u16 mWidth;
    /* 2 */ u16 mHeight;
    /* 4 */ u16 mSizeCode;
};

struct BgModeTable {
    /* 0 */ u8 mModes[8];
};

extern const struct BgModeTable gAffineExtBgModeTables[2];
extern const u16 gBgExtPlttControlRegs[8];
extern const struct BgModeTable gAffineBgModeTables[2];
extern const struct BgSizeEntry gAffineExtBgSizes[4];
extern const struct BgSizeEntry gAffineBgSizes[4];
extern const struct BgSizeEntry gTextBgSizes[4];
extern const struct BgModeTable gTextBgModeTables[4];
extern u16 *const gBgControlRegs[];
extern s32 gAffineBgAreaOver;
extern struct CellRenderer *gCurrentCellRenderer;

void CopyTextScreenRect(u16 *dest, struct Unk0207aba8B *screen, s32 srcX, s32 srcY, s32 destX, s32 destY, s32 destWidth,
                        s32 width, s32 height);
void SetupBgControl(s32 bgIndex, s32 format, struct Unk0207ae64 *colorMode, s32 width, s32 height, s32 screenBase,
                    s32 charBase);
void UploadBgScreen(s32 bgIndex, struct ScreenData *screen);
void UploadBgChars(s32 bgIndex, struct Unk0207ae64 *chars, struct Unk0207ae64B *position);
void UploadBgPalette(s32 bgIndex, struct Unk0207b398 *pltt, struct Unk0207af10B *screen,
                     struct PaletteSlotTable *slots);
void UploadBgStdOrExtPltt(s32 bgIndex, s32 extended, struct Unk0207b398 *pltt, struct PaletteSlotTable *slots);
void SetupAffineExtBg(s32 bgIndex, s32 width, s32 height, s32 screenBase, s32 charBase);
void SetupAffineBg(s32 bgIndex, s32 width, s32 height, s32 screenBase, s32 charBase);
void SetupTextBg(s32 bgIndex, struct Unk0207ae64 *colorMode, s32 width, s32 height, s32 screenBase, s32 charBase);
void SetAffineExtBgControl(s32 bgIndex, s32 sizeCode, s32 areaOver, s32 screenBase, s32 charBase);
void SetAffineBgControl(s32 bgIndex, s32 sizeCode, s32 areaOver, s32 screenBase, s32 charBase);
void SetTextBgControl(s32 bgIndex, s32 sizeCode, s32 colorMode, s32 screenBase, s32 charBase);
s32 GetBgExtPlttSlot(s32 bgIndex);
void UploadBgStdPltt(s32 bgIndex, struct Unk0207b398 *pltt, struct PaletteSlotTable *slots);
void UploadBgExtPltt(s32 bgIndex, struct Unk0207b398 *pltt, struct PaletteSlotTable *slots);
void SetSubBgModeForType(const struct BgModeTable *table);
void SetMainBgModeForType(const struct BgModeTable *table);
struct BgSizeEntry *FindBgSize(const struct BgSizeEntry *table, s32 width, s32 height);
void DrawCellWithTransfer(NNSG2dCellDataWithBR *cell, s32 transfer);
void DrawCell(NNSG2dCellDataWithBR *cell);
void EndCellRender(void);
