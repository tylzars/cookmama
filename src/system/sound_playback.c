#include "system/sound_playback.h"
#include "player_channel_priority_and_tempo.h"
#include "sound_handle_release.h"
#include "sound_pause_and_handle_init.h"
#include "sound_handle_stop_sequence.h"
#include "sound_archive_info_and_file_access.h"
#include "sound_archive_open.h"
#include "sound_heap_free_size_and_sections.h"
#include "sound_heap_load_state.h"
#include "sound_archive_group_loading.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "sound_heap_allocation_and_save_state.h"
#include "sound_player_sequence_count.h"

#define MUSIC_NONE 0x3e7

u16 gCurrentMusic = MUSIC_NONE;
u8 *gSoundArchivePath = (u8 *) "/Data/sound/sound_data.sdat";
struct SoundEffectEntry gSoundEffectTable[126] = {
    {0, 0, 0, 0, 0},     {9, 0, 2, 0, 60},    {9, 0, 2, 1, 60},    {9, 0, 2, 2, 60},    {9, 0, 2, 3, 60},
    {9, 0, 2, 4, 60},    {9, 0, 2, 5, 60},    {9, 0, 2, 6, 60},    {9, 0, 2, 7, 60},    {9, 0, 2, 8, 60},
    {9, 0, 2, 9, 60},    {9, 0, 2, 10, 60},   {9, 0, 2, 11, 60},   {9, 0, 2, 12, 60},   {9, 0, 2, 13, 60},
    {9, 0, 2, 14, 60},   {9, 0, 2, 15, 60},   {9, 0, 2, 16, 60},   {9, 0, 2, 17, 60},   {9, 0, 2, 18, 60},
    {9, 0, 2, 19, 60},   {9, 0, 2, 20, 60},   {9, 0, 2, 21, 60},   {9, 0, 2, 22, 60},   {9, 0, 2, 23, 60},
    {10, 1, 3, 0, 60},   {11, 2, 4, 0, 60},   {12, 3, 5, 0, 60},   {13, 4, 6, 0, 60},   {14, 5, 7, 0, 60},
    {15, 6, 8, 0, 60},   {16, 7, 9, 0, 60},   {17, 8, 10, 0, 60},  {18, 9, 11, 0, 60},  {19, 10, 12, 0, 60},
    {20, 11, 13, 0, 60}, {21, 12, 14, 0, 60}, {22, 13, 15, 0, 60}, {23, 14, 16, 0, 90}, {24, 15, 17, 0, 90},
    {25, 16, 18, 0, 90}, {26, 17, 19, 0, 60}, {27, 18, 20, 0, 60}, {28, 19, 21, 0, 60}, {29, 20, 22, 0, 60},
    {30, 21, 23, 0, 60}, {31, 22, 24, 0, 60}, {32, 23, 25, 0, 60}, {33, 24, 26, 0, 60}, {34, 25, 27, 0, 60},
    {35, 26, 28, 0, 60}, {36, 27, 29, 0, 60}, {37, 28, 30, 0, 60}, {38, 29, 31, 0, 60}, {39, 30, 32, 0, 60},
    {40, 31, 33, 0, 60}, {41, 32, 34, 0, 60}, {42, 33, 35, 0, 60}, {43, 34, 36, 0, 60}, {44, 35, 37, 0, 60},
    {46, 36, 38, 0, 60}, {47, 37, 39, 0, 60}, {47, 37, 37, 1, 60}, {48, 38, 40, 0, 60}, {49, 39, 41, 0, 60},
    {50, 40, 42, 0, 60}, {45, 41, 43, 0, 60}, {51, 42, 44, 0, 60}, {51, 42, 44, 1, 60}, {51, 42, 44, 2, 60},
    {60, 51, 53, 0, 60}, {60, 51, 53, 1, 60}, {52, 43, 45, 0, 60}, {53, 44, 46, 0, 60}, {54, 45, 47, 0, 60},
    {55, 46, 48, 0, 60}, {56, 47, 49, 0, 60}, {56, 47, 49, 1, 60}, {56, 47, 49, 2, 60}, {57, 48, 50, 0, 60},
    {58, 49, 51, 0, 60}, {59, 50, 52, 0, 60}, {59, 50, 52, 1, 60}, {59, 50, 52, 2, 60}, {61, 52, 54, 0, 60},
    {62, 53, 55, 0, 60}, {63, 54, 56, 0, 60}, {64, 55, 57, 0, 60}, {65, 56, 58, 0, 60}, {66, 57, 59, 0, 60},
    {67, 58, 60, 0, 60}, {68, 59, 61, 0, 60}, {68, 59, 61, 1, 60}, {69, 60, 62, 0, 60}, {69, 60, 62, 1, 60},
    {69, 60, 62, 2, 60}, {70, 61, 63, 0, 60}, {71, 62, 64, 0, 60}, {72, 63, 65, 0, 60}, {73, 64, 66, 0, 60},
    {74, 65, 67, 0, 60}, {75, 66, 68, 0, 60}, {76, 67, 69, 0, 60}, {77, 68, 70, 0, 60}, {78, 69, 71, 0, 60},
    {80, 72, 74, 0, 60}, {82, 73, 75, 0, 60}, {82, 73, 75, 1, 60}, {82, 73, 75, 2, 60}, {83, 74, 76, 0, 60},
    {79, 70, 72, 0, 60}, {79, 70, 72, 1, 60}, {81, 71, 73, 0, 60}, {84, 75, 77, 0, 60}, {84, 75, 77, 1, 60},
    {85, 76, 78, 0, 60}, {85, 76, 78, 1, 60}, {86, 77, 79, 0, 60}, {87, 78, 80, 0, 60}, {88, 79, 81, 0, 60},
    {89, 80, 82, 0, 60}, {90, 81, 83, 0, 60}, {91, 82, 84, 0, 60}, {91, 82, 84, 1, 60}, {92, 83, 85, 0, 60},
    {93, 84, 86, 0, 60},
};

struct NNSSndSeqPlayer *gSoundEffectHandle;
struct NNSSndSeqPlayer *gMusicHandle;
struct MemoryBlock *gSoundHeapBuffer;
struct NNSSndHeap *gSoundHeap;
s32 gFrameSoundEffects[20];
NNSSndArc gSoundArchive;

void InitSound(void) {
    struct MemoryBlock *heapBuffer;
    NNSSndHeap *heap;
    u8 *path;

    gCurrentMusic = MUSIC_NONE;
    NNS_SndInit();
    heapBuffer = AllocMemory(0xc0000, 0, -0x10);
    gSoundHeapBuffer = heapBuffer;
    heap = NNS_SndHeapCreate(heapBuffer, 0xc0000);
    path = gSoundArchivePath;
    gSoundHeap = heap;
    NNS_SndArcInit(&gSoundArchive, path, heap, 0);
    NNS_SndArcPlayerSetup(gSoundHeap);
    if (NNS_SndArcGetPlayerInfo(0xa)) {
        NNS_SndPlayerSetPlayableSeqCount(0xa, 0x10);
        NNS_SndArcGetPlayerInfo(0xa);
    }
    NNS_SndArcLoadGroup(9, gSoundHeap);
    NNS_SndHeapSaveState(gSoundHeap);
    NNS_SndHandleInit(&gMusicHandle);
    NNS_SndHandleInit(&gSoundEffectHandle);
}

void SetupSoundSmallHeap(void) {
    struct MemoryBlock *heapBuffer;
    NNSSndHeap *heap;
    u8 *path;

    gCurrentMusic = MUSIC_NONE;
    heapBuffer = AllocMemory(0x20000, 0, -0x10);
    gSoundHeapBuffer = heapBuffer;
    heap = NNS_SndHeapCreate(heapBuffer, 0x20000);
    path = gSoundArchivePath;
    gSoundHeap = heap;
    NNS_SndArcInit(&gSoundArchive, path, heap, 0);
    NNS_SndArcPlayerSetup(gSoundHeap);
    NNS_SndArcLoadGroup(9, gSoundHeap);
    NNS_SndHeapSaveState(gSoundHeap);
    NNS_SndHandleInit(&gMusicHandle);
    NNS_SndHandleInit(&gSoundEffectHandle);
}

void ReleaseSound(void) {
    NNS_SndHandleReleaseSeq(&gMusicHandle);
    NNS_SndHandleReleaseSeq(&gSoundEffectHandle);
    NNS_SndHeapDestroy(gSoundHeap);
    FreeMemory(gSoundHeapBuffer);
}

void PlayMusic(u32 seqNo) {
    if (gCurrentMusic == seqNo) {
        return;
    }
    if (seqNo >= 9) {
        return;
    }
    NNS_SndHeapLoadState(gSoundHeap, 1);
    NNS_SndArcLoadSeq(seqNo, gSoundHeap);
    NNS_SndArcPlayerStartSeq(&gMusicHandle, seqNo);
    NNS_SndPlayerSetChannelPriority(&gMusicHandle, 0x7f);
    SetMusicTempoRatio(0x100);
    gCurrentMusic = seqNo;
}

void SetMusicTempoRatio(s32 ratio) {
    NNS_SndPlayerSetTempoRatio(&gMusicHandle, ratio);
}

u16 *StopMusic(void) {
    NNS_SndPlayerStopSeq(&gMusicHandle, 0x1e);
    gCurrentMusic = MUSIC_NONE;
    return &gCurrentMusic;
}

void StopMusicEx(s32 fadeFrames) {
    NNS_SndPlayerStopSeq(&gMusicHandle, fadeFrames);
    gCurrentMusic = MUSIC_NONE;
}

void GetSoundHeapFreeSize(void) {
    GetSoundHeapAllocatableSize(gSoundHeap);
}

void PlaySoundEffect(s32 effectNo) {
    s32 playingCount;
    s32 i;
    s32 other;
    s32 seqArcNo;
    u8 *seqArcNoPtr;

    if (effectNo >= 0x7e) {
        return;
    }
    if (effectNo < 0) {
        return;
    }
    GetSoundHeapFreeSize();
    playingCount = NNS_SndPlayerCountPlayingSeqByPlayerNo(0xa);
    if (playingCount >= 0xe) {
        return;
    }
    i = 0;
    if (gFrameSoundEffects[0] != 0) {
        do {
            other = gFrameSoundEffects[i];
            if (effectNo == other) {
                return;
            }
            i++;
        } while (gFrameSoundEffects[i] != 0);
    }
    gFrameSoundEffects[i] = effectNo;
    seqArcNoPtr = &gSoundEffectTable[0].mSeqArcNo + effectNo * sizeof(struct SoundEffectEntry);
    seqArcNo = *seqArcNoPtr;
    if (seqArcNo == 0) {
        NNS_SndArcPlayerStartSeqArc(&gSoundEffectHandle, seqArcNo, gSoundEffectTable[effectNo].mSeqArcIndex);
    } else {
        NNS_SndArcLoadGroup(gSoundEffectTable[effectNo].mGroupNo, gSoundHeap);
        NNS_SndArcPlayerStartSeqArc(&gSoundEffectHandle, *seqArcNoPtr, gSoundEffectTable[effectNo].mSeqArcIndex);
    }
    NNS_SndPlayerSetChannelPriority(&gSoundEffectHandle, gSoundEffectTable[effectNo].mChannelPriority);
}
