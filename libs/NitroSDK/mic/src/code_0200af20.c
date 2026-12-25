#include "code_0200af20.h"

s8 *MIC_GetLastSamplingAddress(void) {
    return (s8 *) (*(volatile s32 *) 0x27fff90);
}
