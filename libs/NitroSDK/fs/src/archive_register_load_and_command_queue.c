#include "archive_register_load_and_command_queue.h"
#include "synchronous_archive_command.h"
#include "file_open_and_close.h"

FSFile *FSi_NextCommand(FSArchive *archive);
u32 OS_RestoreInterrupts(u32 enabled);
u32 OS_DisableInterrupts(void);
void OS_WakeupThread(OSThreadQueue *queue);
s32 FSi_TranslateCommand(FSFile *file, u32 command);

// Runs the given command and then the following queued ones, until one continues in the background or one has a thread
// waiting for it (that thread is woken).
void FSi_ExecuteAsyncCommand(FSFile *file) {
    FSArchive *archive;
    u32 savedInterrupts;

    archive = file->mArc;
    if (file == NULL) {
        return;
    }
    do {
        savedInterrupts = OS_DisableInterrupts();
        file->mStat |= FILE_STATUS_BIT_STARTED;
        if (((file->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
            OS_WakeupThread(&file->mQueue);
            OS_RestoreInterrupts(savedInterrupts);
            return;
        }
        file->mStat |= FILE_STATUS_BIT_ASYNC;
        OS_RestoreInterrupts(savedInterrupts);
        if (FSi_TranslateCommand(file, file->mCommand) == ARCHIVE_COMMAND_RESULT_RUNNING_IN_BACKGROUND) {
            return;
        }
        file = FSi_NextCommand(archive);
    } while (file != NULL);
}
