#include "code_0200fe88.h"
#include "code_02006440.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_02012770.h"

void MBi_ReloadCache(Unk0200fbc4 *a0) {
    struct Unk0200fe88C *v1;
    struct Unk0200fe88B *v2;
    s32 v3;
    u8 b4[72];

    v1 = ((struct Unk0200fe88 *) a0)->mUnk_14;
    v2 = ((struct Unk0200fe88 *) a0)->mUnk_10;
    func_02009c90((struct Unk02009c90 *) b4);
    v3 = v2->mUnk_00;
    if (func_02009a0c((struct Unk020098f8 *) b4, FS_FindArchive((char *) v1->mUnk_10, v1->mUnk_14), v3,
                      v3 + v2->mUnk_04, -1) != 0) {
        if (v2->mUnk_04 == func_02009818(b4, v2->mUnk_08, v2->mUnk_04)) {
            v2->mUnk_0c = 2;
        }
        FS_CloseFile((FSFile *) b4);
    }
    if (v2->mUnk_0c == 2) {
        return;
    }
    func_02006440();
}
