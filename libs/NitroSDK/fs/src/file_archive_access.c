#include "file_archive_access.h"

extern u16 *gParentStateFieldPtrTable[6];

u16 GetParentStateFieldByIndex(u32 a) {
    return *gParentStateFieldPtrTable[a];
}
