#include "file_open_read_and_seek.h"
#include "synchronous_archive_command.h"
#include "file_open_and_close.h"

u32 OS_RestoreInterrupts(u32 enabled);
void OS_SleepThread(OSThreadQueue *queue);
u32 OS_DisableInterrupts(void);

// Waits until the file has no command pending; runs the command itself if it has neither started nor been marked to
// wait. Returns 1 when the command finished without error.
BOOL FS_WaitAsync(FSFile *file) {
    BOOL needsRun;
    u32 savedInterrupts;

    needsRun = FALSE;
    savedInterrupts = OS_DisableInterrupts();
    if (((file->mStat & FILE_STATUS_BIT_BUSY) ? 1 : 0) != 0) {
        needsRun = (file->mStat & (FILE_STATUS_BIT_SYNC | FILE_STATUS_BIT_STARTED)) == 0;
        if (needsRun) {
            file->mStat |= FILE_STATUS_BIT_SYNC;
            do {
                OS_SleepThread(&file->mQueue);
            } while ((file->mStat & FILE_STATUS_BIT_STARTED) == 0);
        } else {
            do {
                OS_SleepThread(&file->mQueue);
            } while (((file->mStat & FILE_STATUS_BIT_BUSY) ? 1 : 0) != 0);
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
    if (needsRun) {
        return FSi_ExecuteSyncCommand(file);
    }
    return file->mError == ARCHIVE_COMMAND_RESULT_SUCCESS;
}
