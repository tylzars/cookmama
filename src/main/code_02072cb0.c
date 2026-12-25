#include "main/code_02072cb0.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "code_02073e2c.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "main/code_020717b0.h"
#include "main/code_02072074.h"
#include "registers.h"

struct AddIngredientsEntry gAddIngredientsTable20[2] = {
    {3, 0, {"Flour", "Flour", "Flour", "Flour", "Flour"}},
    {4, 1, {"Hot water", "Hot water", "Hot water", "Hot water", "Hot water"}},
};
struct AddIngredientsEntry gAddIngredientsTable16[2] = {
    {3, 0, {"Boiled egg", "Boiled egg", "Boiled egg", "Boiled egg", "Boiled egg"}},
    {4, 0, {"Pickle", "Pickle", "Pickle", "Pickle", "Pickle"}},
};
struct AddIngredientsEntry gAddIngredientsTable19[3] = {
    {3, 1, {"Hot water", "Hot water", "Hot water", "Hot water", "Hot water"}},
    {4, 0, {"Dry yeast", "Dry yeast", "Dry yeast", "Dry yeast", "Dry yeast"}},
    {5, 1, {"Olive oil", "Olive oil", "Olive oil", "Olive oil", "Olive oil"}},
};
struct AddIngredientsEntry gAddIngredientsTable21[3] = {
    {3, 0, {"Ribs", "Ribs", "Ribs", "Ribs", "Ribs"}},
    {4, 0, {"Cabbage", "Cabbage", "Cabbage", "Cabbage", "Cabbage"}},
    {5, 0, {"Shrimp", "Shrimp", "Shrimp", "Shrimp", "Shrimp"}},
};
struct AddIngredientsEntry gAddIngredientsTable25[4] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {5, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {6, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
};
struct AddIngredientsEntry gAddIngredientsTable23[4] = {
    {3, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {4, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {5, 0, {"Mustard", "Mustard", "Mustard", "Mustard", "Mustard"}},
    {6, 0, {"Chicken bouillon", "Chicken bouillon", "Chicken bouillon", "Chicken bouillon", "Chicken bouillon"}},
};
struct AddIngredientsEntry gAddIngredientsTable17[4] = {
    {3, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {4, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {5, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {6, 1, {"Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil"}},
};
struct AddIngredientsEntry gAddIngredientsTable24[4] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {5, 0, {"Consomm\xe9", "Consomm\xe9", "Consomm\xe9", "Consomm\xe9", "Consomm\xe9"}},
    {6, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
};
struct AddIngredientsEntry gAddIngredientsTable14[5] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {5, 0, {"Chestnut", "Chestnut", "Chestnut", "Chestnut", "Chestnut"}},
    {6, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
};
struct AddIngredientsEntry gAddIngredientsTable18[6] = {
    {3, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {4, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {5, 0, {"Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise"}},
    {6, 0, {"Cucumber", "Cucumber", "Cucumber", "Cucumber", "Cucumber"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
    {8, 0, {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"}},
};
struct AddIngredientsEntry gAddIngredientsTable12[6] = {
    {3, 0, {"Egg", "Egg", "Egg", "Egg", "Egg"}},
    {4, 0, {"Butter", "Butter", "Butter", "Butter", "Butter"}},
    {5, 1, {"Water", "Water", "Water", "Water", "Water"}},
    {6, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
    {8, 0, {"Spotted shrimp", "Spotted shrimp", "Spotted shrimp", "Spotted shrimp", "Spotted shrimp"}},
};
struct AddIngredientsEntry gAddIngredientsTable22[6] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
    {5, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {6, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {7, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {8, 0, {"Potato starch", "Potato starch", "Potato starch", "Potato starch", "Potato starch"}},
};
struct AddIngredientsEntry gAddIngredientsTable15[7] = {
    {3, 1, {"Egg white", "Egg white", "Egg white", "Egg white", "Egg white"}},
    {4, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {5, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {6, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {7, 0, {"Cornstarch", "Cornstarch", "Cornstarch", "Cornstarch", "Cornstarch"}},
    {8, 0, {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"}},
    {9, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
};
struct AddIngredientsEntry gAddIngredientsTable13[10] = {
    {3, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
    {4, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {5, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {6, 1, {"Water", "Water", "Water", "Water", "Water"}},
    {7, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {8, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {9, 0, {"Potato starch", "Potato starch", "Potato starch", "Potato starch", "Potato starch"}},
    {10, 0, {"Shiitake ", "Shiitake ", "Shiitake ", "Shiitake ", "Shiitake "}},
    {11, 0, {"Green peas", "Green peas", "Green peas", "Green peas", "Green peas"}},
    {12, 0, {"Crab", "Crab", "Crab", "Crab", "Crab"}},
};
struct AddIngredientsEntry gAddIngredientsTable11[13] = {
    {3, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
    {4, 0, {"Egg", "Egg", "Egg", "Egg", "Egg"}},
    {5, 0, {"Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs"}},
    {6, 1, {"Milk", "Milk", "Milk", "Milk", "Milk"}},
    {7, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {8, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {9, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {10, 0, {"Shrimp", "Shrimp", "Shrimp", "Shrimp", "Shrimp"}},
    {11, 0, {"Green onion", "Green onion", "Green onion", "Green onion", "Green onion"}},
    {12, 1, {"Oil", "Oil", "Oil", "Oil", "Oil"}},
    {13, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {14, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {15, 1, {"Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil"}},
};
struct AddIngredientsEntry gAddIngredientsTable10[14] = {
    {3, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
    {4, 0, {"Egg", "Egg", "Egg", "Egg", "Egg"}},
    {5, 0, {"Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs", "Bread crumbs"}},
    {6, 1, {"Milk", "Milk", "Milk", "Milk", "Milk"}},
    {7, 0, {"", 0, 0, 0, 0}},
    {8, 0, {"Dark-brown miso", "Dark-brown miso", "Dark-brown miso", "Dark-brown miso", "Dark-brown miso"}},
    {9, 0, {"Cabbage", "Cabbage", "Cabbage", "Cabbage", "Cabbage"}},
    {10, 0, {"Garlic", "Garlic", "Garlic", "Garlic", "Garlic"}},
    {11, 0, {"Green onion", "Green onion", "Green onion", "Green onion", "Green onion"}},
    {12, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {13, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {14, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {15, 1, {"Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil"}},
    {16, 0, {"Potato starch", "Potato starch", "Potato starch", "Potato starch", "Potato starch"}},
};
struct AddIngredientsEntry *gAddIngredientsTables[16] = {
    gAddIngredientsTable10, gAddIngredientsTable11, gAddIngredientsTable12, gAddIngredientsTable13,
    gAddIngredientsTable14, gAddIngredientsTable15, gAddIngredientsTable16, gAddIngredientsTable17,
    gAddIngredientsTable18, gAddIngredientsTable19, gAddIngredientsTable20, gAddIngredientsTable21,
    gAddIngredientsTable22, gAddIngredientsTable23, gAddIngredientsTable24, gAddIngredientsTable25,
};

struct AddIngredientsRecipe gAddIngredientsRecipes[48] = {
    {0xe, {2, 1, 0, -1, -1, -1, -1, -1}},     {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0xd, {0, 1, 2, -1, -1, -1, -1, -1}},
    {0xa, {0, 1, 2, 3, -1, -1, -1, -1}},      {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xa, {0, 1, 2, 5, -1, -1, -1, -1}},      {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xa, {6, 7, 0xa, 0xb, 0xc, -1, -1, -1}}, {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0xf, {2, 3, 4, 1, 0, -1, -1, -1}},       {0x16, {1, 5, 0, 2, 4, -1, -1, -1}},
    {0x10, {0, 1, -1, -1, -1, -1, -1, -1}},   {0x16, {1, 2, 3, 0, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0x11, {1, 0, 2, 3, -1, -1, -1, -1}},     {0x19, {1, 2, -1, -1, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0x19, {3, 0, 1, 2, -1, -1, -1, -1}},
    {0x12, {0, 1, -1, -1, -1, -1, -1, -1}},   {0x13, {0, 1, -1, -1, -1, -1, -1, -1}},
    {0xa, {8, 1, 2, 9, 0xa, 0xb, 0xc, 0xd}},  {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0xb, {1, 2, 3, 9, 0xa, 0xb, -1, -1}},    {0x12, {0, 1, 2, 3, 4, -1, -1, -1}},
    {0x13, {2, 1, 0, -1, -1, -1, -1, -1}},    {0xb, {0, 8, 0xa, 0xc, 6, -1, -1, -1}},
    {0x18, {3, 2, 0, 1, -1, -1, -1, -1}},     {0xc, {1, 2, -1, -1, -1, -1, -1, -1}},
    {0xd, {7, 8, 9, -1, -1, -1, -1, -1}},     {0xb, {4, 8, 0xa, 5, 6, -1, -1, -1}},
    {0xc, {3, 4, 5, 2, -1, -1, -1, -1}},      {0xf, {5, 2, 1, 0, -1, -1, -1, -1}},
    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},   {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0x14, {0, 1, -1, -1, -1, -1, -1, -1}},   {0xc, {0, 2, -1, -1, -1, -1, -1, -1}},
    {0x15, {0, 1, 2, -1, -1, -1, -1, -1}},    {-1, {-1, -1, -1, -1, -1, -1, -1, -1}},
    {0x17, {0, 1, 2, 3, -1, -1, -1, -1}},     {0xe, {4, 3, 1, 0, -1, -1, -1, -1}},
    {0x16, {2, 1, 0, -1, -1, -1, -1, -1}},    {0x12, {5, 0, 1, -1, -1, -1, -1, -1}}};
u8 gAddIngredientsSpNcbrFormat[12] = "%02d.NCBR";
u8 gAddIngredientsSpNcerFormat[12] = "%02d.NCER";
u8 gAddIngredientsSpNanrFormat[12] = "%02d.NANR";
u8 gAddIngredientsSpNclrFormat[12] = "%02d.NCLR";
u8 gAddIngredientsUpNcgrFormat[12] = "%02d.NCGR";
u8 gAddIngredientsUpNcerFormat[12] = "%02d.NCER";
u8 gAddIngredientsUpNclrFormat[12] = "%02d.NCLR";

void EndSleep(void) {
    NNSi_SndCaptureEndSleep();
}

void AddIngredientsInit(void) {
    struct Unk02008cf8B *task = GetCurrentTask();
    struct CookingState *scene = GetCooking();
    s32 recipe = scene->mUnk_14;
    s32 stageRecipes[5] = {37, 29, 10, 28, 26};

    gAddIngredientsNextScene = NULL;
    if (scene->mCookMode == 4) {
        scene->mStage.mStageCount = 5;
        recipe = stageRecipes[scene->mStage.mStageIndex];
    } else {
        if (recipe >= 0x30) {
            recipe = 0;
        }
        if (gAddIngredientsRecipes[recipe].mFileNumber == -1) {
            recipe = 0;
        }
    }
    gAddIngredientsRecipe = &gAddIngredientsRecipes[recipe];
    gAddIngredientsTable = gAddIngredientsTables[gAddIngredientsRecipes[recipe].mFileNumber - 0xa];
    gAddIngredientsCount = 0;
    AddIngredientsLoadScreen();
    AddIngredientsLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(AddIngredientsStart, 0x10);
    task->mUnk_00 = AddIngredientsUpdate;
    task->mUnk_14 = AddIngredientsExit;
    SetDisplaysOn(1);
}

void AddIngredientsUpdate(void) {
    struct Unk0202f834Z *task;
    void (*next)();

    task = GetCurrentTask();
    next = gAddIngredientsNextScene;
    if (next != NULL) {
        task->mNextSceneFunc = next;
        task->mUpdateCallback = FadeOutToNextScene;
        gAddIngredientsNextScene = NULL;
    }
}

void AddIngredientsExit(void) {
    ReleaseCaption();
    DeleteAllTexts();
    FreeAllPictures();
    AddIngredientsRelease();
}

s32 AddIngredientsLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void AddIngredientsLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG006_sp10.NCBR", "data/yama/sp/MG006_sp10.NCER", "data/yama/sp/MG006_sp10.NANR",
          "data/yama/sp/MG006_sp10.NCLR"}},
        {{2, "data/yama/obj/MG006_up10.NCGR", 0, "data/yama/obj/MG006_up10.NCER", 0, "data/yama/obj/MG006_up10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", 0, "data/com/obj/MG_b_ksp00.NCLR"}}};

    OS_SPrintf((char *) &names[1].mSource.mNcbrName[0x15], (char *) gAddIngredientsSpNcbrFormat,
               gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[1].mSource.mCellsName[0x15], (char *) gAddIngredientsSpNcerFormat,
               gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[1].mSource.mCellAnimsName[0x15], (char *) gAddIngredientsSpNanrFormat,
               gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[1].mSource.mPaletteName[0x15], (char *) gAddIngredientsSpNclrFormat,
               gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[2].mSource.mCharsName[0x16], (char *) gAddIngredientsUpNcgrFormat,
               gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[2].mSource.mCellsName[0x16], (char *) gAddIngredientsUpNcerFormat,
               gAddIngredientsRecipe->mFileNumber);
    OS_SPrintf((char *) &names[2].mSource.mPaletteName[0x16], (char *) gAddIngredientsUpNclrFormat,
               gAddIngredientsRecipe->mFileNumber);
    LoadPictureFiles(&names[0], &gAddIngredientsBKsp01Files);
    LoadPictureFiles(&names[1], gAddIngredientsSp10Files);
    LoadPictureFiles(&names[2], gAddIngredientsUp10Files);
    LoadPictureFiles(&names[3], gAddIngredientsBKsp00Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, gAddIngredientsFontFiles);
    LoadFontFiles(FONT_SCREEN_MAIN, gAddIngredientsMainFontFiles);
}
