#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_02027b44.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "os_reset.h"
#include "power_management_commands.h"
#include "registers.h"

void main(void) {
    func_0202f07c();
    func_0202f8b4();
    if (func_0202f0c4() != 0) {
        func_0202f564((s32(*)()) func_02018dc0, 0xff02);
    } else {
        if (func_0202f770() == 0) {
            func_02018f1c();
        }
        func_0202f74c(&data_0210adb0, data_0210aca0);
        func_0202f564((s32(*)()) func_02027d70, 0xff02);
    }
    while (TRUE) {
        if ((*HW_BUTTON_XY_BUF & 0x8000) >> 0xf == 1) {
            func_0203048c();
            PM_GoSleepMode(0xc, 0, 0);
        } else {
            func_0202eb84();
            func_0202f430();
            reg_G3_SWAP_BUFFERS = 1;
            OS_WaitVBlankIntr();
        }
    }
}

s32 func_02000b48(s32 a0) {
    return a0;
}

s32 func_02000b44(s32 a0) {
    return a0;
}
