#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02043c30Z;
struct Unk02043db4Y;
struct Unk02043db4Z;
struct Unk02043e8cZ;
struct Unk02043f44Z;
struct Unk02044204;
struct Unk02044204Z;
struct Unk020444b8Z;
struct Unk020445d8Z;
struct Unk020446acZ;
struct Unk0206d914;
struct Unk020b855c;
struct Unk020b8560;
struct Unk020b8562;
struct Unk020b8564;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210e8a0;
struct Unk02113804;

struct Unk02043c30Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[11];
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
};

struct Unk02043db4Y {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mUnk_0a;
};

struct Unk02043db4Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ s16 mUnk_30;
};

struct Unk02043e8cZ {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s16 mUnk_30;
};

struct Unk02043f44Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s16 mUnk_30;
    /* 32 */ u16 mUnk_32;
};

struct Unk02044204 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ u16 mUnk_08;
};

struct Unk02044204Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s16 mUnk_30;
};

struct Unk020444b8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mUnk_28;
};

struct Unk020445d8Z {
    /* 00 */ s32 pad_00[30];
    /* 78 */ struct Unk0210bc6c *mUnk_78;
    /* 7c */ struct Unk0210bc6c *mUnk_7c;
};

struct Unk020446acZ {
    /* 00 */ struct Unk0210bc6c *mUnk_00[30];
    /* 78 */ struct Unk0210bc6c *mUnk_78;
    /* 7c */ s32 pad_7c[1];
    /* 80 */ struct Unk0210bc6c *mUnk_80;
};

struct Unk0206d914 {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk020b855c {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk020b8560 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x8];
};

struct Unk020b8562 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x8];
};

struct Unk020b8564 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x8];
};

struct Unk0210e8a0 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[30];
    /* 78 */ struct Unk0210bc6c *mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ struct Unk02044204 *mUnk_80;
};

struct Unk02113804 {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ u8 pad_04[0x10];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ struct Unk0206d914 *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

extern struct Unk020b855c data_020b855c[];
extern struct Unk020b8560 data_020b8560[];
extern struct Unk020b8562 data_020b8562[];
extern struct Unk020b8564 data_020b8564[];
extern s32 data_0210e7d4;
extern u16 data_0210e7d8[];
extern s32 data_0210e828[];
extern struct Unk02043db4Y *data_0210e8a0[];
extern struct Unk020d34c4 data_0210e924;
extern struct Unk020d34c4 data_0210e98c;
extern u8 data_0210ea5c[];

void func_02043afc(void);
void func_02043ba4(void);
s32 func_02043bd8(s32 a0, s32 a1);
void func_02043c30(void);
s32 func_02043db4(void);
void func_02043e8c(void);
void func_02043f44(s32 a0);
void func_02044204(void);
void func_020444b8(void);
void func_020445d8(void);
void func_020446ac(void);
s32 func_02044794(void);
