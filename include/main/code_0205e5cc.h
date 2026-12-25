#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0205e5ccY;
struct Unk0205e5ccZ;
struct Unk0205ec20T;
struct Unk0205ec20U;
struct Unk0205ec20V;
struct Unk0205ec20W;
struct Unk0205edb0Z;
struct Unk0205f0e4Z;
struct Unk0205f1b0Z;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0205e5ccY {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205e5ccZ *mUnk_1c;
    /* 20 */ s32 pad_20[14];
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

struct Unk0205e5ccZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0205ec20V {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk0205ec20U {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
};

struct Unk0205ec20T {
    /* 00 */ struct Unk0205ec20V mUnk_00[5];
    /* 14 */ struct Unk0205ec20U mUnk_14[5];
};

struct Unk0205ec20W {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[6];
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mUnk_3c[5];
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 pad_53[0x1];
    /* 54 */ s32 mUnk_54;
};

struct Unk0205edb0Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[23];
    /* 60 */ s32 mUnk_60;
};

struct Unk0205f0e4Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[7];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 pad_38[2];
    /* 40 */ s32 mUnk_40;
};

struct Unk0205f1b0Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[14];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
};

extern struct Unk0205ec20T data_020bcb98[];
extern u8 data_020bcc10[];
extern struct Unk0205ec20T *data_0211210c;
extern struct PictureFiles data_02112114;
extern struct PictureFiles data_0211217c;
extern struct PictureFiles data_021121e4;
extern void (*data_02112250)();

void func_0205e5cc(void);
void func_0205e6f4(void);
void func_0205ebdc(void);
void func_0205ec20(void);
void func_0205edb0(void);
void func_0205ee24(void);
void func_0205ee58(void);
s32 func_0205ef00(void);
void func_0205efa8(void);
void func_0205efc4(void);
void func_0205f000(void);
void func_0205f0e4(void);
void func_0205f1b0(void);
void func_0205f21c(void);
