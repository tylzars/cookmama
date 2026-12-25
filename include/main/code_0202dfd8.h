#pragma once

#include "types.h"
#include "code_020730bc.h"
#include "code_02076fc8.h"

struct PictureFileNames;
struct Unk0202e6ac;
struct Unk0202e848;
struct Unk0202e848B;
struct Unk0202e848V;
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
struct PictureFiles;
struct Unk021008c8B;
struct Unk02116cd4;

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
    /* 40 */ s32 mUnk_40;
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
    /* 18 */ void (*mUnk_18)();
    /* 1c */ void (*mUnk_1c)();
    /* 20 */ void (*mUnk_20)();
    /* 24 */ void (*mUnk_24)();
    /* 28 */ s32 (*mUnk_28)();
    /* 2c */ s32 (*mUnk_2c)();
    /* 30 */ struct Unk0202e848B *mUnk_30;
    /* 34 */ s32 (*mUnk_34)();
    /* 38 */ void (*mUnk_38)();
    /* 3c */ void (*mUnk_3c)();
    /* 40 */ void (*mUnk_40)();
    /* 44 */ void (*mUnk_44)();
};

struct Unk0202e848V {
    /* 0 */ struct Unk0202e848Y mUnk_00;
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

enum Unk02077e54C { UNK_02077E54_0 = 0, UNK_02077E54_1 = 1 };

struct Unk02077e54B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk02077e54 {
    /* 00 */ enum Unk02077e54C mUnk_00;
    /* 04 */ struct Unk02077e54B mUnk_04;
    /* 0a */ struct Unk02077e54B mUnk_0a;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[0x4];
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
    /* 00 */ s32 mUnk_00;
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

extern const struct Unk0202e848V gSubSurfaceOrigin;
extern char gFontName[];
extern char gFontBase00NclrName[];
extern struct Unk021008c8B *gMainHeap;
extern struct Unk02077e54 gOamManagerSub;
extern struct Unk02077e54 gOamManagerMain;
extern struct Unk0202e848B gSurfaceMain;
extern struct Unk0202e848B gSurfaceSub;
extern struct Unk0202e848B gSurface3d;
extern struct NNSSndSeqPlayer *gMusicHandle;
extern struct Unk0202e6ac *gSoundHeapBuffer;
extern s32 gFrameSoundEffects[];

void *LoadPaletteFile(char *path, void *paletteData, s32 fromEnd);
NNSFndList *LoadObjCharsFile(char *path, void *charData, s32 fromEnd);
void *LoadBgCharsFile(char *path, s32 *charData, s32 fromEnd);
NNSG2dBinaryFileHeader *LoadScreenMapFile(char *path, void *screenData, s32 fromEnd);
void LoadPictureFiles(struct PictureFileNames *a0, struct PictureFiles *a1);
void LoadFontPalette(s32 screens);
void LoadPaletteRange(s32 isObj, s32 screen, s32 firstRow, s32 rowCount, void *path);
void LoadBackground(void *names, void *keepOut);
struct Unk0206eaec *ReleasePictureFiles(struct PictureFiles *files);
void FreeMemory(void *block);
void *AllocMemory(s32 size, s32 fill, s32 alignment);
void *FreeMemoryAndClearPointer(s32 *blockPtr);
BOOL InitMainHeap(void);
void InitRenderers(void);
s32 AddAffineSub(struct Unk02077c9cY *mtx);
s32 AddAffineMain(struct Unk02077c9cY *mtx);
s32 AddOamSub(struct Unk02077978B *oam, s32 affineIndex);
s32 AddOamMain(struct Unk02077978B *oam, s32 affineIndex);
void InitRenderers2d(void *mainRenderer, struct Unk0202e848B *mainSurface, struct Unk0202e848B *subSurface);
void InitRenderer3d(struct Unk0202e848 *renderer, struct Unk0202e848B *surface);
BOOL IsCellRectVisible(struct Unk0202e9ac *cell, struct Unk0202e9acB *mtx, struct Unk0202e9acC *viewRect);
BOOL IsCellRadiusVisible(struct Unk0202ea34 *cell, struct Unk0202ea34B *mtx, struct Unk0202ea34C *viewRect);
void InitOamManager(void *manager, s32 screen);
void EndRenderSub(void);
void EndRenderMain(void);
void BeginRenderSub(void);
void BeginRenderMain(void);
void EndRender3d(void);
void BeginRender3d(void);
void PauseMusic(s32 pause);
void SetMusicVolume(s32 volume);
void SetMasterVolume(s32 volume);
struct Unk0202e6ac *UpdateSound(void);
void StopSound(s32 effectNo);
