#include "system/sound_renderers_memory_and_picture_loading.h"
#include "vram_load_2d_graphics.h"
#include "arena_low_allocation.h"
#include "arena_init_and_bound_queries.h"
#include "card_common_init_and_resource_lock.h"
#include "sound_system_master_volume.h"
#include "sound_system_init_and_update.h"
#include "sound_player_volume.h"
#include "sound_pause_and_handle_init.h"
#include "stop_all_sequences.h"
#include "stop_sequences_by_archive_entry.h"
#include "sound_heap_internal_sections.h"
#include "expanded_heap_create_allocate_and_free.h"
#include "character_data_unpack.h"
#include "screen_and_palette_unpack.h"
#include "textured_quad_drawing.h"
#include "oam_manager_and_palette_upload.h"
#include "image_and_palette_proxies.h"
#include "cell_renderer_drawing_and_matrix_stack.h"
#include "expanded_heap_block_size.h"
#include "system/task_and_memory_block.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/memory_and_string_wrappers.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "background_setup_and_oam_quads.h"

struct CellRenderer gRenderer3d;
struct CellRenderer gRendererMain;
struct CellRenderer gRendererSub;

const struct SubSurfaceOrigin gSubSurfaceOrigin = {{0, 0xc0000}};
char gFontName[12] = "font_base00";
char gFontBase00NclrName[32] = "data/font/obj/font_base00.NCLR";
struct MainHeapView *gMainHeap;
struct OamManager gOamManagerMain;
struct OamManager gOamManagerSub;
struct RendererSurface gSurfaceMain;
struct RendererSurface gSurface3d;
struct RendererSurface gSurfaceSub;

void StopSound(s32 effectNo) {
    if (effectNo < 0) {
        NNS_SndPlayerStopSeqAll(0xf);
        return;
    }
    StopSeqPlayersBySeqNoAndArc(gSoundEffectTable[effectNo].mSeqArcNo, gSoundEffectTable[effectNo].mSeqArcIndex, 0xf);
}

struct MemoryBlock *UpdateSound(void) {
    struct MemoryBlock *heapBuffer;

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
    StartRendererDraw(&gRenderer3d);
}

void EndRender3d(void) {
    StopRendererDraw();
}

void BeginRenderMain(void) {
    StartRendererDraw(&gRendererMain);
}

void BeginRenderSub(void) {
    StartRendererDraw(&gRendererSub);
}

void EndRenderMain(void) {
    StopRendererDraw();
    UploadAndResetOamManager(&gOamManagerMain);
}

void EndRenderSub(void) {
    StopRendererDraw();
    UploadAndResetOamManager(&gOamManagerSub);
}

void InitOamManager(void *manager, s32 screen) {
    ReserveOamRange(manager, 0, 0x80, screen);
}

static inline u8 IsCellRadiusVisible_inline(NNSG2dCellDataWithBR *cell) {
    return (u8) (cell->mCellAttr & 0x3f) << 2;
}

BOOL IsCellRadiusVisible(NNSG2dCellDataWithBR *cell, struct AffineTransform *mtx, struct RendererSurface *surface) {
    s32 radius;
    s32 deltaY;
    s32 deltaX;
    s32 top;
    s32 left;
    s32 right;
    s32 bottom;

    radius = IsCellRadiusVisible_inline(cell) << 0xc;
    deltaX = mtx->mTransX - surface->mOrigin.mX;
    deltaY = mtx->mTransY - surface->mOrigin.mY;
    bottom = deltaY + radius;
    top = deltaY - radius;
    left = deltaX - radius;
    right = deltaX + radius;
    if (bottom > 0 && top < surface->mHeight && right > 0 && left < surface->mWidth) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsCellRectVisible(struct CellRectView *cell, struct AffineTransform *mtx, struct RendererSurface *surface) {
    struct CellRect *rect;
    s32 deltaX;
    s32 deltaY;
    s32 maxY;
    s32 minX;
    s32 maxX;
    s32 minY;

    rect = &cell->mRect;
    deltaX = mtx->mTransX - surface->mOrigin.mX;
    deltaY = mtx->mTransY - surface->mOrigin.mY;
    minX = deltaX + (rect->mMinX << 0xc);
    maxX = deltaX + (rect->mMaxX << 0xc);
    minY = deltaY + (rect->mMinY << 0xc);
    maxY = deltaY + (rect->mMaxY << 0xc);
    if (rect->mMaxX == -0x8000) {
        return TRUE;
    }
    if (maxY > 0 && minY < surface->mHeight && maxX > 0 && minX < surface->mWidth) {
        return TRUE;
    }
    return FALSE;
}

void InitRenderer3d(struct CellRenderer *renderer, struct RendererSurface *surface) {
    InitRendererSurface(surface);
    surface->mOrigin.mX = 0;
    surface->mOrigin.mY = 0;
    surface->mWidth = 0x100000;
    surface->mHeight = 0xc0000;
    surface->mAddOamCallback = NULL;
    surface->mAddAffineCallback = NULL;
    surface->mVisibilityCallback = IsCellRadiusVisible;
    surface->mTarget = PICTURE_TARGET_3D;
    InitRenderer(renderer);
    AddRendererSurface(renderer, surface);
}

void InitRenderers2d(struct CellRenderer *mainRenderer, struct RendererSurface *mainSurface,
                     struct RendererSurface *subSurface) {
    s32 *originWords;
    struct Vec2Fx origin;

    InitRendererSurface(mainSurface);
    InitRendererSurface(subSurface);
    originWords = (s32 *) &origin;
    originWords[0] = 0;
    originWords[1] = 0;
    mainSurface->mOrigin = origin;
    mainSurface->mWidth = 0x100000;
    mainSurface->mHeight = 0xc0000;
    mainSurface->mAddOamCallback = AddOamMain;
    mainSurface->mAddAffineCallback = AddAffineMain;
    mainSurface->mVisibilityCallback = IsCellRectVisible;
    mainSurface->mTarget = PICTURE_TARGET_MAIN;
    subSurface->mOrigin = gSubSurfaceOrigin.mOrigin;
    subSurface->mWidth = 0x100000;
    subSurface->mHeight = 0xc0000;
    subSurface->mAddOamCallback = AddOamSub;
    subSurface->mAddAffineCallback = AddAffineSub;
    subSurface->mVisibilityCallback = IsCellRectVisible;
    subSurface->mVisibilityCallback = NULL;
    subSurface->mTarget = PICTURE_TARGET_SUB;
    InitRenderer(mainRenderer);
    AddRendererSurface(mainRenderer, mainSurface);
    InitRenderer(&gRendererSub);
    AddRendererSurface(&gRendererSub, subSurface);
}

BOOL AddOamMain(struct OamEntry *oam, s32 affineIndex) {
    return AddOamEntry(&gOamManagerMain, oam, affineIndex);
}

BOOL AddOamSub(struct OamEntry *oam, s32 affineIndex) {
    return AddOamEntry(&gOamManagerSub, oam, affineIndex);
}

s32 AddAffineMain(struct MtxFx22 *mtx) {
    return AddOamAffine(&gOamManagerMain, mtx);
}

s32 AddAffineSub(struct MtxFx22 *mtx) {
    return AddOamAffine(&gOamManagerSub, mtx);
}

void InitRenderers(void) {
    InitOamBuffers();
    InitOamManager(&gOamManagerMain, 0);
    InitOamManager(&gOamManagerSub, 1);
    InitRenderer3d(&gRenderer3d, &gSurface3d);
    InitRenderers2d(&gRendererMain, &gSurfaceMain, &gSurfaceSub);
    SetupOrthoProjection();
}

BOOL InitMainHeap(void) {
    u32 arenaLo;
    u32 arenaSize;

    arenaLo = (u32) OS_GetArenaLo(0);
    arenaSize = ((u32) OS_GetArenaHi(0) & ~0xf) - ((arenaLo + 0xf) & ~0xf);
    gMainHeap = (struct MainHeapView *) NNS_FndCreateExpHeapEx(OS_AllocFromArenaLo(0, arenaSize, 0x10), arenaSize, 0);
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
    enum { ALLOCATE_FROM_START } fromEnd;
    struct PictureFiles files;

    record = names;
    MemsetWrapper(&files, 0, 0x68);
    fromEnd = ALLOCATE_FROM_START;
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
        files.mPaletteFile = LoadPaletteFile(record->mSource.mNcbrName, &files.mPalette, TRUE);
        if (files.mPaletteFile == NULL) {
            return;
        }
    }
    SetupBg(record->mSource.mTarget, files.mScreenMap, files.mChars, (struct PaletteDataView *) files.mPalette, NULL,
            NULL, (s32) record->mSource.mPaletteName, record->mSource.mCharBase);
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

    files.mPaletteFile = LoadPaletteFile(path, &files.mPalette, TRUE);
    size = rowCount << 5;
    source = (u8 *) files.mPalette->mRawData + (firstRow << 5);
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

    files.mPaletteFile = LoadPaletteFile(gFontBase00NclrName, &files.mPalette, TRUE);
    palette = files.mPalette->mRawData;
    DC_FlushRange(palette + 0x1a0, 0x60);
    if ((screens & 1) != 0) {
        GX_LoadOBJPltt(palette + 0x1a0, 0x1a0, 0x60);
    }
    if ((screens & 2) != 0) {
        GXS_LoadOBJPltt(palette + 0x1a0, 0x1a0, 0x60);
    }
    FreeFile(files.mPaletteFile);
}

void LoadPictureFiles(struct PictureFileNames *names, struct PictureFiles *files) {
    char *paletteName;
    NNSG2dPaletteData *palette;
    s32 target;
    NNSG2dPaletteData *subPalette;
    char *charsName;
    struct CharsData *flushedChars;
    struct CharsData *chars;
    s32 charsFileSize;
    char *ncbrName;
    struct CharsData *flushedNcbrChars;
    struct CharsData *ncbrChars;
    char *cellsName;
    char *cellAnimsName;

    files->mPaletteBlock = NULL;
    files->mCharsBlock = NULL;
    InitImageProxy(&files->mCharsVram);
    InitPaletteProxy(&files->mPaletteVram);
    paletteName = names->mSource.mPaletteName;
    if (paletteName != NULL) {
        files->mPaletteFile = LoadPaletteFile(paletteName, &files->mPalette, TRUE);
        palette = files->mPalette;
        DC_FlushRange(palette->mRawData, palette->mSzByte);
        target = names->mSource.mTarget;
        if (target == PICTURE_TARGET_3D) {
            files->mPaletteBlock =
                AllocVramBlock(1, (NNS_FndGetSizeForMBlockExpHeap(files->mPaletteFile) + 0x3ff) & ~0x3ff);
            UploadPaletteProxy(files->mPalette, files->mPaletteBlock->mOffset, names->mSource.mTarget,
                               &files->mPaletteVram);
        } else if (target == PICTURE_TARGET_SUB) {
            subPalette = files->mPalette;
            GXS_LoadOBJPltt(subPalette->mRawData, 0, subPalette->mSzByte - 0x60);
        } else {
            UploadPaletteProxy(files->mPalette, names->mSource.mPaletteAddress, target, &files->mPaletteVram);
        }
        FreeFileAndClearPointer((s32 *) files);
    }
    charsName = names->mSource.mCharsName;
    if (charsName != NULL) {
        files->mCharsFile = LoadObjCharsFile(charsName, &files->mChars, TRUE);
        flushedChars = files->mChars;
        DC_FlushRange(flushedChars->mData, flushedChars->mSize);
        chars = files->mChars;
        if (chars->mMapping == 0) {
            UploadImageProxyAtFixedAddress(chars, names->mSource.mCharsAddress, names->mSource.mTarget,
                                           &files->mCharsVram);
        } else {
            charsFileSize = NNS_FndGetSizeForMBlockExpHeap(files->mCharsFile);
            if (names->mSource.mTarget == PICTURE_TARGET_MAIN) {
                files->mCharsBlock = AllocVramBlock(2, (charsFileSize + 0x3ff) & ~0x3ff);
            } else {
                files->mCharsBlock = AllocVramBlock(3, (charsFileSize + 0x3ff) & ~0x3ff);
            }
            UploadImageProxyAtBlock(files->mChars, files->mCharsBlock->mOffset, names->mSource.mTarget,
                                    &files->mCharsVram);
        }
        FreeFileAndClearPointer((s32 *) (&files->mCharsFile));
        if (StrstrWrapper(names->mSource.mCharsName, gFontName)) {
            gFontFiles[names->mSource.mTarget] = files;
        }
    }
    ncbrName = names->mSource.mNcbrName;
    if (ncbrName != NULL) {
        files->mCharsFile = LoadObjCharsFile(ncbrName, &files->mChars, TRUE);
        flushedNcbrChars = files->mChars;
        DC_FlushRange(flushedNcbrChars->mData, flushedNcbrChars->mSize);
        ncbrChars = files->mChars;
        if (((ncbrChars->mCharFormatBits >> 8) & 1) != 0) {
            SetupImageProxy(ncbrChars, names->mSource.mCharsAddress, names->mSource.mTarget, &files->mCharsVram);
        } else {
            if (ncbrChars->mMapping == 0) {
                UploadImageProxyAtFixedAddress(ncbrChars, names->mSource.mCharsAddress, names->mSource.mTarget,
                                               &files->mCharsVram);
            } else {
                files->mCharsBlock =
                    AllocVramBlock(0, (NNS_FndGetSizeForMBlockExpHeap(files->mCharsFile) + 0x3ff) & ~0x3ff);
                UploadImageProxyAtBlock(files->mChars, files->mCharsBlock->mOffset, names->mSource.mTarget,
                                        &files->mCharsVram);
            }
            FreeFileAndClearPointer((s32 *) (&files->mCharsFile));
        }
    }
    cellsName = names->mSource.mCellsName;
    if (cellsName != NULL) {
        files->mCellsFile = LoadNcerFile(cellsName, &files->mCells, FALSE);
    }
    cellAnimsName = names->mSource.mCellAnimsName;
    if (cellAnimsName == NULL) {
        return;
    }
    files->mCellAnimsFile = LoadNanrFile(cellAnimsName, &files->mCellAnims, FALSE);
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
    UnpackBgCharsFile(file, charData);
    return file;
}

NNSFndList *LoadObjCharsFile(char *path, void *charData, s32 fromEnd) {
    NNSG2dBinaryFileHeader *file;

    file = LoadFile(path, fromEnd);
    if (file == NULL) {
        return NULL;
    }
    UnpackObjCharsFile(file, charData);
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
