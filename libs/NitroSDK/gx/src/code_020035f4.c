#include "code_020035f4.h"

extern u32 sTexLCDCBlk1;
extern u32 sTexLCDCBlk2;
extern Unk020035f4 gTextureBlockTable[16];
extern u32 sTex;
extern u32 gTextureLoadBankMask;
u32 func_02001554(void);

void GX_BeginLoadTex(void) {
    s32 r = func_02001554();

    gTextureLoadBankMask = r;
    sTexLCDCBlk1 = gTextureBlockTable[r].mUnk_00 << 12;
    sTex = gTextureBlockTable[r].mUnk_02 << 12;
    sTexLCDCBlk2 = gTextureBlockTable[r].mUnk_04 << 12;
}
