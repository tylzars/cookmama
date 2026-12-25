#include "code_02015344.h"
#include "memory_copy_fill_and_search.h"

// non-matching: size, frame: 4 bytes larger (0x18 vs 0x14); 3 words differ (first +0x10)
u8 *func_02015344(u8 *a0, s32 a1, s32 a2) {
    MemsetBody(a0, a1, a2);
    return a0;
}
