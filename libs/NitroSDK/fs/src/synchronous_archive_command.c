#include "archive_register_load_and_command_queue.h"
#include "file_command_translation.h"
#include "synchronous_archive_command.h"
#include "next_archive_command.h"
#include "file_command_handlers.h"

// Runs one command to completion, then runs the commands queued behind it; returns 1 when the command finished without
// error.
BOOL FSi_ExecuteSyncCommand(FSFile *file) {
    FSFile *next;

    FSi_ReleaseCommand(file, FSi_TranslateCommand(file, file->mCommand));
    next = FSi_NextCommand(file->mArc);
    if (next != NULL) {
        FSi_ExecuteAsyncCommand(next);
    }
    return file->mError == ARCHIVE_COMMAND_RESULT_SUCCESS;
}
