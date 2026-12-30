#include "narrow_string_functions.h"

char *strcpy(char *dst, char *src) {
    u8 *cursor;
    u8 *srcCursor;
    u32 word;
    u32 alignBytes;

    srcCursor = (u8 *) src;
    cursor = (u8 *) dst;
    alignBytes = (u32) srcCursor & 3;
    if (((u32) cursor & 3) == alignBytes) {
        if (alignBytes != 0) {
            if ((*cursor = *srcCursor) == 0) {
                return dst;
            }
            for (alignBytes = 3 - alignBytes; alignBytes != 0; alignBytes--) {
                if ((*++cursor = *++srcCursor) == 0) {
                    return dst;
                }
            }
            cursor++;
            srcCursor++;
        }
        word = *(u32 *) srcCursor;
        if (!((word + 0xfefefeff) & 0x80808080)) {
            cursor -= 4;
            do {
                *(u32 *) (cursor += 4) = word;
                srcCursor += 4;
                word = *(u32 *) srcCursor;
            } while (!((word + 0xfefefeff) & 0x80808080));
            cursor += 4;
        }
    }
    if ((*cursor = *srcCursor) == 0) {
        return dst;
    }
    while ((*++cursor = *++srcCursor) != 0) {
    }
    return dst;
}

char *strncpy(char *dst, char *src, u32 count) {
    u8 *cursor;
    u8 *srcCursor;

    srcCursor = (u8 *) src;
    cursor = (u8 *) dst;
    count++;
    while (--count) {
        if ((*cursor++ = *srcCursor++) == 0) {
            while (--count) {
                *cursor++ = 0;
            }
            break;
        }
    }
    return dst;
}

char *strcat(char *dst, char *src) {
    u8 *cursor;
    u8 *srcCursor;

    srcCursor = (u8 *) src;
    cursor = (u8 *) dst;
    while (*cursor++) {
    }
    cursor--;
    while ((*cursor++ = *srcCursor++) != 0) {
    }
    return dst;
}

char *strstr(char *haystack, char *needle) {
    u8 *cursor;
    u32 needleFirst;
    u32 needleChar;
    u8 *haystackScan;
    u8 *needleScan;
    u32 haystackChar;

    cursor = (u8 *) haystack;
    if (needle == NULL || (needleFirst = *(u8 *) needle) == 0) {
        return haystack;
    }
    while ((haystackChar = *cursor++) != 0) {
        if (haystackChar == needleFirst) {
            haystackScan = cursor;
            needleScan = (u8 *) &needle[1];
            do {
                needleChar = *needleScan++;
                haystackChar = *haystackScan++;
            } while (haystackChar == needleChar && haystackChar != 0);
            if (needleChar == 0) {
                return (char *) (cursor - 1);
            }
        }
    }
    return NULL;
}
