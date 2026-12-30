#include "code_0207468c.h"
#include "file_command_translation.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "file_lookup_open_and_read_request.h"
#include "code_020730bc.h"
#include "code_020740f4.h"
#include "code_02074470.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"

void NNS_SndArcInit(NNSSndArc *arc, u8 *filePath, struct NNSSndHeap *heap, s32 symbolLoadFlag) {
    arc->mInfo = 0;
    arc->mFat = 0;
    arc->mSymbol = 0;
    if (FS_ConvertPathToFileID(&arc->mFileId, (const char *) filePath) == 0) {
        return;
    }
    FS_InitFile(&arc->mFile);
    if (FS_OpenFileFast(&arc->mFile, arc->mFileId) == 0) {
        return;
    }
    arc->mFileOpen = 1;
    if (NNS_SndArcSetup(arc, heap, symbolLoadFlag) != 0) {
        sCurrent = arc;
    }
}
