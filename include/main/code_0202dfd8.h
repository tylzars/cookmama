#pragma once

#include "types.h"
#include "code_020730bc.h"
#include "code_02076fc8.h"
// Affine index of an entry or matrix that has no affine slot.
#define OAM_NO_AFFINE_INDEX 0xfffe

struct PictureFileNames;
struct Unk0202e6ac;
struct CellRenderer;
struct RendererSurface;
struct Unk0202e848V;
struct Unk0202e848Y;
struct Unk0202e9ac;
struct Unk0202e9acB;
struct Unk0202e9acC;
struct Unk0202e9acD;
struct Unk0202ea34;
struct Unk0202ea34B;
struct Unk0202ea34C;
struct VramBlock;
struct Unk02077c9cY;
struct OamEntry;
struct OamManager;
struct ImageProxyView;
struct Unk0207a9cc;
struct Unk0207ae64;
struct Unk0207ae64B;
struct Unk0207bd88S;
struct Unk0207bd88T;
struct Unk0207bd88V;
struct Unk0207bd88W;
struct PictureFiles;
struct Unk021008c8B;
struct Unk02116cd4;

struct Unk0207bd88S {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

enum Unk0202e848_84 {
    UNK0202E848_84_0 = 0,
    UNK0202E848_84_1 = 1,
    UNK0202E848_84_2 = 2,
    UNK0202E848_84_4 = 4,
    UNK0202E848_84_8 = 8,
    UNK0202E848_84_10 = 0x10
};

enum Unk0202e848_8c { UNK0202E848_8C_0 = 0, UNK0202E848_8C_1 = 1, UNK0202E848_8C_2 = 2, UNK0202E848_8C_3 = 3 };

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
    /* 28 */ struct Unk02116cd4 *mAffineEntry;
    /* 2c */ struct Unk0207bd88T *mMtx;
    /* 30 */ s32 mVisible;
    /* 34 */ s32 mDepth;
    /* 38 */ struct Unk0207bd88S mOam;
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
    /* 84 */ enum Unk0202e848_84 mOverwriteBits;
    /* 88 */ u16 mOverwritePriority;
    /* 8a */ u16 mOverwritePalette;
    /* 8c */ enum Unk0202e848_8c mOverwriteObjMode;
    /* 90 */ s32 mOverwriteMosaic;
    /* 94 */ u16 mPaletteOffset;
};

struct Unk0202e848Y {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct RendererSurface {
    /* 00 */ struct Unk0202e848Y mOrigin;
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

struct Unk0202e848V {
    /* 0 */ struct Unk0202e848Y mUnk_00;
};

struct Unk0202e9acD {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk0202e9ac {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ struct Unk0202e9acD mUnk_08;
};

struct Unk0202e9acB {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0202e9acC {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0202ea34 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk0202ea34B {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0202ea34C {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk02077c9cY {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

enum Unk02077e54C { UNK_02077E54_0 = 0, UNK_02077E54_1 = 1 };

struct OamSlotRange {
    /* 0 */ u16 mFirst;
    /* 2 */ u16 mLast;
    /* 4 */ u16 mNext;
};

struct OamManager {
    /* 00 */ enum Unk02077e54C mScreen;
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

struct Unk0207a9cc {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
};

struct Unk0207ae64 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x8];
    /* 10 */ s32 mUnk_10;
    /* 14 */ void *mUnk_14;
};

struct Unk0207ae64B {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk0207bd88T {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0207bd88V {
    /* 0 */ u16 mUnk_00[2];
};

struct Unk0207bd88W {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk021008c8B {
    /* 00 */ u8 pad_00[0x24];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0xe];
    /* 36 */ u16 mUnk_36;
};

struct Unk02116cd4 {
    /* 00 */ struct Unk0207bd88W mUnk_00;
    /* 10 */ struct Unk0207bd88V mUnk_10[1];
    /* 14 */ s32 pad_14[3];
};

extern const struct Unk0202e848V gSubSurfaceOrigin;
extern char gFontName[];
extern char gFontBase00NclrName[];
extern struct Unk021008c8B *gMainHeap;
extern struct OamManager gOamManagerSub;
extern struct OamManager gOamManagerMain;
extern struct RendererSurface gSurfaceMain;
extern struct RendererSurface gSurfaceSub;
extern struct RendererSurface gSurface3d;
extern struct NNSSndSeqPlayer *gMusicHandle;
extern struct Unk0202e6ac *gSoundHeapBuffer;
extern s32 gFrameSoundEffects[];

void *LoadPaletteFile(char *path, void *paletteData, s32 fromEnd);
NNSFndList *LoadObjCharsFile(char *path, void *charData, s32 fromEnd);
void *LoadBgCharsFile(char *path, s32 *charData, s32 fromEnd);
NNSG2dBinaryFileHeader *LoadScreenMapFile(char *path, void *screenData, s32 fromEnd);
void LoadPictureFiles(struct PictureFileNames *a0, struct PictureFiles *a1);
void LoadFontPalette(s32 screens);
void LoadPaletteRange(s32 isObj, s32 screen, s32 firstRow, s32 rowCount, void *path);
void LoadBackground(void *names, void *keepOut);
struct VramBlock *ReleasePictureFiles(struct PictureFiles *files);
void FreeMemory(void *block);
void *AllocMemory(s32 size, s32 fill, s32 alignment);
void *FreeMemoryAndClearPointer(s32 *blockPtr);
BOOL InitMainHeap(void);
void InitRenderers(void);
s32 AddAffineSub(struct Unk02077c9cY *mtx);
s32 AddAffineMain(struct Unk02077c9cY *mtx);
BOOL AddOamSub(struct OamEntry *oam, s32 affineIndex);
BOOL AddOamMain(struct OamEntry *oam, s32 affineIndex);
void InitRenderers2d(void *mainRenderer, struct RendererSurface *mainSurface, struct RendererSurface *subSurface);
void InitRenderer3d(struct CellRenderer *renderer, struct RendererSurface *surface);
BOOL IsCellRectVisible(struct Unk0202e9ac *cell, struct Unk0202e9acB *mtx, struct Unk0202e9acC *viewRect);
BOOL IsCellRadiusVisible(struct Unk0202ea34 *cell, struct Unk0202ea34B *mtx, struct Unk0202ea34C *viewRect);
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
struct Unk0202e6ac *UpdateSound(void);
void StopSound(s32 effectNo);
