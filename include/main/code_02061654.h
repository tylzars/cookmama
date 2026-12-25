#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct Unk0205632cZ;
struct Unk02061654Y;
struct Unk02061814Z;
struct Unk0206191cZ;
struct Unk02061becY;
struct Unk02061becZ;
struct Unk02061d6cZ;
struct Unk02061eacX;
struct Unk02062070X;
struct Unk020620fcX;
struct Unk020620fcY;
struct Unk020620fcZ;

struct Unk02061654Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205632cZ *mUnk_1c;
    /* 20 */ struct Unk0205632cZ *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[3];
    /* 38 */ s32 mUnk_38;
};

struct Unk02061814Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[8];
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk0206191cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ void *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
};

struct Unk02061becY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205632cZ *mUnk_1c;
    /* 20 */ s32 pad_20[5];
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 pad_3c[1];
    /* 40 */ s32 mUnk_40;
};

struct Unk02061becZ {
    /* 00 */ char *mUnk_00[5];
};

struct Unk02061d6cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk02061eacX {
    /* 00 */ s32 pad_00[9];
    /* 24 */ void *mUnk_24;
    /* 28 */ void *mUnk_28;
};

struct Unk02062070X {
    /* 0 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk020620fcZ {
    /* 0 */ s32 pad_00[7];
};

struct Unk020620fcX {
    /* 0 */ struct Unk020620fcZ mUnk_00;
};

struct Unk020620fcY {
    /* 00 */ struct Unk020620fcZ mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

extern struct Unk02061becZ data_020842e0;
extern struct Unk02061becZ data_020842f4;
extern struct Unk02061becZ data_02084308;
extern struct Unk020620fcX data_0208431c;
extern struct Unk02062070X data_02084338;
extern s32 (*data_02112598)();
extern u8 data_0211259c[];
extern u8 data_02112644[];
extern u8 data_021126ac[];
extern u8 data_02112714[];

void func_02061654(void);
void func_02061814(void);
void func_0206191c(void);
void func_02061bec(void);
void func_02061d6c(void);
void func_02061dd4(void);
void func_02061eac(void);
void func_0206203c(void);
void func_02062070(void);
s32 func_020620fc(void);
void func_02062184(void);
void func_020621a0(void);
void func_020621dc(void);
