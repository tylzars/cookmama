#include "code_02009cfc.h"
#include "code_02008ea4.h"
#include "main/code_02000b44.h"

s32 FS_TryLoadTable(struct Unk0202e6ac *mem, s32 size) {
    return FS_LoadArchiveTables(&fsi_arc_rom, (s32) mem, size);
}
