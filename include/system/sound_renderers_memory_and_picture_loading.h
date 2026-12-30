#pragma once

#include "types.h"
#include "sound_system_init_and_update.h"
#include "screen_and_palette_unpack.h"
#include "cell_data_lookup.h"
#include "background_setup_and_oam_quads.h"

// RendererSurface.mTarget: what the cells of a surface are drawn with.
enum {
    CELL_SURFACE_3D = 0,
    CELL_SURFACE_MAIN_OAM = 1,
    CELL_SURFACE_SUB_OAM = 2,
    CELL_SURFACE_NONE = 3,
};

// CellRenderer.mAffineMode that draws affine sprites at double size.
#define RENDERER_AFFINE_DOUBLE 2

// Bits of CellRenderer.mFlipFlags, and the mModeBits bit that draws into the first surface only.
#define RENDERER_FLIP_H 1
#define RENDERER_FLIP_V 2
#define RENDERER_MODE_SINGLE_SURFACE 2
// Affine index of an entry or matrix that has no affine slot.
#define OAM_NO_AFFINE_INDEX 0xfffe

struct PictureFileNames;
struct MemoryBlock;
struct CellRenderer;
struct RendererSurface;
struct SubSurfaceOrigin;
struct CellRectView;
struct CellRect;
struct VramBlock;
struct OamEntry;
struct OamManager;
struct ImageProxyView;
struct ScreenData;
struct CharPosition;
struct AffineTransform;
struct AffineIndexPair;
struct PictureFiles;
struct MainHeapView;
struct AffineCacheEntry;

enum RendererOverwrite {
    RENDERER_OVERWRITE_NONE = 0,
    RENDERER_OVERWRITE_PRIORITY = 1,
    RENDERER_OVERWRITE_PALETTE = 2,
    RENDERER_OVERWRITE_MOSAIC = 4,
    RENDERER_OVERWRITE_OBJ_MODE = 8,
    RENDERER_OVERWRITE_PALETTE_OFFSET = 0x10
};

enum RendererObjMode {
    RENDERER_OBJ_NORMAL = 0,
    RENDERER_OBJ_TRANSLUCENT = 1,
    RENDERER_OBJ_WINDOW = 2,
    RENDERER_OBJ_BITMAP = 3
};

struct CellRenderer {
    /* 00 */ struct RendererSurface *mSurface;
    /* 04 */ s32 mAffineMode;
    /* 08 */ struct ImageProxyView *mImageProxy;
    /* 0c */ void *mPaletteProxy;
    /* 10 */ s32 mCharNameBase;
    /* 14 */ s32 mCharsAddress;
    /* 18 */ s32 mPaletteAddress;
    /* 1c */ s32 (*mAddOamCallback)();
    /* 20 */ s32 (*mAddAffineCallback)();
    /* 24 */ s32 mFlipFlags;
    /* 28 */ struct AffineCacheEntry *mAffineEntry;
    /* 2c */ struct AffineTransform *mMtx;
    /* 30 */ s32 mVisible;
    /* 34 */ s32 mDepth;
    /* 38 */ struct PackedOam mOam;
    /* 40 */ s32 mMtxXx;
    /* 44 */ s32 mMtxXy;
    /* 48 */ s32 mMtxXz;
    /* 4c */ s32 mMtxYx;
    /* 50 */ s32 mMtxYy;
    /* 54 */ s32 mMtxYz;
    /* 58 */ s32 mMtxZx;
    /* 5c */ s32 mMtxZy;
    /* 60 */ s32 mMtxZz;
    /* 64 */ s32 mMtxTransX;
    /* 68 */ s32 mMtxTransY;
    /* 6c */ s32 mMtxTransZ;
    /* 70 */ struct RendererSurface *mSurfaces;
    /* 74 */ struct RendererSurface *mCurrentSurface;
    /* 78 */ u16 *mPaletteTable;
    /* 7c */ s32 mModeBits;
    /* 80 */ s32 mQuadDepthStep;
    /* 84 */ enum RendererOverwrite mOverwriteBits;
    /* 88 */ u16 mOverwritePriority;
    /* 8a */ u16 mOverwritePalette;
    /* 8c */ enum RendererObjMode mOverwriteObjMode;
    /* 90 */ s32 mOverwriteMosaic;
    /* 94 */ u16 mPaletteOffset;
};

struct Vec2Fx {
    /* 0 */ s32 mX;
    /* 4 */ s32 mY;
};

struct MtxFx22 {
    /* 0 */ s32 mXx;
    /* 4 */ s32 mXy;
    /* 8 */ s32 mYx;
    /* c */ s32 mYy;
};

struct RendererSurface {
    /* 00 */ struct Vec2Fx mOrigin;
    /* 08 */ s32 mWidth;
    /* 0c */ s32 mHeight;
    /* 10 */ s32 mEnabled;
    /* 14 */ s32 mTarget;
    /* 18 */ void (*mBeforeCellCallback)();
    /* 1c */ void (*mAfterCellCallback)();
    /* 20 */ void (*mBeforeOamCallback)();
    /* 24 */ void (*mAfterOamCallback)();
    /* 28 */ s32 (*mAddOamCallback)();
    /* 2c */ s32 (*mAddAffineCallback)();
    /* 30 */ struct RendererSurface *mNext;
    /* 34 */ s32 (*mVisibilityCallback)();
    /* 38 */ void (*mUserBeforeCellCallback)();
    /* 3c */ void (*mUserAfterCellCallback)();
    /* 40 */ void (*mUserBeforeOamCallback)();
    /* 44 */ void (*mUserAfterOamCallback)();
};

struct SubSurfaceOrigin {
    /* 0 */ struct Vec2Fx mOrigin;
};

struct CellRect {
    /* 0 */ s16 mMaxX;
    /* 2 */ s16 mMaxY;
    /* 4 */ s16 mMinX;
    /* 6 */ s16 mMinY;
};

struct CellRectView {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ struct CellRect mRect;
};

enum OamScreen { OAM_SCREEN_MAIN = 0, OAM_SCREEN_SUB = 1 };

struct OamSlotRange {
    /* 0 */ u16 mFirst;
    /* 2 */ u16 mLast;
    /* 4 */ u16 mNext;
};

struct OamManager {
    /* 00 */ enum OamScreen mScreen;
    /* 04 */ struct OamSlotRange mOamRange;
    /* 0a */ struct OamSlotRange mAffineRange;
    /* 10 */ u16 mOwnerId;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUseDma;
    /* 18 */ u8 pad_18[0x4];
};

struct ImageProxyView {
    /* 00 */ s32 mWords[8];
    /* 20 */ s32 mMapping;
};

struct CharPosition {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mRow;
    /* 4 */ u16 mCharsPerRow;
};

struct AffineTransform {
    /* 00 */ s32 mXx;
    /* 04 */ s32 mXy;
    /* 08 */ s32 mYx;
    /* 0c */ s32 mYy;
    /* 10 */ s32 mTransX;
    /* 14 */ s32 mTransY;
};

struct AffineIndexPair {
    /* 0 */ u16 mTargetIndices[2];
};

struct MainHeapView {
    /* 00 */ u8 pad_00[0x24];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0xe];
    /* 36 */ u16 mUnk_36;
};

struct AffineCacheEntry {
    /* 00 */ struct MtxFx22 mMtx;
    /* 10 */ struct AffineIndexPair mAffineIndices[1];
    /* 14 */ s32 pad_14[3];
};

extern const struct SubSurfaceOrigin gSubSurfaceOrigin;
extern char gFontName[];
extern char gFontBase00NclrName[];
extern struct MainHeapView *gMainHeap;
extern struct OamManager gOamManagerSub;
extern struct OamManager gOamManagerMain;
extern struct RendererSurface gSurfaceMain;
extern struct RendererSurface gSurfaceSub;
extern struct RendererSurface gSurface3d;
extern struct NNSSndSeqPlayer *gMusicHandle;
extern struct MemoryBlock *gSoundHeapBuffer;
extern s32 gFrameSoundEffects[];

void *LoadPaletteFile(char *path, void *paletteData, s32 fromEnd);
NNSFndList *LoadObjCharsFile(char *path, void *charData, s32 fromEnd);
void *LoadBgCharsFile(char *path, s32 *charData, s32 fromEnd);
NNSG2dBinaryFileHeader *LoadScreenMapFile(char *path, void *screenData, s32 fromEnd);
void LoadPictureFiles(struct PictureFileNames *names, struct PictureFiles *files);
void LoadFontPalette(s32 screens);
void LoadPaletteRange(s32 isObj, s32 screen, s32 firstRow, s32 rowCount, void *path);
void LoadBackground(void *names, void *keepOut);
struct VramBlock *ReleasePictureFiles(struct PictureFiles *files);
void FreeMemory(void *block);
void *AllocMemory(s32 size, s32 fill, s32 alignment);
void *FreeMemoryAndClearPointer(s32 *blockPtr);
BOOL InitMainHeap(void);
void InitRenderers(void);
struct MtxFx22;
s32 AddAffineSub(struct MtxFx22 *mtx);
s32 AddAffineMain(struct MtxFx22 *mtx);
BOOL AddOamSub(struct OamEntry *oam, s32 affineIndex);
BOOL AddOamMain(struct OamEntry *oam, s32 affineIndex);
void InitRenderers2d(struct CellRenderer *mainRenderer, struct RendererSurface *mainSurface,
                     struct RendererSurface *subSurface);
void InitRenderer3d(struct CellRenderer *renderer, struct RendererSurface *surface);
BOOL IsCellRectVisible(struct CellRectView *cell, struct AffineTransform *mtx, struct RendererSurface *surface);
BOOL IsCellRadiusVisible(NNSG2dCellDataWithBR *cell, struct AffineTransform *mtx, struct RendererSurface *surface);
void InitOamManager(void *manager, s32 screen);
void EndRenderSub(void);
void EndRenderMain(void);
void BeginRenderSub(void);
void BeginRenderMain(void);
void EndRender3d(void);
void BeginRender3d(void);
void PauseMusic(s32 pause);
void SetMusicVolume(s32 volume);
void SetMasterVolume(s32 volume);
struct MemoryBlock *UpdateSound(void);
void StopSound(s32 effectNo);
