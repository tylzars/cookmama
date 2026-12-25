#pragma once

#include "types.h"
#include "code_020730bc.h"
#include "code_02076fc8.h"

struct Unk020226d0;
struct Unk0202e38cZ;
struct Unk0202e404Z;
struct Unk0202e6ac;
struct Unk0202e848;
struct Unk0202e848B;
struct Unk0202e848V;
struct Unk0202e848W;
struct Unk0202e848Y;
struct Unk0202e9ac;
struct Unk0202e9acB;
struct Unk0202e9acC;
struct Unk0202e9acD;
struct Unk0202ea34;
struct Unk0202ea34B;
struct Unk0202ea34C;
struct Unk0206eaec;
struct Unk02077c9cY;
struct Unk02077c9cZ;
struct Unk02077978B;
struct Unk02077e54;
struct Unk02078888;
struct Unk0207a9cc;
struct Unk0207ae64;
struct Unk0207ae64B;
struct Unk0207bd88S;
struct Unk0207bd88T;
struct Unk0207bd88V;
struct Unk0207bd88W;
struct Unk020afad9;
struct Unk020afadb;
struct Unk020d34c4;
struct Unk021008c8B;
struct Unk02116cd4;

struct Unk0202e38cZ {
    /* 0 */ s32 pad_00[3];
    /* c */ s32 mUnk_0c;
};

struct Unk0202e404Z {
    /* 0 */ s32 pad_00[3];
    /* c */ s32 mUnk_0c;
};

struct Unk0207bd88S {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

enum Unk0202e848_84 {
    UNK0202E848_84_0 = 0,
    UNK0202E848_84_1 = 1,
    UNK0202E848_84_2 = 2,
    UNK0202E848_84_4 = 4,
    UNK0202E848_84_8 = 8,
    UNK0202E848_84_10 = 0x10
};

enum Unk0202e848_8c { UNK0202E848_8C_0 = 0, UNK0202E848_8C_1 = 1, UNK0202E848_8C_2 = 2, UNK0202E848_8C_3 = 3 };

struct Unk0202e848 {
    /* 00 */ struct Unk0202e848B *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ struct Unk02078888 *mUnk_08;
    /* 0c */ void *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 (*mUnk_1c)();
    /* 20 */ s32 (*mUnk_20)();
    /* 24 */ s32 mUnk_24;
    /* 28 */ struct Unk02116cd4 *mUnk_28;
    /* 2c */ struct Unk0207bd88T *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ struct Unk0207bd88S mUnk_38;
    /* 40 */ void *mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
    /* 70 */ struct Unk0202e848B *mUnk_70;
    /* 74 */ struct Unk0202e848B *mUnk_74;
    /* 78 */ u16 *mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mUnk_80;
    /* 84 */ enum Unk0202e848_84 mUnk_84;
    /* 88 */ u16 mUnk_88;
    /* 8a */ u16 mUnk_8a;
    /* 8c */ enum Unk0202e848_8c mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ u16 mUnk_94;
};

struct Unk0202e848Y {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk0202e848B {
    /* 00 */ struct Unk0202e848Y mUnk_00;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 (*mUnk_18)();
    /* 1c */ s32 (*mUnk_1c)();
    /* 20 */ s32 (*mUnk_20)();
    /* 24 */ s32 (*mUnk_24)();
    /* 28 */ s32 (*mUnk_28)();
    /* 2c */ s32 (*mUnk_2c)();
    /* 30 */ struct Unk0202e848B *mUnk_30;
    /* 34 */ s32 (*mUnk_34)();
    /* 38 */ s32 (*mUnk_38)();
    /* 3c */ s32 (*mUnk_3c)();
    /* 40 */ s32 (*mUnk_40)();
    /* 44 */ s32 (*mUnk_44)();
};

struct Unk0202e848V {
    /* 0 */ struct Unk0202e848Y mUnk_00;
};

struct Unk0202e848W {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk0202e9acD {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk0202e9ac {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ struct Unk0202e9acD mUnk_08;
};

struct Unk0202e9acB {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0202e9acC {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0202ea34 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk0202ea34B {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0202ea34C {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk02077c9cY {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk02077c9cZ {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x6];
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk02077e54 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
};

struct Unk02078888 {
    /* 00 */ s32 mUnk_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk0207a9cc {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
};

struct Unk0207ae64 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x8];
    /* 10 */ s32 mUnk_10;
    /* 14 */ void *mUnk_14;
};

struct Unk0207ae64B {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk0207bd88T {
    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0207bd88V {
    /* 0 */ u16 mUnk_00[2];
};

struct Unk0207bd88W {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk020afad9 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x4];
};

struct Unk020afadb {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x4];
};

struct Unk021008c8B {
    /* 00 */ u8 pad_00[0x24];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0xe];
    /* 36 */ u16 mUnk_36;
};

struct Unk02116cd4 {
    /* 00 */ struct Unk0207bd88W mUnk_00;
    /* 10 */ struct Unk0207bd88V mUnk_10[1];
    /* 14 */ s32 pad_14[3];
};

extern struct Unk0202e848V data_020819c0;
extern u8 data_020afa88[];
extern u8 data_020afa94[];
extern struct Unk020afad9 data_020afad9[];
extern struct Unk020afadb data_020afadb[];
extern struct Unk021008c8B *data_021008c8;
extern struct Unk02077e54 data_021008cc;
extern struct Unk02077e54 data_021008e8;
extern struct Unk0202e848B data_02100904;
extern struct Unk0202e848B data_0210094c;
extern struct Unk0202e848B data_02100994;
extern u8 data_02100bac[];
extern struct Unk0202e6ac *data_02100bb0;
extern s32 data_02100bb4[];

void *func_0202dfd8(u8 *a0, void *a1, s32 a2);
NNSFndList *func_0202e010(u8 *a0, void *a1, s32 a2);
void *func_0202e048(u8 *a0, s32 *a1, s32 a2);
NNSG2dBinaryFileHeader *func_0202e080(u8 *a0, void *a1, s32 a2);
void func_0202e0b8(struct Unk020226d0 *a0, struct Unk020d34c4 *a1);
void func_0202e38c(s32 a0);
void func_0202e404(s32 a0, s32 a1, s32 a2, s32 a3, void *a4);
void func_0202e4c4(void *a0, void *a1);
struct Unk0206eaec *func_0202e5e0(struct Unk020d34c4 *a0);
void func_0202e680(void *a0);
void *func_0202e6ac(s32 a0, s32 a1, s32 a2);
void *func_0202e6ec(s32 *a0);
s32 func_0202e710(void);
void func_0202e770(void);
void func_0202e7d8(struct Unk02077c9cY *a0);
void func_0202e7f0(struct Unk02077c9cY *a0);
void func_0202e808(struct Unk02077978B *a0, s32 a1);
void func_0202e828(struct Unk02077978B *a0, s32 a1);
void func_0202e848(void *a0, struct Unk0202e848B *a1, struct Unk0202e848B *a2);
void func_0202e944(struct Unk0202e848 *a0, struct Unk0202e848B *a1);
s32 func_0202e9ac(struct Unk0202e9ac *a0, struct Unk0202e9acB *a1, struct Unk0202e9acC *a2);
s32 func_0202ea34(struct Unk0202ea34 *a0, struct Unk0202ea34B *a1, struct Unk0202ea34C *a2);
void func_0202eaa8(void *a0, s32 a1);
void func_0202eac0(void);
void func_0202eae0(void);
void func_0202eb00(void);
void func_0202eb14(void);
void func_0202eb28(void);
void func_0202eb34(void);
void func_0202eb48(s32 a0);
void func_0202eb60(s32 a0);
void func_0202eb78(s32 a0);
struct Unk0202e6ac *func_0202eb84(void);
void func_0202ebc4(s32 a0);
