#include "code_0200fe88.h"
#include "code_02006440.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "multiboot_communication.h"

void MBi_ReloadCache(DataRangeLoadJob *a0) {
    MBiCacheList *v1;
    MBiCacheInfo *v2;
    s32 v3;
    FSFile b4;

    v1 = a0->mDataRangeTable;
    v2 = a0->mDataRange;
    FS_InitFile(&b4);
    v3 = v2->mSrc;
    if (FS_OpenFileDirect(&b4, FS_FindArchive((char *) v1->mUnk_10, v1->mUnk_14), v3, v3 + v2->mLen, -1) != 0) {
        if (v2->mLen == FS_ReadFile(&b4, v2->mPtr, v2->mLen)) {
            v2->mState = 2;
        }
        FS_CloseFile(&b4);
    }
    if (v2->mState == 2) {
        return;
    }
    OS_Terminate();
}
