#include "main/code_0202dfd8.h"
#include "vram_load_2d_graphics.h"
#include "code_020058ec.h"
#include "code_02005bb8.h"
#include "code_0200c800.h"
#include "code_020730b0.h"
#include "code_020730bc.h"
#include "code_02073a40.h"
#include "code_02073a90.h"
#include "code_02073aac.h"
#include "code_02073af0.h"
#include "code_02074714.h"
#include "code_0207625c.h"
#include "code_02076f08.h"
#include "code_02076fc8.h"
#include "code_02077104.h"
#include "code_0207795c.h"
#include "code_020781c0.h"
#include "code_02078b2c.h"
#include "heap_list_common_head.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0202ae20.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"
#include "main/code_0207a3a8.h"

u8 gRendererSub[152];
u8 gRendererMain[152];
u8 gRenderer3d[152];

const struct Unk0202e848V gSubSurfaceOrigin = {{0, 0xc0000}};
char gFontName[12] = "font_base00";
char gFontBase00NclrName[32] = "data/font/obj/font_base00.NCLR";
struct Unk021008c8B *gMainHeap;
struct Unk02077e54 gOamManagerMain;
struct Unk02077e54 gOamManagerSub;
struct Unk0202e848B gSurface3d;
struct Unk0202e848B gSurfaceSub;
struct Unk0202e848B gSurfaceMain;

void StopSound(s32 effectNo) {
    if (effectNo < 0) {
        NNS_SndPlayerStopSeqAll(0xf);
        return;
    }
    StopSeqPlayersBySeqNoAndArc(gSoundEffectTable[effectNo].mSeqArcNo, gSoundEffectTable[effectNo].mSeqArcIndex, 0xf);
}

struct Unk0202e6ac *UpdateSound(void) {
    struct Unk0202e6ac *heapBuffer;

    heapBuffer = gSoundHeapBuffer;
    if (heapBuffer == NULL) {
        return heapBuffer;
    }
    NNS_SndMain();
    return MemsetWrapper(gFrameSoundEffects, 0, 0x50);
}

void SetMasterVolume(s32 volume) {
    NNS_SndSetMasterVolume(volume);
}

void SetMusicVolume(s32 volume) {
    NNS_SndPlayerSetVolume(&gMusicHandle, volume);
}

void PauseMusic(s32 pause) {
    NNS_SndPlayerPause(&gMusicHandle, pause);
}

void BeginRender3d(void) {
    func_020792e8((struct Unk0202e848 *) gRenderer3d);
}

void EndRender3d(void) {
    func_02079268();
}

void BeginRenderMain(void) {
    func_020792e8((struct Unk0202e848 *) gRendererMain);
}

void BeginRenderSub(void) {
    func_020792e8((struct Unk0202e848 *) gRendererSub);
}

void EndRenderMain(void) {
    func_02079268();
    func_0207795c(&gOamManagerMain);
}

void EndRenderSub(void) {
    func_02079268();
    func_0207795c(&gOamManagerSub);
}

void InitOamManager(void *manager, s32 screen) {
    func_02077e54(manager, 0, 0x80, screen);
}

static inline u8 IsCellRadiusVisible_inline(struct Unk0202ea34 *a0) {
    return (u8) (a0->mUnk_02 & 0x3f) << 2;
}

BOOL IsCellRadiusVisible(struct Unk0202ea34 *cell, struct Unk0202ea34B *mtx, struct Unk0202ea34C *viewRect) {
    s32 radius;
    s32 deltaY;
    s32 deltaX;
    s32 top;
    s32 left;
    s32 right;
    s32 bottom;

    radius = IsCellRadiusVisible_inline(cell) << 0xc;
    deltaX = mtx->mUnk_10 - viewRect->mUnk_00;
    deltaY = mtx->mUnk_14 - viewRect->mUnk_04;
    bottom = deltaY + radius;
    top = deltaY - radius;
    left = deltaX - radius;
    right = deltaX + radius;
    if (bottom > 0 && top < viewRect->mUnk_0c && right > 0 && left < viewRect->mUnk_08) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsCellRectVisible(struct Unk0202e9ac *cell, struct Unk0202e9acB *mtx, struct Unk0202e9acC *viewRect) {
    struct Unk0202e9acD *rect;
    s32 deltaX;
    s32 deltaY;
    s32 maxY;
    s32 minX;
    s32 maxX;
    s32 minY;

    rect = &cell->mUnk_08;
    deltaX = mtx->mUnk_10 - viewRect->mUnk_00;
    deltaY = mtx->mUnk_14 - viewRect->mUnk_04;
    minX = deltaX + (rect->mUnk_04 << 0xc);
    maxX = deltaX + (rect->mUnk_00 << 0xc);
    minY = deltaY + (rect->mUnk_06 << 0xc);
    maxY = deltaY + (rect->mUnk_02 << 0xc);
    if (rect->mUnk_00 == -0x8000) {
        return TRUE;
    }
    if (maxY > 0 && minY < viewRect->mUnk_0c && maxX > 0 && minX < viewRect->mUnk_08) {
        return TRUE;
    }
    return FALSE;
}

void InitRenderer3d(struct Unk0202e848 *renderer, struct Unk0202e848B *surface) {
    func_020793b4(surface);
    surface->mUnk_00.mUnk_00 = 0;
    surface->mUnk_00.mUnk_04 = 0;
    surface->mUnk_08 = 0x100000;
    surface->mUnk_0c = 0xc0000;
    surface->mUnk_28 = NULL;
    surface->mUnk_2c = NULL;
    surface->mUnk_34 = IsCellRadiusVisible;
    surface->mUnk_14 = 0;
    func_02079424(renderer);
    func_02079414(renderer, surface);
}

void InitRenderers2d(void *mainRenderer, struct Unk0202e848B *mainSurface, struct Unk0202e848B *subSurface) {
    s32 *originWords;
    struct Unk0202e848Y origin;

    func_020793b4(mainSurface);
    func_020793b4(subSurface);
    originWords = (s32 *) &origin;
    originWords[0] = 0;
    originWords[1] = 0;
    mainSurface->mUnk_00 = origin;
    mainSurface->mUnk_08 = 0x100000;
    mainSurface->mUnk_0c = 0xc0000;
    mainSurface->mUnk_28 = AddOamMain;
    mainSurface->mUnk_2c = AddAffineMain;
    mainSurface->mUnk_34 = IsCellRectVisible;
    mainSurface->mUnk_14 = 1;
    subSurface->mUnk_00 = gSubSurfaceOrigin.mUnk_00;
    subSurface->mUnk_08 = 0x100000;
    subSurface->mUnk_0c = 0xc0000;
    subSurface->mUnk_28 = AddOamSub;
    subSurface->mUnk_2c = AddAffineSub;
    subSurface->mUnk_34 = IsCellRectVisible;
    subSurface->mUnk_34 = NULL;
    subSurface->mUnk_14 = 2;
    func_02079424(mainRenderer);
    func_02079414(mainRenderer, mainSurface);
    func_02079424((struct Unk0202e848 *) gRendererSub);
    func_02079414((struct Unk0202e848 *) gRendererSub, subSurface);
}

s32 AddOamMain(struct Unk02077978B *oam, s32 affineIndex) {
    return func_02077d70(&gOamManagerMain, oam, affineIndex);
}

s32 AddOamSub(struct Unk02077978B *oam, s32 affineIndex) {
    return func_02077d70(&gOamManagerSub, oam, affineIndex);
}

s32 AddAffineMain(struct Unk02077c9cY *mtx) {
    return func_02077c9c(&gOamManagerMain, mtx);
}

s32 AddAffineSub(struct Unk02077c9cY *mtx) {
    return func_02077c9c(&gOamManagerSub, mtx);
}

void InitRenderers(void) {
    func_02077fbc();
    InitOamManager(&gOamManagerMain, 0);
    InitOamManager(&gOamManagerSub, 1);
    InitRenderer3d((struct Unk0202e848 *) gRenderer3d, &gSurface3d);
    InitRenderers2d(gRendererMain, &gSurfaceMain, &gSurfaceSub);
    func_0207713c();
}

BOOL InitMainHeap(void) {
    u32 arenaLo;
    u32 arenaSize;

    arenaLo = (u32) OS_GetArenaLo(0);
    arenaSize = ((u32) OS_GetArenaHi(0) & ~0xf) - ((arenaLo + 0xf) & ~0xf);
    gMainHeap = (struct Unk021008c8B *) NNS_FndCreateExpHeapEx(OS_AllocFromArenaLo(0, arenaSize, 0x10), arenaSize, 0);
    return gMainHeap != NULL;
}

void *FreeMemoryAndClearPointer(s32 *blockPtr) {
    void *block;

    block = (void *) (*blockPtr);
    if (block == NULL) {
        return block;
    }
    FreeMemory(block);
    *blockPtr = 0;
    return NULL;
}

void *AllocMemory(s32 size, s32 fill, s32 alignment) {
    void *block;

    block = NNS_FndAllocFromExpHeapEx((NNSFndHeapHandle) gMainHeap, size, alignment);
    MemsetWrapper(block, fill, size);
    return block;
}

void FreeMemory(void *block) {
    if (block == NULL) {
        return;
    }
    NNS_FndFreeToExpHeap((NNSFndHeapHandle) gMainHeap, block);
}

struct VramBlock *ReleasePictureFiles(struct PictureFiles *files) {
    struct VramBlock *paletteBlock;
    struct VramBlock *charsBlock;

    if (files->mCharsFile != NULL) {
        FreeFileAndClearPointer((s32 *) (&files->mCharsFile));
    }
    if (files->mPaletteFile != NULL) {
        FreeFileAndClearPointer((s32 *) files);
    }
    if (files->mScreenMapFile != 0) {
        FreeFileAndClearPointer(&files->mScreenMapFile);
    }
    if (files->mCellsFile != NULL) {
        FreeFileAndClearPointer((s32 *) (&files->mCellsFile));
    }
    if (files->mCellAnimsFile != NULL) {
        FreeFileAndClearPointer((s32 *) (&files->mCellAnimsFile));
    }
    paletteBlock = files->mPaletteBlock;
    if (paletteBlock) {
        FreeVramBlock(paletteBlock);
        files->mPaletteBlock = NULL;
    }
    charsBlock = files->mCharsBlock;
    if (!charsBlock) {
        return charsBlock;
    }
    FreeVramBlock(charsBlock);
    files->mCharsBlock = NULL;
    return NULL;
}

void LoadBackground(void *names, void *keepOut) {
    struct PictureFileNames *record;
    enum { UNK0202E4C4_0 } fromEnd;
    struct PictureFiles files;

    record = names;
    MemsetWrapper(&files, 0, 0x68);
    fromEnd = UNK0202E4C4_0;
    if (record->mSource.mCellsName != NULL) {
        files.mScreenMapFile = (s32) LoadScreenMapFile(record->mSource.mCellsName, &files.mScreenMap, fromEnd);
        if (files.mScreenMapFile == 0) {
            return;
        }
    }
    if (record->mSource.mCharsName != NULL) {
        files.mCharsFile = LoadBgCharsFile(record->mSource.mCharsName, (s32 *) &files.mChars, fromEnd);
        if (files.mCharsFile == NULL) {
            return;
        }
    }
    if (record->mSource.mNcbrName != NULL) {
        files.mPaletteFile = LoadPaletteFile(record->mSource.mNcbrName, &files.mPalette, 1);
        if (files.mPaletteFile == NULL) {
            return;
        }
    }
    SetupBg(record->mSource.mTarget, files.mScreenMap, (struct Unk0207ae64 *) files.mChars,
            (struct Unk0207b398 *) files.mPalette, NULL, NULL, (s32) record->mSource.mPaletteName,
            record->mSource.pad_18[0]);
    if (record->mSource.mCellAnimsName == NULL || keepOut == NULL) {
        ReleasePictureFiles(&files);
        return;
    }
    if (files.mPaletteFile != NULL) {
        FreeFileAndClearPointer((s32 *) &files.mPaletteFile);
    }
    MemcpyWrapper(keepOut, &files, 0x68);
}

void LoadPaletteRange(s32 isObj, s32 screen, s32 firstRow, s32 rowCount, void *path) {
    u8 *source;
    s32 size;
    s32 offset;
    struct PictureFiles files;

    files.mPaletteFile = LoadPaletteFile(path, &files.mPalette, 1);
    size = rowCount << 5;
    source = (u8 *) files.mPalette->mUnk_0c + (firstRow << 5);
    offset = firstRow << 5;
    DC_FlushRange(source, size);
    if (screen == 1) {
        if (isObj == 0) {
            GX_LoadBGPltt(source, offset, size);
        } else {
            GX_LoadOBJPltt(source, offset, size);
        }
    } else if (isObj == 0) {
        GXS_LoadBGPltt(source, offset, size);
    } else {
        GXS_LoadOBJPltt(source, offset, size);
    }
    FreeFile(files.mPaletteFile);
}

void LoadFontPalette(s32 screens) {
    u8 *palette;
    struct PictureFiles files;

    files.mPaletteFile = LoadPaletteFile(gFontBase00NclrName, &files.mPalette, 1);
    palette = files.mPalette->mUnk_0c;
    DC_FlushRange(palette + 0x1a0, 0x60);
    if ((screens & 1) != 0) {
        GX_LoadOBJPltt(palette + 0x1a0, 0x1a0, 0x60);
    }
    if ((screens & 2) != 0) {
        GXS_LoadOBJPltt(palette + 0x1a0, 0x1a0, 0x60);
    }
    FreeFile(files.mPaletteFile);
}

void LoadPictureFiles(struct PictureFileNames *a0, struct PictureFiles *a1) {
    char *v1;
    struct Unk020780bc *v2;
    s32 v3;
    struct Unk020780bc *v4;
    char *v5;
    struct Unk020781c0 *v6;
    struct Unk020781c0 *v7;
    s32 v8;
    char *v9;
    struct Unk020781c0 *v10;
    struct Unk020781c0 *v11;
    char *v12;
    char *v13;

    a1->mPaletteBlock = NULL;
    a1->mCharsBlock = NULL;
    func_020788b0(&a1->mCharsVram);
    func_02078868(&a1->mPaletteVram);
    v1 = a0->mSource.mPaletteName;
    if (v1 != NULL) {
        a1->mPaletteFile = LoadPaletteFile(v1, &a1->mPalette, 1);
        v2 = a1->mPalette;
        DC_FlushRange(v2->mUnk_0c, v2->mUnk_08);
        v3 = a0->mSource.mTarget;
        if (v3 == PICTURE_TARGET_3D) {
            a1->mPaletteBlock = AllocVramBlock(1, (NNS_FndGetSizeForMBlockExpHeap(a1->mPaletteFile) + 0x3ff) & ~0x3ff);
            func_020780bc(a1->mPalette, a1->mPaletteBlock->mOffset, a0->mSource.mTarget, &a1->mPaletteVram);
        } else if (v3 == PICTURE_TARGET_SUB) {
            v4 = a1->mPalette;
            GXS_LoadOBJPltt(v4->mUnk_0c, 0, v4->mUnk_08 - 0x60);
        } else {
            func_020780bc(a1->mPalette, a0->mSource.mPaletteAddress, v3, &a1->mPaletteVram);
        }
        FreeFileAndClearPointer((s32 *) a1);
    }
    v5 = a0->mSource.mCharsName;
    if (v5 != NULL) {
        a1->mCharsFile = LoadObjCharsFile(v5, &a1->mChars, 1);
        v6 = a1->mChars;
        DC_FlushRange(v6->mUnk_14, v6->mUnk_10);
        v7 = a1->mChars;
        if (v7->mUnk_08 == 0) {
            func_020783ac(v7, a0->mSource.mCharsAddress, a0->mSource.mTarget, &a1->mCharsVram);
        } else {
            v8 = NNS_FndGetSizeForMBlockExpHeap(a1->mCharsFile);
            if (a0->mSource.mTarget == PICTURE_TARGET_MAIN) {
                a1->mCharsBlock = AllocVramBlock(2, (v8 + 0x3ff) & ~0x3ff);
            } else {
                a1->mCharsBlock = AllocVramBlock(3, (v8 + 0x3ff) & ~0x3ff);
            }
            func_020785f0(a1->mChars, a1->mCharsBlock->mOffset, a0->mSource.mTarget, &a1->mCharsVram);
        }
        FreeFileAndClearPointer((s32 *) (&a1->mCharsFile));
        if (StrstrWrapper(a0->mSource.mCharsName, gFontName)) {
            gFontFiles[a0->mSource.mTarget] = a1;
        }
    }
    v9 = a0->mSource.mNcbrName;
    if (v9 != NULL) {
        a1->mCharsFile = LoadObjCharsFile(v9, &a1->mChars, 1);
        v10 = a1->mChars;
        DC_FlushRange(v10->mUnk_14, v10->mUnk_10);
        v11 = a1->mChars;
        if (((v11->mUnk_0c >> 8) & 1) != 0) {
            func_020781c0(v11, a0->mSource.mCharsAddress, a0->mSource.mTarget, &a1->mCharsVram);
        } else {
            if (v11->mUnk_08 == 0) {
                func_020783ac(v11, a0->mSource.mCharsAddress, a0->mSource.mTarget, &a1->mCharsVram);
            } else {
                a1->mCharsBlock = AllocVramBlock(0, (NNS_FndGetSizeForMBlockExpHeap(a1->mCharsFile) + 0x3ff) & ~0x3ff);
                func_020785f0(a1->mChars, a1->mCharsBlock->mOffset, a0->mSource.mTarget, &a1->mCharsVram);
            }
            FreeFileAndClearPointer((s32 *) (&a1->mCharsFile));
        }
    }
    v12 = a0->mSource.mCellsName;
    if (v12 != NULL) {
        a1->mCellsFile = LoadNcerFile(v12, &a1->mCells, 0);
    }
    v13 = a0->mSource.mCellAnimsName;
    if (v13 == NULL) {
        return;
    }
    a1->mCellAnimsFile = LoadNanrFile(v13, &a1->mCellAnims, 0);
}

NNSG2dBinaryFileHeader *LoadScreenMapFile(char *path, void *screenData, s32 fromEnd) {
    NNSG2dBinaryFileHeader *file;

    file = LoadFile(path, fromEnd);
    if (file == NULL) {
        return NULL;
    }
    NNS_G2dGetUnpackedScreenData(file, screenData);
    return file;
}

void *LoadBgCharsFile(char *path, s32 *charData, s32 fromEnd) {
    NNSG2dBinaryFileHeader *file;

    file = LoadFile(path, fromEnd);
    if (file == NULL) {
        return NULL;
    }
    func_02076f18(file, charData);
    return file;
}

NNSFndList *LoadObjCharsFile(char *path, void *charData, s32 fromEnd) {
    NNSG2dBinaryFileHeader *file;

    file = LoadFile(path, fromEnd);
    if (file == NULL) {
        return NULL;
    }
    func_02076f78(file, charData);
    return (NNSFndList *) file;
}

void *LoadPaletteFile(char *path, void *paletteData, s32 fromEnd) {
    NNSG2dBinaryFileHeader *file;

    file = LoadFile(path, fromEnd);
    if (file == NULL) {
        return NULL;
    }
    GetUnpackedPaletteData(file, paletteData);
    return file;
}
