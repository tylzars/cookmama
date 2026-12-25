#include "code_020096f4.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"

FSResult func_02009720(FSArchive *a0, void *a1, u32 a2, u32 a3) {
    MI_CpuCopy8((void *) (a0->mBase + a2), a1, a3);
    return 0;
}

FSResult func_020096f4(FSArchive *a0, const void *a1, u32 a2, u32 a3) {
    MI_CpuCopy8(a1, (void *) (a0->mBase + a2), a3);
    return 0;
}
