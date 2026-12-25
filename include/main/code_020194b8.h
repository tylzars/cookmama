#pragma once

#include "types.h"
#include "animation_data_unpack.h"
#include "cell_data_unpack.h"
#include "code_020730bc.h"
#include "code_02076fc8.h"
#include "main/code_020187d8.h"

struct Unk02008cf8B;
struct Unk02019544;
struct Unk0206eaec;
struct Unk020780bc;
struct Unk0207a9cc;
struct Unk020780bcB;
struct Unk020781c0;
struct Unk020781c0B;
struct Unk0209ff90;
struct Unk020a1608;
struct Unk020a1608B;
struct Unk020a2940;
struct Unk020a4060;
struct Unk020a5780;
struct Unk020a7358;
struct Unk020d3320;
struct Unk020d3328;
struct PictureFiles;

struct Unk02019544 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ char *mUnk_0c;
};

struct Unk0206eaec {
    /* 00 */ struct Unk0206eaec *mUnk_00;
    /* 04 */ struct Unk0206eaec *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

struct Unk020780bc {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ void *mUnk_0c;
};

struct Unk020780bcB {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08[1];
};

struct Unk020781c0 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ void *mUnk_14;
};

struct Unk020781c0B {
    /* 00 */ s32 mUnk_00[3];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk0209ff90 {
    /* 0 */ char *mUnk_00[5];
};

struct Unk020a1608B {
    /* 0 */ char *mUnk_00;
    /* 4 */ char *mUnk_04;
    /* 8 */ char *mUnk_08;
};

struct Unk020a1608 {
    /* 0 */ struct Unk020a1608B mUnk_00[5];
};

struct Unk020a2940 {
    /* 0 */ char *mUnk_00[5];
};

struct Unk020a4060 {
    /* 0 */ char *mUnk_00[5];
};

struct Unk020a7358 {
    /* 00 */ char *mUnk_00;
    /* 04 */ char *mUnk_04;
    /* 08 */ char *mUnk_08;
    /* 0c */ char *mUnk_0c;
    /* 10 */ s8 mUnk_10;
    /* 11 */ s8 mUnk_11;
    /* 12 */ s8 mUnk_12;
    /* 13 */ s8 mUnk_13;
    /* 14 */ s8 mUnk_14;
    /* 15 */ u8 pad_15[0x3];
    /* 18 */ s32 mUnk_18[20];
};

struct Unk020d3320 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct PictureFiles {
    /* 00 */ NNSFndList *mPaletteFile;
    /* 04 */ NNSFndList *mCharsFile;
    /* 08 */ s32 mScreenMapFile;
    /* 0c */ NNSG2dBinaryFileHeader *mCellsFile;
    /* 10 */ NNSG2dBinaryFileHeader *mCellAnimsFile;
    /* 14 */ struct Unk0207a9cc *mScreenMap;
    /* 18 */ struct Unk020780bc *mPalette;
    /* 1c */ struct Unk020781c0 *mChars;
    /* 20 */ NNSG2dCellDataBank *mCells;
    /* 24 */ AnimBank *mCellAnims;
    /* 28 */ struct Unk020781c0B mCharsVram;
    /* 4c */ struct Unk020780bcB mPaletteVram;
    /* 58 */ u8 pad_58[0x8];
    /* 60 */ struct Unk0206eaec *mCharsBlock;
    /* 64 */ struct Unk0206eaec *mPaletteBlock;
};

extern s32 data_0208f338[];
extern s32 data_02094364[];
extern s32 data_0209fac4[];
extern struct Unk02019544 data_0209fb90[29];
extern struct Unk0209ff90 data_0209fd60[28];
extern struct Unk0209ff90 data_0209ff90[28];
extern struct Unk0201aac4 data_020a01c0[23];
extern char *data_020a0b18[1][100][7];
extern struct Unk020a1608 data_020a1608[82];
extern struct Unk020a2940 data_020a2940[296];
extern struct Unk020a4060 data_020a4060[296];
extern struct Unk020a5780 data_020a5780[297];
extern struct Unk020a7358 data_020a7358[81];
extern void (*data_020d3318)();
extern s32 data_020d331c;
extern struct Unk020d3320 data_020d3320;
extern struct Unk020d3328 data_020d3328;

s32 func_020194b8(void);
s32 func_020194f4(s32 a0);
struct Unk02019544 *func_02019544(s32 a0);
void *func_0201955c(s32 a0);
void *func_02019598(s32 a0);
struct Unk020a5780 *func_020195ac(s32 a0);
s32 *func_02019674(s32 a0);
char *func_02019684(s32 a0, s32 a1);
struct Unk020a7358 *func_02019758(s32 a0);
struct Unk020d3328 *func_020197fc(void);
s32 func_02019808(void);
void func_02019818(s32 a0);
void func_020199d0(void);
void func_02019a14(void);
s32 func_02019b4c(void *a0);
s32 func_02019bc8(void);
void func_02019c34(void);
