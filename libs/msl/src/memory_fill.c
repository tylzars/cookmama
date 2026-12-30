#include "memory_fill.h"
#include "word_aligned_memory_fill.h"

u8 *memset(u8 *dest, s32 value, s32 total) {
    MemsetBody(dest, value, total);
    return dest;
}
