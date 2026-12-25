#include "code_0201266c.h"
#include "code_02012770.h"
#include "multiboot_communication.h"

extern struct MBiParam *p_mbi_param;
void func_02013138(WirelessMessage *result);

int MBi_SendMP(void *data, u32 size, u32 childMask) {
    MBiParam *work;
    u32 value;
    s32 result;
    u16 sizeHalfword;
    u16 childMaskHalfword;
    sizeHalfword = size;
    childMaskHalfword = childMask;
    work = p_mbi_param;
    if (work->mMPStarted == 0 || work->mResetting == 1) {
        return 1;
    }
    switch (work->mMode) {
        case MULTIBOOT_MODE_PARENT:
            if (work->mContSend == 0) {
                value = 0x3e8;
            } else {
                value = 0;
            }
            result = MBi_SetMPData(work->mCommandCallback, (u32) data, sizeHalfword, value, childMaskHalfword);
            if (result == 2) {
                p_mbi_param->mDataQueued = 1;
            }
            if (result == 2) {
                result = 0;
            }
            return result;
        case MULTIBOOT_MODE_CHILD:
            result = MBi_SetMPData(func_02013138, (u32) data, sizeHalfword, 0, childMaskHalfword);
            if (result == 2) {
                p_mbi_param->mDataQueued = 1;
            }
            if (result == 2) {
                result = 0;
            }
            return result;
        default:
            return 1;
    }
}
