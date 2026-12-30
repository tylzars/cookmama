#include "background_size.h"
#include "cell_drawing_and_background_setup.h"
#include "registers.h"

u16 *const gBgControlRegs[8] = {
    (u16 *) 0x4000008, (u16 *) 0x400000a, (u16 *) 0x400000c, (u16 *) 0x400000e,
    (u16 *) 0x4001008, (u16 *) 0x400100a, (u16 *) 0x400100c, (u16 *) 0x400100e,
};

void GetBgScreenSize(s32 *width, s32 *height, s32 bgIndex) {
    s32 layer;
    s32 sizeCode;
    s32 bgMode;
    s32 side;
    s32 columns;
    s32 rows;

    layer = bgIndex & 3;
    sizeCode = (*gBgControlRegs[bgIndex] & 0xc000) >> 0xe;
    bgMode = bgIndex <= 3 ? reg_GX_DISPCNT & 7 : reg_GXS_DB_DISPCNT & 7;
    if ((layer == 2 && (bgMode == 2 || bgMode >= 4)) || (layer == 3 && bgMode >= 1)) {
        side = 0x10 << sizeCode;
        *width = side;
        *height = side;
        return;
    }
    columns = (sizeCode & 1) != 0 ? 0x40 : 0x20;
    *width = columns;
    rows = (sizeCode & 2) != 0 ? 0x40 : 0x20;
    *height = rows;
}
