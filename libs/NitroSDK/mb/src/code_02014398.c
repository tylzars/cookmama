#include "code_02014398.h"
#include "multiboot_communication.h"
#include "code_0200e04c.h"

extern struct MBiParam *p_mbi_param;

u32 MBi_IsSendEnabled(void) {
    u32 result;
    u32 secondCheck;
    u32 firstCheck;
    MBiParam *work;
    result = 0;
    secondCheck = 0;
    firstCheck = 0;
    work = p_mbi_param;
    if (work->mMPStarted == 1) {
        if (work->mDataQueued == 0) {
            firstCheck = 1;
        }
    }
    if (firstCheck != 0) {
        if (work->mResetting == 0) {
            secondCheck = 1;
        }
    }
    if (secondCheck != 0) {
        if (work->mConnectedAids != 0) {
            result = 1;
        }
    }
    return result;
}
