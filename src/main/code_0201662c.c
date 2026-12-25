#include "main/code_0201662c.h"
#include "code_0200e794.h"
#include "main/code_02017df0.h"

s32 func_02016684(void) {
    if (!data_020c6274) {
        return 0;
    }
    return (u16) WM_GetLinkLevel();
}

void func_0201665c(s32 a0) {
    func_0201801c();
    data_020c6294[a0] = 0;
    func_02018004();
}

void func_0201662c(void) {
    void (**v1)(void);

    for (v1 = __sinit__; v1 != 0 && *v1 != 0; v1++) {
        (*v1)();
    }
}
