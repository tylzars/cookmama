#pragma once

#include "types.h"
#include "code_02001230.h"

extern u16 data_020c2b4a;
extern u16 data_020c2b4c;
extern u16 data_020c2b4e;
extern u16 data_020c2b50;
extern u16 data_020c2b52;
extern u16 data_020c2b54;
extern u16 data_020c2b56;
extern u16 data_020c2b58;
extern u16 data_020c2b5a;
extern u16 data_020c2b5c;
extern u16 data_020c2b5e;
extern u16 data_020c2b60;
extern VramBankMasks gVramBankMasks;

s32 GX_DisableBankForSubOBJExtPltt(void);
s32 GX_DisableBankForSubBGExtPltt(void);
s32 GX_DisableBankForSubOBJ(void);
s32 GX_DisableBankForSubBG(void);
s32 GX_DisableBankForLCDC(void);
s32 GX_DisableBankForARM7(void);
s32 GX_DisableBankForClearImage(void);
s32 GX_DisableBankForTexPltt(void);
s32 GX_DisableBankForTex(void);
s32 GX_DisableBankForOBJExtPltt(void);
s32 GX_DisableBankForBGExtPltt(void);
s32 GX_DisableBankForOBJ(void);
s32 GX_DisableBankForBG(void);
