#pragma once

#include "types.h"

typedef struct OffsetTable {
    /* 00 */ u16 mCount;
    /* 02 */ u16 mUnk_02;
    /* 04 */ void **mEntries;
} OffsetTable;

void RelocateOffsetTable(OffsetTable *table);
