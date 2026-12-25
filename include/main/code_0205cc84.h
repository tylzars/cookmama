#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk02052234Z;
struct Unk0205ccfcX;
struct Unk0205cd64Z;
struct Unk0205cf24X;
struct Unk0205d0fcY;
struct Unk0205d184X;
struct Unk0205d2a4Y;
struct Unk0205d2a4Z;
struct Unk0205d448Y;
struct Unk0205d448Z;
struct Unk0205d760Y;
struct Unk0205d760Z;
struct Unk0210bc6c;

struct Unk0205ccfcX {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk0205cd64Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk0205cf24X {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0205d0fcY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk02052234Z *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk0205d184X {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ s32 pad_3c[1];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u8 pad_4a[0x4];
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205d2a4Y {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0205d2a4Z *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[3];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u8 pad_4a[0x2];
    /* 4c */ u16 mUnk_4c;
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205d2a4Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
};

struct Unk0205d448Y {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0205d448Z *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[3];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u16 mUnk_4a;
    /* 4c */ u8 pad_4c[0x2];
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205d448Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk0205d760Y {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0205d760Z *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[3];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u8 pad_4a[0x2];
    /* 4c */ u16 mUnk_4c;
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205d760Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

extern u8 data_02083fe8[];
extern struct Unk0205ccfcX data_02084020;
extern u8 data_020bc7f0[];
extern u8 data_02111f00[];
extern u8 data_02111fd4[];

void func_0205cc84(void);
void func_0205ccc8(void);
void func_0205ccfc(void);
s32 func_0205cd64(void);
void func_0205ce28(void);
void func_0205ce44(void);
void func_0205ce80(void);
void func_0205cf14(s32 a0);
void func_0205cf24(void);
void func_0205d0fc(void);
void func_0205d178(void);
void func_0205d184(void);
void func_0205d2a4(void);
void func_0205d448(void);
void func_0205d5d4(void);
void func_0205d760(void);
