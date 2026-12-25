#pragma once

#include "types.h"
#include "code_02004850.h"
#include "code_020091a8.h"

struct Unk020054b8;
struct Unk020082e8;
struct Unk02008ea4;
struct Unk02008f44;
struct Unk02009230;
struct Unk020096f4;
struct Unk02009720;
struct Unk02009828;
struct Unk020098f8;
struct Unk020c4b28;
struct Unk020c4b2c;
struct Unk020c4b2cB;

struct Unk020082e8 {
    /* 0 */ u8 pad_00[0x1];
};

struct Unk02008ea4 {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u8 mUnk_0c[0x10];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u8 pad_20[0x4];
    /* 24 */ struct Unk02009828 *mUnk_24;
};

struct Unk02008f44 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x4];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u8 pad_20[0x8];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ void *mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 (*mUnk_50)();
    /* 54 */ u8 pad_54[0x8];
};

struct Unk02009230 {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ struct Unk020082e8 mUnk_0c;
    /* 0d */ u8 pad_0d[0xf];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u8 mUnk_20[0x38];
    /* 58 */ s32 mUnk_58;
};

struct Unk020096f4 {
    /* 00 */ u8 pad_00[0x28];
    /* 28 */ s32 mUnk_28;
};

struct Unk02009720 {
    /* 00 */ u8 pad_00[0x28];
    /* 28 */ s32 mUnk_28;
};

struct Unk02009828 {
    /* 00 */ struct Unk02009828 *mUnk_00;
    /* 04 */ struct Unk02009828 *mUnk_04;
    /* 08 */ struct Unk02009230 *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ struct Unk020054b8 mUnk_18;
    /* 38 */ s32 mUnk_38;
};

struct Unk020098f8 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ void *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 pad_14[0x10];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk020c4b28 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ struct Unk020c4b28 *mUnk_04;
    /* 08 */ struct Unk020c4b28 *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u8 pad_20[0x8];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 (*mUnk_48)();
    /* 4c */ s32 (*mUnk_4c)();
    /* 50 */ s32 (*mUnk_50)();
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

struct Unk020c4b2cB {
    /* 0 */ struct Unk020c4b28 *mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 mUnk_08;
};

struct Unk020c4b2c {
    /* 0 */ struct Unk020c4b2cB mUnk_00;
};

extern struct Unk020c4b28 *arc_list;
extern struct Unk020c4b2c data_020c4b2c;
void MI_CpuFill8(void *, u32, u32);

void func_02008ea4(struct Unk02008ea4 *a0, s32 a1);
void func_02008f24(FSArchive *a0, FS_ARCHIVE_PROC_FUNC a1, u32 a2);
s32 func_02008f44(struct Unk02008f44 *a0, s32 a1, u32 a2);
u32 func_02009070(FSArchive *a0, u8 *a1, u32 a2, u32 a3, u32 a4, u32 a5, FS_ARCHIVE_READ_FUNC a6,
                  FS_ARCHIVE_WRITE_FUNC a7);
u32 func_020090e8(FSArchive *a0, const char *a1, s32 a2);
