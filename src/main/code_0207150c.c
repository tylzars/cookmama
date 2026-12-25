#include "main/code_0207150c.h"
#include "code_02003d08.h"
#include "main/code_02000b44.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206fccc.h"
#include "main/code_02070850.h"
#include "registers.h"

char gSauteSpNcbrFormat[12] = "%02d.NCBR";
char gSauteSpNcerFormat[12] = "%02d.NCER";
char gSauteSpNanrFormat[12] = "%02d.NANR";
char gSauteSpNclrFormat[12] = "%02d.NCLR";
char gSauteUpNcgrFormat[12] = "%02d.NCGR";
char gSauteUpNcerFormat[12] = "%02d.NCER";
char gSauteUpNclrFormat[12] = "%02d.NCLR";
u8 gSauteBgPaletteName[32] = "data/com/bg/MG_bg02_a00b.NCLR";

s32 SauteLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 2, 4}};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 4, gSauteBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void SauteLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp00*.NCBR", "data/com/obj/MG_a_ksp00.NCER", "data/com/obj/MG_a_ksp00.NANR",
          "data/com/obj/MG_a_ksp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG003_sp10.NCBR", "data/yama/sp/MG003_sp10.NCER", "data/yama/sp/MG003_sp10.NANR",
          "data/yama/sp/MG003_sp10.NCLR"}},
        {{2, "data/yama/obj/MG003_up10.NCGR", 0, "data/yama/obj/MG003_up10.NCER", 0, "data/yama/obj/MG003_up10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", 0, "data/com/obj/MG_b_ksp00.NCLR"}}};

    if (gSauteRecipe->mPanKind == 1) {
        names[0].mSource.mNcbrName[0x16] = 0x34;
        names[0].mSource.mCellsName[0x16] = 0x34;
        names[0].mSource.mCellAnimsName[0x16] = 0x34;
        names[0].mSource.mPaletteName[0x16] = 0x34;
    } else {
        names[0].mSource.mNcbrName[0x16] = 0x30;
        names[0].mSource.mCellsName[0x16] = 0x30;
        names[0].mSource.mCellAnimsName[0x16] = 0x30;
        names[0].mSource.mPaletteName[0x16] = 0x30;
    }
    OS_SPrintf((char *) (names[1].mSource.mNcbrName + 0x15), gSauteSpNcbrFormat, gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mCellsName + 0x15), gSauteSpNcerFormat, gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mCellAnimsName + 0x15), gSauteSpNanrFormat, gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mPaletteName + 0x15), gSauteSpNclrFormat, gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[2].mSource.mCharsName + 0x16), gSauteUpNcgrFormat, gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[2].mSource.mCellsName + 0x16), gSauteUpNcerFormat, gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[2].mSource.mPaletteName + 0x16), gSauteUpNclrFormat, gSauteRecipe->mFileNumber);
    LoadPictureFiles(&names[0], &gSauteAKsp00Files);
    LoadPictureFiles(&names[1], &gSauteSp10Files);
    LoadPictureFiles(&names[2], &gSauteUp10Files);
    LoadPictureFiles(&names[3], &gSauteBKsp00Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gSauteFontFiles);
    LoadFontFiles(FONT_SCREEN_MAIN, &gSauteMainFontFiles);
}
