#include "code_020093ec.h"

s32 func_020082e8(FSFile *a0, u32 a1);
FSFile *func_020094d8(FSArchive *a0);
void FSi_ExecuteAsyncCommand(FSFile *a0);
void FSi_ReleaseCommand(FSFile *a0, FSResult a1);

// Runs one command to completion, then runs the commands queued behind it; returns 1 when the command finished without
// error.
BOOL FSi_ExecuteSyncCommand(FSFile *file) {
    FSFile *next;

    FSi_ReleaseCommand(file, func_020082e8(file, file->mCommand));
    next = func_020094d8(file->mArc);
    if (next != 0) {
        FSi_ExecuteAsyncCommand(next);
    }
    return file->mError == ARCHIVE_COMMAND_RESULT_SUCCESS;
}
