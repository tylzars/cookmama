#include "sound_archive_setup.h"
#include "archive_register_load_and_async_end.h"
#include "file_read_and_seek.h"
#include "file_lookup_open_and_read_request.h"
#include "sound_system_init_and_update.h"
#include "sound_stream_and_sequence_player_setup.h"
#include "sound_capture_effect.h"
#include "sound_archive_info_and_file_access.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "sound_heap_allocation_and_levels.h"

BOOL NNS_SndArcSetup(NNSSndArc *arc, NNSSndHeap *heap, s32 symbolLoadFlag) {
    s32 bytesRead;

    if (FS_SeekFile(&arc->mFile, 0, 0) == 0) {
        return FALSE;
    }
    if (FS_ReadFile(&arc->mFile, arc, 0x30) != 0x30) {
        return FALSE;
    }
    if (heap != NULL) {
        arc->mInfo =
            NNS_SndHeapAlloc(heap, arc->mHeader.mInfoSize, (NNSSndHeapDisposeCallback) InfoDisposeCallback, arc, 0);
        if (arc->mInfo == NULL) {
            return FALSE;
        }
        if (FS_SeekFile(&arc->mFile, arc->mHeader.mInfoOffset, 0) == 0) {
            return FALSE;
        }
        bytesRead = FS_ReadFile(&arc->mFile, arc->mInfo, arc->mHeader.mInfoSize);
        if (bytesRead != arc->mHeader.mInfoSize) {
            return FALSE;
        }
        arc->mFat =
            NNS_SndHeapAlloc(heap, arc->mHeader.mFatSize, (NNSSndHeapDisposeCallback) FatDisposeCallback, arc, 0);
        if (arc->mFat == NULL) {
            return FALSE;
        }
        if (FS_SeekFile(&arc->mFile, arc->mHeader.mFatOffset, 0) == 0) {
            return FALSE;
        }
        bytesRead = FS_ReadFile(&arc->mFile, arc->mFat, arc->mHeader.mFatSize);
        if (bytesRead != arc->mHeader.mFatSize) {
            return FALSE;
        }
        if (symbolLoadFlag != 0 && arc->mHeader.mSymbolDataSize != 0) {
            arc->mSymbol = NNS_SndHeapAlloc(heap, arc->mHeader.mSymbolDataSize,
                                            (NNSSndHeapDisposeCallback) SymbolDisposeCallback, arc, 0);
            if (arc->mSymbol == NULL) {
                return FALSE;
            }
            if (FS_SeekFile(&arc->mFile, arc->mHeader.mSymbolDataOffset, 0) == 0) {
                return FALSE;
            }
            bytesRead = FS_ReadFile(&arc->mFile, arc->mSymbol, arc->mHeader.mSymbolDataSize);
            if (bytesRead != arc->mHeader.mSymbolDataSize) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
