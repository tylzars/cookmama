#include "code_02076f08.h"
#include "code_02076fc8.h"
#include "screen_data_unpack.h"

s32 func_02076f78(NNSG2dBinaryFileHeader *a0, s32 *a1) {
    s32 v1;

    v1 = (s32) FindPartByTag(a0, 0x43484152);
    if (v1 == 0) {
        *a1 = 0;
        return 0;
    }
    func_02076f68(v1 + 8);
    *a1 = v1 + 8;
    return 1;
}

void func_02076f68(s32 a0) {
    *(s32 *) ((u8 *) a0 + 0x14) += a0;
}

s32 func_02076f18(NNSG2dBinaryFileHeader *a0, s32 *a1) {
    s32 v1;

    v1 = (s32) FindPartByTag(a0, 0x43484152);
    if (v1 == 0) {
        *a1 = 0;
        return 0;
    }
    func_02076f08(v1 + 8);
    *a1 = v1 + 8;
    return 1;
}

void func_02076f08(s32 a0) {
    *(s32 *) ((u8 *) a0 + 0x14) += a0;
}
