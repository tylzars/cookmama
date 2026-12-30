#include "system/memory_and_string_wrappers.h"
#include "memory_compare_and_absolute_value.h"
#include "memory_fill.h"
#include "memory_copy.h"
#include "narrow_string_functions.h"
#include "string_length_count.h"

void MemcpyWrapper(void *dest, void *src, s32 size) {
    memcpy(dest, src, size);
}

s32 MemcmpWrapper(u16 *first, u8 *second, s32 size) {
    return memcmp(first, second, size);
}

void *MemsetWrapper(void *dest, s32 value, s32 size) {
    return memset(dest, value, size);
}

char *StrcatWrapper(char *dest, char *src) {
    return strcat(dest, src);
}

void StrcpyWrapper(char *dest, char *src) {
    strcpy(dest, src);
}

s32 StrlenWrapper(char *string) {
    return strlen(string);
}

void StrncpyWrapper(char *dest, char *src, s32 size) {
    strncpy(dest, src, size);
}

char *StrstrWrapper(char *string, char *substring) {
    return strstr(string, substring);
}
