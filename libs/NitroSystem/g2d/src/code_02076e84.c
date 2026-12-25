#include "code_02076e84.h"
#include "code_02076bd8.h"
#include "code_02076fc8.h"
#include "code_0207705c.h"
#include "screen_data_unpack.h"

void func_02076ed4(s32 a0) {
    func_0207705c((Unk0207705c *) (a0 + 8));
}

s32 func_02076e84(NNSG2dBinaryFileHeader *a0, s32 *a1) {
    s32 v1;

    v1 = (s32) FindPartByTag(a0, 0x4345424b);
    if (v1 == 0) {
        *a1 = 0;
        return 0;
    }
    func_02076dac(v1 + 8);
    *a1 = v1 + 8;
    return 1;
}
