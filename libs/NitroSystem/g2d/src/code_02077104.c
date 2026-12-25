#include "code_02077104.h"
#include "code_020771b8.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "registers.h"

s32 data_02115578;

void func_0207713c(void) {
    reg_G3_VIEWPORT = 0xbfff0000;
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_MODE = 1;
}

void func_0207712c(s32 a0) {
    data_02115578 = a0;
}

s32 func_02077118(s32 a0) {
    return data_02115578 & a0;
}

void func_02077104(void *a0) {
    func_020771b8(a0, a0, a0);
}
