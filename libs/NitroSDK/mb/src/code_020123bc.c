#include "code_020123bc.h"
#include "code_020082e8.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"

u32 MBi_ReadIconInfo(const u8 *a0, void *a1, s32 a2) {
    s32 v1;
    s32 v2;
    struct Unk020123bcZ b0;

    v1 = a2 != 0 ? 0x200 : 0x20;
    v2 = ((s32) a1);
    if (a2 != 0) {
        v2 += 0x20;
    }
    if (((char *) a0) == 0) {
        return 0;
    }
    func_02009c90((struct Unk02009c90 *) (&b0));
    if (FS_OpenFile((FSFile *) (&b0), ((char *) a0)) == 0) {
        return 0;
    }
    if (v1 != b0.mUnk_28 - b0.mUnk_24) {
        FS_CloseFile((FSFile *) (&b0));
        return 0;
    }
    func_02009818(&b0, (void *) v2, v1);
    FS_CloseFile((FSFile *) (&b0));
    return 1;
}
