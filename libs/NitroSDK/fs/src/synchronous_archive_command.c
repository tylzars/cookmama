#include "synchronous_archive_command.h"

s32 FSi_TranslateCommand(FSFile *file, u32 command);
FSFile *FSi_NextCommand(FSArchive *archive);
void FSi_ExecuteAsyncCommand(FSFile *file);
void FSi_ReleaseCommand(FSFile *file, FSResult result);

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
