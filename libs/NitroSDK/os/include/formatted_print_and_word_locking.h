#pragma once

#include "registers.h"
#include "console_type_detection.h"
#include "string_length_count.h"

// Number bases the formatter converts in.
enum {
    FORMAT_BASE_OCTAL = 8,
    FORMAT_BASE_DECIMAL = 10,
    FORMAT_BASE_HEX = 16,
};

// Output cursor of the formatter: room left, next write position, start of the output.
typedef struct dst_string {
    /* 00 */ size_t mLen;  // bytes still free; string_put_char stores only while this is nonzero
    /* 04 */ char *mCur; // next write position; moves on for every byte, stored or not
    /* 08 */ char *mBase; // start of the output (dst)
} dst_string;

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), s32 disableFiq);
void OS_InitLock(void);
int OS_VSNPrintf(char *dst, size_t len, const char *fmt, char *args);
int OS_VSPrintf(char *dst, const char *fmt, char *args);
int OS_SPrintf(char *dst, const char *fmt, ...);
