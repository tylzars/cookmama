#include "code_02009fb0.h"
#include "code_02004850.h"
#include "code_02008ea4.h"

void FSi_OnRomReadDone(void *arg) {
    FS_NotifyArchiveAsyncEnd(arg, 0);
}
