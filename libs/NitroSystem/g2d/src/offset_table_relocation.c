#include "offset_table_relocation.h"

void RelocateOffsetTable(OffsetTable *table) {
    u16 i;

    table->mEntries = (void **) ((u8 *) table->mEntries + (u32) table);
    for (i = 0; i < table->mCount; i++) {
        table->mEntries[i] = (u8 *) table + (u32) table->mEntries[i];
    }
}
