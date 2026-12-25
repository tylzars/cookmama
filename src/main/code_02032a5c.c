#include "main/code_02032a5c.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_0203285c.h"
#include "main/code_02033f08.h"
#include "main/code_020335b0.h"
#include "main/code_02036f34.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

u8 *data_020b26d4[5][36][5] = {
    {
        {(u8 *) "Miso", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Kelp", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "Seaweed", (u8 *) "Tofu", (u8 *) "Miso", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "Whole tomato", (u8 *) "Wine", (u8 *) "Bay leaf", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Ketchup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "Vinegar", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomm\351", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Potatoes", (u8 *) "Carrot", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Pasta", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soba", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "Bay leaf", (u8 *) "", 0},
        {(u8 *) "Kelp", (u8 *) "Bonito flakes", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Udon", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "Udon", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "Macaroni", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "Bean pods", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Wonton", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "Chicken stock", 0},
        {(u8 *) "Curry roux", (u8 *) "Bay leaf", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Curry roux", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomm\351", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Potatoes", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
    {
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "NONE", (u8 *) "NONE", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Chicken", (u8 *) "NONE", (u8 *) "Wine", (u8 *) "NONE", 0},
        {(u8 *) "Chicken", (u8 *) "Onion", (u8 *) "Carrot", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Cooking alcohol", 0},
        {(u8 *) "Catsup", (u8 *) "Sugar", (u8 *) "Soy sauce", (u8 *) "NONE", 0},
        {(u8 *) "Cabbage", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Consomme", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Salt", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "Tomato puree", (u8 *) "Oyster sauce", (u8 *) "NONE", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Green onion", (u8 *) "Soy sauce", (u8 *) "Salt", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Milk", (u8 *) "Salt", (u8 *) "Pepper", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking sake", (u8 *) "Potato starch", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "Soy sauce", (u8 *) "Salt", (u8 *) "NONE", 0},
        {(u8 *) "NONE", (u8 *) "NONE", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
        {(u8 *) "Tomato puree", (u8 *) "Wine", (u8 *) "Consomme", (u8 *) "", 0},
        {(u8 *) "Soy sauce", (u8 *) "Sugar", (u8 *) "Cooking alcohol", (u8 *) "Cooking sake", 0},
        {(u8 *) "NONE", (u8 *) "", (u8 *) "", (u8 *) "", 0},
    },
};

s16 data_020b1dd0[8] = {0xb, 0xc, 0xd, 0x14, 0x15, 0x10, 0x10, 0x10};

void func_02032a5c(void) {
    struct Unk02033c40Z *v1;
    s32 v21;
    s32 v19;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk020d3328 *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk021139dc *v13;
    s32 v14;
    struct Unk02032a5cY *v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v47;
    s32 v39;
    s32 v50;
    s32 v51;
    s32 v53;
    struct Unk0210bc6c *v54;
    s32 v55;
    struct Unk0203270cZ *v56;
    struct Unk0210bc6c *v57;
    s32 v58;
    s32 v59;
    s32 v60;
    struct Unk0210bc6c *v61;
    s32 v62;
    struct Unk0210bc6c *v63;
    struct Unk0210b878B *v64;
    s32 v67;
    s32 v69;

    v1 = func_0202f368();
    func_0206e770();
    func_0206e764();
    v2 = 0;
    v3 = 0;
    v4 = 0;
    v5 = v1->mUnk_32;
    v6 = data_0210b87c->mUnk_04 != 2 ? 0 : 0x10;
    v7 = func_020197fc();
    if ((v1->mUnk_24 & 8) == 0) {
        v1->mUnk_36 = 0;
        v1->mUnk_24 = 8;
    }
    if (func_02034438(data_0210b8ac, &v1->mUnk_32, v5, 0x2e, 0x36, 0x37) == 1) {
        if (v5 == 0) {
            func_0202ebc4(0x2c);
        } else if (v5 == 1) {
            func_0202ebc4(0x2d);
        } else {
            func_0202ebc4(0x2e);
        }
        v8 = v1->mUnk_32;
        if (v8 == 0) {
            func_0202ec14(0x2c);
        } else if (v8 == 1) {
            func_0202ec14(0x2d);
        } else {
            func_0202ec14(0x2e);
        }
    }
    if ((v1->mUnk_24 & 0x100) == 0) {
        func_0203285c();
    } else {
        v9 = 0;
        if ((s16) v1->mUnk_3e * 3 > 0) {
            do {
                v11 = v9 + 0x3f;
                v12 = v9 / 3 + data_0210b87c->mUnk_06;
                if (func_0202bdf4(data_0210b8ac[v11]) != 0) {
                    v13 = func_0206eab8();
                    v13->mUnk_00 = v13->mUnk_04 * v13->mUnk_00 + v13->mUnk_08;
                    func_0202bfe4(data_0210b8ac[v11],
                                  v12 * 3 + 0xb + (u16) ((u32) ((v13->mUnk_00 >> 0x10) * 3) >> 0x10));
                }
                v9++;
            } while (v9 < (s16) v1->mUnk_3e * 3);
        }
        if (func_0202bdf4(data_0210b8ac[0x38]) != 0) {
            v1->mUnk_24 &= 0xfeff;
        }
    }
    if (func_0206e53c() > 0xa) {
        v1->mUnk_24 |= 0x200;
    }
    if ((v1->mUnk_24 & 0x2000) != 0 && v1->mUnk_48[v1->mUnk_42] == func_0206d7c8()) {
        v1->mUnk_24 |= 0x1000;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v14 = v1->mUnk_36;
    if (v14 < v1->mUnk_38) {
        v15 = data_0210b880;
        if (v1->mUnk_28 >= v15[(s16) v14].mUnk_02 / data_0210b878->mUnk_00) {
            data_0210b8ac[v1->mUnk_36 + 2] =
                func_0202b024(4, data_0210bb30, data_020b1dd0[v15[(s16) v14].mUnk_00], -1, 0);
            func_0202b014(data_0210b8ac[v1->mUnk_36 + 2], 0xfa, 0xb4, 1);
            data_0210b8ac[v1->mUnk_36 + 0x16] = func_0202b024(4, data_0210bb30, 9, -1, 1);
            func_0202b014(data_0210b8ac[v1->mUnk_36 + 0x16], 0xfa, 0xb4, 1);
            v16 = v1->mUnk_36;
            data_0210b8ac[v16 + 0x16]->mUnk_0c = data_0210b880[(s16) v16].mUnk_04;
            v17 = func_020323fc(data_0210b880[(s16) v1->mUnk_36].mUnk_00);
            if (v17 != 0) {
                v18 = func_0206d878(v17);
                v1->mUnk_48[v1->mUnk_40] = v18;
                func_0206d8ac(v18, data_0210ba60, 0xdc, (s16) ((v18 << 5) + 0x14), v1->mUnk_40 + 7);
                v1->mUnk_40 = v1->mUnk_40 + 1;
            }
            v1->mUnk_36 = v1->mUnk_36 + 1;
            v1->mUnk_28 = 0;
        }
    }
    v19 = func_020340d0(v1->mUnk_3c, v1->mUnk_28);
    for (v21 = 0; v21 < v19; v21++) {
        for (v39 = v1->mUnk_3a; v39 < v1->mUnk_36; v39++) {
            v47 = (u32) (data_0210b8ac[v39 + 0x16]->mUnk_0c << 8) >> 0x10;
            data_0210b8ac[v39 + 2]->mUnk_06--;
            data_0210b8ac[v39 + 0x16]->mUnk_06--;
            if (data_0210b8ac[v39 + 0x16]->mUnk_06 - v47 - 2 == 0x28) {
                func_0202c03c(data_0210b8ac[v39 + 0x16], 0xa);
                if (func_020323fc(data_0210b880[v39].mUnk_00) == 1) {
                    v1->mUnk_24 |= 0x2000;
                    func_0206d76c(v1->mUnk_48[v1->mUnk_42]);
                }
            }
            if (data_0210b880[v39].mUnk_00 == 4) {
                v10 = (v1->mUnk_24 & 0x800) != 0 ? 0 : 3;
                for (v51 = 0; v51 <= 1; v51++) {
                    if (data_0210b8ac[v39 + 0x16]->mUnk_06 == 0x8c - v51 * 0x32) {
                        if (v1->mUnk_44 < v51 + 1) {
                            func_0202c03c(data_0210b8ac[0x4e], v10 + 1 + v51);
                            v1->mUnk_44 = v51 + 1;
                        } else {
                            v1->mUnk_46 = v51 + 1;
                        }
                    }
                }
            }
            if (data_0210b884[v39] == 0) {
                v53 = data_0210b8ac[v39 + 0x16]->mUnk_06;
                if (v53 - v47 - 2 <= 0x28 && v47 + v53 >= 0x28) {
                    switch (data_0210b880[v39].mUnk_00) {
                        case 2:
                            if (v1->mUnk_32 == 0) {
                                v2 = 1;
                            }
                            v1->mUnk_34 = 0;
                            break;
                        case 1:
                            if (v1->mUnk_32 == 1) {
                                v2 = 1;
                            }
                            v1->mUnk_34 = 1;
                            break;
                        case 0:
                            if (v1->mUnk_32 == 2) {
                                v2 = 1;
                            }
                            v1->mUnk_34 = 2;
                            break;
                        case 4:
                            if ((v1->mUnk_24 & 0x200) != 0) {
                                v2 = 1;
                                v1->mUnk_44 = v1->mUnk_46;
                                v1->mUnk_46 = 0;
                                v50 = (v1->mUnk_24 & 0x800) != 0 ? 0 : 3;
                                func_0202c03c(data_0210b8ac[0x4e], v50 + v1->mUnk_44);
                            }
                            break;
                        case 3:
                            if ((v1->mUnk_24 & 0x100) != 0) {
                                v2 = 1;
                            }
                            break;
                        case 5:
                        case 6:
                        case 7:
                            if ((v1->mUnk_24 & 0x1000) != 0) {
                                v54 = func_0202b024(1, data_0210ba60, v1->mUnk_42 + 0xb, -1, 0);
                                data_0210b8ac[0x51] = v54;
                                func_0202b014(v54, 0x81, 0, 4);
                                v55 = data_0210b880[v39].mUnk_00;
                                v56 = (struct Unk0203270cZ *) (v55 == 5 ? func_0202f564((s32(*)()) func_0203270c, 0x15)
                                                               : v55 == 7
                                                                   ? func_0202f564((s32(*)()) func_02032598, 0x15)
                                                                   : func_0202f564((s32(*)()) func_020326c0, 0x15));
                                v56->mUnk_24 = &v1->mUnk_24;
                                v56->mUnk_34 = &v1->mUnk_3e;
                                v2 = 1;
                                func_02034384(data_020b26d4[func_0202f6d0()][data_0210b874][v1->mUnk_42]);
                                v1->mUnk_42 = v1->mUnk_42 + 1;
                            }
                            break;
                    }
                    if (v2 == 1) {
                        data_0210b884[v39] = 1;
                        func_0202bfe4(data_0210b8ac[0], 1);
                        func_0202ec14(8);
                    }
                    if ((u32) (u16) data_0210b880[v39].mUnk_00 <= 2) {
                        v3 = 1;
                    }
                }
            }
            v57 = data_0210b8ac[v39 + 0x16];
            if (v47 + v57->mUnk_06 == 0x28) {
                func_0202c03c(v57, 9);
                v58 = v1->mUnk_24;
                if ((v58 & 0x2000) != 0) {
                    v1->mUnk_24 = v58 & 0xdfff;
                }
            }
            if (data_0210b884[v39] == 0 && v47 + data_0210b8ac[v39 + 0x16]->mUnk_06 < 0x28) {
                v4 = 1;
                data_0210b884[v39] = 0x80;
                v1->mUnk_24 |= 0x80;
                func_0202bfe4(data_0210b8ac[0], 2);
                func_0202ec14(0xa);
                v59 = data_0210b880[v39].mUnk_00;
                if (v59 == 4 || func_020323fc(v59) == 1 || v7->mUnk_16 == 4) {
                    data_0210b878->mUnk_04 = 1;
                    func_0203773c(2);
                    if (data_0210b880[v39].mUnk_00 == 4) {
                        func_0202ec14(0x2f);
                        v60 = (v1->mUnk_24 & 0x800) != 0 ? 0 : 2;
                        v61 = func_0202b024(1, data_0210ba60, -1, v60 + 7, 0);
                        v62 = v6 + 0x3f;
                        data_0210b8ac[0x4f] = v61;
                        func_0202b014(v61, 0x81, (s16) (s32) v62, 0x27);
                        v63 = func_0202b024(1, data_0210ba60, -1, v60 + 8, 0);
                        data_0210b8ac[0x50] = v63;
                        func_0202b014(v63, 0x81, (s16) v62, 1);
                    }
                    func_02032464();
                    v1->mUnk_00 = (s32(*)()) func_02032430;
                    return;
                }
            }
            if (v47 + data_0210b8ac[v39 + 0x16]->mUnk_06 <= -0x50) {
                func_0202b1a0((struct Unk0206dd7c **) &data_0210b8ac[v39 + 2]);
                func_0202b1a0((struct Unk0206dd7c **) &data_0210b8ac[v39 + 0x16]);
                v1->mUnk_3a = v1->mUnk_3a + 1;
                if (v1->mUnk_3a >= v1->mUnk_38) {
                    if ((v1->mUnk_24 & 0x80) == 0) {
                        v64 = data_0210b878;
                        if (v64->mUnk_01 - 1 <= v64->mUnk_00) {
                            v64->mUnk_04 = 2;
                        }
                        v60 = 0;
                    } else {
                        data_0210b878->mUnk_04 = 1;
                        v60 = 1;
                    }
                    func_0203773c(v60);
                    v1->mUnk_00 = (s32(*)()) func_02032430;
                    func_02032464();
                    return;
                }
            }
        }
        v67 = v1->mUnk_24;
        if ((v67 & 0x200) != 0) {
            v1->mUnk_24 = v67 & 0xfdff;
        }
    }
    if (v19 <= 0) {
        return;
    }
    if (v3 == 0 && v1->mUnk_34 != v1->mUnk_32) {
        v1->mUnk_24 |= 0x80;
        if (data_0210b8ac[0x52]->mUnk_06 == -0x32 && v4 == 0) {
            func_0202ebc4(0xa);
            func_0202ec14(0xa);
        }
        data_0210b8ac[0x52]->mUnk_06 = 0xb4;
        if (v7->mUnk_16 == 4) {
            data_0210b878->mUnk_04 = 1;
            func_0203773c(2);
            v1->mUnk_00 = (s32(*)()) func_02032430;
            return;
        }
    } else {
        data_0210b8ac[0x52]->mUnk_06 = -0x32;
    }
    v69 = v1->mUnk_24;
    if ((v69 & 0x1000) != 0) {
        v1->mUnk_24 = v69 & 0xefff;
    }
}
