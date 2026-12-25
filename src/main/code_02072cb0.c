#include "main/code_02072cb0.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "code_02073e2c.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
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

struct Unk02071e7c data_020c183c[2] = {
    {3, 0, {"Flour", "Flour", "Flour", "Flour", "Flour"}},
    {4, 1, {"Hot water", "Hot water", "Hot water", "Hot water", "Hot water"}},
};
struct Unk02071e7c data_020c1874[2] = {
    {3, 0, {"Boiled egg", "Boiled egg", "Boiled egg", "Boiled egg", "Boiled egg"}},
    {4, 0, {"Pickle", "Pickle", "Pickle", "Pickle", "Pickle"}},
};
struct Unk02071e7c data_020c18ec[3] = {
    {3, 1, {"Hot water", "Hot water", "Hot water", "Hot water", "Hot water"}},
    {4, 0, {"Dry yeast", "Dry yeast", "Dry yeast", "Dry yeast", "Dry yeast"}},
    {5, 1, {"Olive oil", "Olive oil", "Olive oil", "Olive oil", "Olive oil"}},
};
struct Unk02071e7c data_020c1940[3] = {
    {3, 0, {"Ribs", "Ribs", "Ribs", "Ribs", "Ribs"}},
    {4, 0, {"Cabbage", "Cabbage", "Cabbage", "Cabbage", "Cabbage"}},
    {5, 0, {"Shrimp", "Shrimp", "Shrimp", "Shrimp", "Shrimp"}},
};
struct Unk02071e7c data_020c1994[4] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {5, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {6, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
};
struct Unk02071e7c data_020c1a04[4] = {
    {3, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {4, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {5, 0, {"Mustard", "Mustard", "Mustard", "Mustard", "Mustard"}},
    {6, 0, {"Chicken bouillon", "Chicken bouillon", "Chicken bouillon", "Chicken bouillon", "Chicken bouillon"}},
};
struct Unk02071e7c data_020c1a74[4] = {
    {3, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {4, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {5, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {6, 1, {"Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil", "Sesame oil"}},
};
struct Unk02071e7c data_020c1ae4[4] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {5, 0, {"Consomm\xe9", "Consomm\xe9", "Consomm\xe9", "Consomm\xe9", "Consomm\xe9"}},
    {6, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
};
struct Unk02071e7c data_020c1b54[5] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 1, {"Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake", "Cooking sake"}},
    {5, 0, {"Chestnut", "Chestnut", "Chestnut", "Chestnut", "Chestnut"}},
    {6, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
};
struct Unk02071e7c data_020c1be0[6] = {
    {3, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {4, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {5, 0, {"Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise"}},
    {6, 0, {"Cucumber", "Cucumber", "Cucumber", "Cucumber", "Cucumber"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
    {8, 0, {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"}},
};
struct Unk02071e7c data_020c1c88[6] = {
    {3, 0, {"Egg", "Egg", "Egg", "Egg", "Egg"}},
    {4, 0, {"Butter", "Butter", "Butter", "Butter", "Butter"}},
    {5, 1, {"Water", "Water", "Water", "Water", "Water"}},
    {6, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
    {7, 0, {"Carrot", "Carrot", "Carrot", "Carrot", "Carrot"}},
    {8, 0, {"Spotted shrimp", "Spotted shrimp", "Spotted shrimp", "Spotted shrimp", "Spotted shrimp"}},
};
struct Unk02071e7c data_020c1d30[6] = {
    {3, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {4, 0, {"Sugar", "Sugar", "Sugar", "Sugar", "Sugar"}},
    {5, 2, {"Salt", "Salt", "Salt", "Salt", "Salt"}},
    {6, 3, {"Pepper", "Pepper", "Pepper", "Pepper", "Pepper"}},
    {7, 1, {"Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol", "Cooking alcohol"}},
    {8, 0, {"Potato starch", "Potato starch", "Potato starch", "Potato starch", "Potato starch"}},
};
struct Unk02071e7c data_020c1dd8[7] = {
    {3, 1, {"Egg white", "Egg white", "Egg white", "Egg white", "Egg white"}},
    {4, 1, {"Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce", "Soy sauce"}},
    {5, 0, {"Ginger", "Ginger", "Ginger", "Ginger", "Ginger"}},
    {6, 0, {"Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot", "Bamboo shoot"}},
    {7, 0, {"Cornstarch", "Cornstarch", "Cornstarch", "Cornstarch", "Cornstarch"}},
    {8, 0, {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"}},
    {9, 0, {"Onion", "Onion", "Onion", "Onion", "Onion"}},
};
struct Unk02071e7c data_020c1e9c[10] = {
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
struct Unk02071e7c data_020c20f4[13] = {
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
struct Unk02071e7c data_020c2260[14] = {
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
struct Unk02071e7c *data_020c18ac[16] = {
    data_020c2260, data_020c20f4, data_020c1c88, data_020c1e9c, data_020c1b54, data_020c1dd8,
    data_020c1874, data_020c1a74, data_020c1be0, data_020c18ec, data_020c183c, data_020c1940,
    data_020c1d30, data_020c1a04, data_020c1ae4, data_020c1994,
};

struct Unk020722b8S data_020c23e8[48] = {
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
u8 data_020c2aa8[12] = "%02d.NCBR";
u8 data_020c2ab4[12] = "%02d.NCER";
u8 data_020c2ac0[12] = "%02d.NANR";
u8 data_020c2acc[12] = "%02d.NCLR";
u8 data_020c2ad8[12] = "%02d.NCGR";
u8 data_020c2ae4[12] = "%02d.NCER";
u8 data_020c2af0[12] = "%02d.NCLR";

void func_02073068(void) {
    NNSi_SndCaptureEndSleep();
}

void func_02072f10(void) {
    struct Unk02008cf8B *v1 = GetCurrentTask();
    struct Unk020d3328 *v2 = func_020197fc();
    s32 v3 = v2->mUnk_14;
    s32 v4[5] = {37, 29, 10, 28, 26};

    data_02113de0 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
        v3 = v4[v2->mUnk_30.mUnk_00];
    } else {
        if (v3 >= 0x30) {
            v3 = 0;
        }
        if (data_020c23e8[v3].mUnk_00 == -1) {
            v3 = 0;
        }
    }
    data_02113de8 = &data_020c23e8[v3];
    data_02113de4 = data_020c18ac[data_020c23e8[v3].mUnk_00 - 0xa];
    data_02113ddc = 0;
    func_02072e2c();
    func_02072cb0();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_02072ac8, 0x10);
    v1->mUnk_00 = func_02072ed4;
    v1->mUnk_14 = func_02072eb4;
    SetDisplaysOn(1);
}

void func_02072ed4(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02113de0;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02113de0 = 0;
    }
}

void func_02072eb4(void) {
    ReleaseCaption();
    DeleteAllTexts();
    FreeAllPictures();
    func_02072c7c();
}

s32 func_02072e2c(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02072cb0(void) {
    struct PictureFileNames v1[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG006_sp10.NCBR", "data/yama/sp/MG006_sp10.NCER", "data/yama/sp/MG006_sp10.NANR",
          "data/yama/sp/MG006_sp10.NCLR"}},
        {{2, "data/yama/obj/MG006_up10.NCGR", 0, "data/yama/obj/MG006_up10.NCER", 0, "data/yama/obj/MG006_up10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", 0, "data/com/obj/MG_b_ksp00.NCLR"}}};

    OS_SPrintf((char *) &v1[1].mSource.mNcbrName[0x15], (char *) data_020c2aa8, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[1].mSource.mCellsName[0x15], (char *) data_020c2ab4, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[1].mSource.mCellAnimsName[0x15], (char *) data_020c2ac0, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[1].mSource.mPaletteName[0x15], (char *) data_020c2acc, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[2].mSource.mCharsName[0x16], (char *) data_020c2ad8, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[2].mSource.mCellsName[0x16], (char *) data_020c2ae4, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1[2].mSource.mPaletteName[0x16], (char *) data_020c2af0, data_02113de8->mUnk_00);
    LoadPictureFiles(&v1[0], &data_02113dec);
    LoadPictureFiles(&v1[1], data_02113e54);
    LoadPictureFiles(&v1[2], data_02113ebc);
    LoadPictureFiles(&v1[3], data_02113f24);
    func_020383bc(0);
    func_0206ea34(2, data_02113f8c);
    func_0206ea34(1, data_02113ff4);
}
