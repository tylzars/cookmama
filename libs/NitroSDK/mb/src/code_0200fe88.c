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
    struct Unk0200fe88C *v1;
    struct Unk0200fe88B *v2;
    s32 v3;
    FSFile b4;

    v1 = ((struct Unk0200fe88 *) a0)->mUnk_14;
    v2 = ((struct Unk0200fe88 *) a0)->mUnk_10;
    FS_InitFile(&b4);
    v3 = v2->mUnk_00;
    if (FS_OpenFileDirect(&b4, FS_FindArchive((char *) v1->mUnk_10, v1->mUnk_14), v3, v3 + v2->mUnk_04, -1) != 0) {
        if (v2->mUnk_04 == FS_ReadFile(&b4, v2->mUnk_08, v2->mUnk_04)) {
            v2->mUnk_0c = 2;
        }
        FS_CloseFile(&b4);
    }
    if (v2->mUnk_0c == 2) {
        return;
    }
    OS_Terminate();
}
