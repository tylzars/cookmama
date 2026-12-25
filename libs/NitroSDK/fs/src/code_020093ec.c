#include "code_020093ec.h"

s32 FSi_TranslateCommand(FSFile *a0, u32 a1);
FSFile *FSi_NextCommand(FSArchive *a0);
void FSi_ExecuteAsyncCommand(FSFile *a0);
void FSi_ReleaseCommand(FSFile *a0, FSResult a1);

// Runs one command to completion, then runs the commands queued behind it; returns 1 when the command finished without
// error.
BOOL FSi_ExecuteSyncCommand(FSFile *file) {
    FSFile *next;

    FSi_ReleaseCommand(file, FSi_TranslateCommand(file, file->mCommand));
    next = FSi_NextCommand(file->mArc);
    if (next != 0) {
        FSi_ExecuteAsyncCommand(next);
    }
    return file->mError == ARCHIVE_COMMAND_RESULT_SUCCESS;
}
