#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk020517bcZ;
struct Unk020519ccZ;
struct Unk02051b04Z;
struct Unk02051cb8Z;
struct Unk02051e14Z;
struct Unk02052234Z;
struct Unk020522fcZ;
struct Unk02052390X;

struct Unk020517bcZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk020519ccZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s16 mUnk_30;
};

struct Unk02051b04Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ u16 mUnk_36;
};

struct Unk02051cb8Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0xa];
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
};

struct Unk02051e14Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
};

struct Unk02052234Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020522fcZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ u16 mUnk_30;
};

struct Unk02052390X {
    /* 0 */ struct Unk020226d0 mUnk_00[5];
};

extern struct Unk02052390X data_02083904;
extern s16 data_02110b74[];
extern u8 data_02110c6c[];
extern u8 data_02110cd4[];
extern u8 data_02110d3c[];

void func_020517bc(void);
s32 func_020519cc(u32 a0);
void func_02051b04(void);
void func_02051b80(void);
void func_02051cb8(void);
void func_02051e14(void);
void func_0205209c(void);
void func_02052234(void);
void func_020522cc(void);
void func_020522fc(void);
void func_0205235c(void);
void func_02052390(void);
