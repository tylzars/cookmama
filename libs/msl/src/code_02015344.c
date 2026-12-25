#include "code_02015344.h"
#include "memory_copy_fill_and_search.h"

u8 *memset(u8 *dest, s32 value, s32 total) {
    MemsetBody(dest, value, total);
    return dest;
}
