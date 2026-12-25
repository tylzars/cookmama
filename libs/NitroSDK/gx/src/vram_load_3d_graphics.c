#include "vram_load_3d_graphics.h"
#include "types.h"

extern u32 gTexturePaletteLoadBankMask;
u32 func_02001540(void);
extern u32 sTexPltt;
extern u16 gTexturePaletteBaseTable[];

void GX_BeginLoadTexPltt(void) {
    s32 r = func_02001540();

    gTexturePaletteLoadBankMask = r;
    sTexPltt = gTexturePaletteBaseTable[r >> 4] << 12;
}
