#include "main/code_02032a5c.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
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
#include "main/code_0206da04.h"
#include "main/code_0206d580.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

struct StageProgress *gStewStage;
struct StewNote *gStewNoteList;
s16 gStewNoteStates[20];

u8 *gStewIngredientNames[5][36][5] = {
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

s16 gStewNoteCells[8] = {0xb, 0xc, 0xd, 0x14, 0x15, 0x10, 0x10, 0x10};

void StewPlay(void) {
    struct StewWork *work;
    s32 step;
    s32 stepCount;
    s32 isHit;
    s32 sawHeatNote;
    s32 isMissed;
    s32 prevLevel;
    s32 offsetY;
    struct CookingState *cooking;
    s32 level;
    s32 i;
    s32 baseCell;
    s32 slot;
    s32 set;
    struct RandomState *random;
    s32 next;
    struct StewNote *notes;
    s32 index;
    s32 isAdd;
    s32 buttonId;
    s32 halfLength;
    s32 note;
    s32 blownCellBase;
    s32 stage;
    s32 barX;
    struct Picture *addedPicture;
    s32 kind;
    struct Unk0203270cZ *dropWork;
    struct Picture *bar;
    s32 addFlags;
    s32 missedKind;
    s32 cellOrResult;
    struct Picture *firstPicture;
    s32 pictureY;
    struct Picture *secondPicture;
    struct StageProgress *progress;
    s32 blowFlags;
    s32 tapFlags;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    isHit = 0;
    sawHeatNote = 0;
    isMissed = 0;
    prevLevel = work->mHeatLevel;
    offsetY = gStewRecipe->mKind != 2 ? 0 : 0x10;
    cooking = GetCooking();
    if ((work->mFlags & STEW_FLAG_STARTED) == 0) {
        work->mSpawnedCount = 0;
        work->mFlags = STEW_FLAG_STARTED;
    }
    if (UpdateHeatKnob(gStewPictures, &work->mHeatLevel, prevLevel, 0x2e, 0x36, 0x37) == TRUE) {
        if (prevLevel == 0) {
            StopSound(0x2c);
        } else if (prevLevel == 1) {
            StopSound(0x2d);
        } else {
            StopSound(0x2e);
        }
        level = work->mHeatLevel;
        if (level == 0) {
            PlaySoundEffect(0x2c);
        } else if (level == 1) {
            PlaySoundEffect(0x2d);
        } else {
            PlaySoundEffect(0x2e);
        }
    }
    if ((work->mFlags & STEW_FLAG_STIRRING) == 0) {
        StewCheckStir();
    } else {
        i = 0;
        if ((s16) work->mShownSetCount * 3 > 0) {
            do {
                slot = i + 0x3f;
                set = i / 3 + gStewRecipe->mFirstIngredient;
                if (IsPictureAnimFinished(gStewPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    SetPictureAnim(gStewPictures[slot],
                                   set * 3 + 0xb + (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10));
                }
                i++;
            } while (i < (s16) work->mShownSetCount * 3);
        }
        if (IsPictureAnimFinished(gStewPictures[0x38]) != 0) {
            work->mFlags &= 0xfeff;
        }
    }
    if (GetMicSample() > 0xa) {
        work->mFlags |= STEW_FLAG_BLOWN;
    }
    if ((work->mFlags & STEW_FLAG_ADD_DUE) != 0 &&
        work->mButtonIds[work->mIngredientIndex] == GetAndClosePressedButton()) {
        work->mFlags |= STEW_FLAG_ADD_TAPPED;
    }
    work->mNoteFrames = work->mNoteFrames + 1;
    next = work->mSpawnedCount;
    if (next < work->mNoteCount) {
        notes = gStewNoteList;
        if (work->mNoteFrames >= notes[(s16) next].mDelay / gStewStage->mStageIndex) {
            gStewPictures[work->mSpawnedCount + 2] =
                CreatePicture(PICTURE_KIND_SUB, &gStewUp00Files, gStewNoteCells[notes[(s16) next].mKind], -1, 0);
            PlacePicture(gStewPictures[work->mSpawnedCount + 2], 0xfa, 0xb4, 1);
            gStewPictures[work->mSpawnedCount + 0x16] = CreatePicture(PICTURE_KIND_SUB, &gStewUp00Files, 9, -1, PICTURE_SCALED);
            PlacePicture(gStewPictures[work->mSpawnedCount + 0x16], 0xfa, 0xb4, 1);
            index = work->mSpawnedCount;
            gStewPictures[index + 0x16]->mScaleX = gStewNoteList[(s16) index].mLength;
            isAdd = IsStewAddNote(gStewNoteList[(s16) work->mSpawnedCount].mKind);
            if (isAdd != 0) {
                buttonId = FindFreeButtonSlot(isAdd);
                work->mButtonIds[work->mNextButtonIndex] = buttonId;
                ShowDisabledButton(buttonId, &gStewSp10Files, 0xdc, (s16) ((buttonId << 5) + 0x14),
                                   work->mNextButtonIndex + 7);
                work->mNextButtonIndex = work->mNextButtonIndex + 1;
            }
            work->mSpawnedCount = work->mSpawnedCount + 1;
            work->mNoteFrames = 0;
        }
    }
    stepCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
    for (step = 0; step < stepCount; step++) {
        for (note = work->mFirstNoteIndex; note < work->mSpawnedCount; note++) {
            halfLength = (u32) (gStewPictures[note + 0x16]->mScaleX << 8) >> 0x10;
            gStewPictures[note + 2]->mX--;
            gStewPictures[note + 0x16]->mX--;
            if (gStewPictures[note + 0x16]->mX - halfLength - 2 == 0x28) {
                SetPictureCell(gStewPictures[note + 0x16], 0xa);
                if (IsStewAddNote(gStewNoteList[note].mKind) == TRUE) {
                    work->mFlags |= STEW_FLAG_ADD_DUE;
                    EnableButton(work->mButtonIds[work->mIngredientIndex]);
                }
            }
            if (gStewNoteList[note].mKind == 4) {
                baseCell = (work->mFlags & STEW_FLAG_SOUP_CHANGED) != 0 ? 0 : 3;
                for (stage = 0; stage <= 1; stage++) {
                    if (gStewPictures[note + 0x16]->mX == 0x8c - stage * 0x32) {
                        if (work->mBoilStage < stage + 1) {
                            SetPictureCell(gStewPictures[0x4e], baseCell + 1 + stage);
                            work->mBoilStage = stage + 1;
                        } else {
                            work->mNextBoilStage = stage + 1;
                        }
                    }
                }
            }
            if (gStewNoteStates[note] == 0) {
                barX = gStewPictures[note + 0x16]->mX;
                if (barX - halfLength - 2 <= 0x28 && halfLength + barX >= 0x28) {
                    switch (gStewNoteList[note].mKind) {
                        case 2:
                            if (work->mHeatLevel == 0) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = 0;
                            break;
                        case 1:
                            if (work->mHeatLevel == 1) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = 1;
                            break;
                        case 0:
                            if (work->mHeatLevel == 2) {
                                isHit = 1;
                            }
                            work->mTargetHeatLevel = 2;
                            break;
                        case 4:
                            if ((work->mFlags & STEW_FLAG_BLOWN) != 0) {
                                isHit = 1;
                                work->mBoilStage = work->mNextBoilStage;
                                work->mNextBoilStage = 0;
                                blownCellBase = (work->mFlags & STEW_FLAG_SOUP_CHANGED) != 0 ? 0 : 3;
                                SetPictureCell(gStewPictures[0x4e], blownCellBase + work->mBoilStage);
                            }
                            break;
                        case 3:
                            if ((work->mFlags & STEW_FLAG_STIRRING) != 0) {
                                isHit = 1;
                            }
                            break;
                        case 5:
                        case 6:
                        case 7:
                            if ((work->mFlags & STEW_FLAG_ADD_TAPPED) != 0) {
                                addedPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStewSp10Files, work->mIngredientIndex + 0xb, -1, 0);
                                gStewPictures[0x51] = addedPicture;
                                PlacePicture(addedPicture, 0x81, 0, 4);
                                kind = gStewNoteList[note].mKind;
                                dropWork = (struct Unk0203270cZ *) (kind == 5   ? AddTask(AdvanceStewDropSoup, 0x15)
                                                                    : kind == 7 ? AddTask(AdvanceStewDropPieces, 0x15)
                                                                                : AddTask(AdvanceStewDrop, 0x15));
                                dropWork->mFlags = &work->mFlags;
                                dropWork->mShownSetCount = &work->mShownSetCount;
                                isHit = 1;
                                ShowCaption(
                                    gStewIngredientNames[GetLanguage()][gStewRecipeIndex][work->mIngredientIndex]);
                                work->mIngredientIndex = work->mIngredientIndex + 1;
                            }
                            break;
                    }
                    if (isHit == 1) {
                        gStewNoteStates[note] = NOTE_HIT;
                        SetPictureAnim(gStewPictures[0], 1);
                        PlaySoundEffect(8);
                    }
                    if ((u32) (u16) gStewNoteList[note].mKind <= 2) {
                        sawHeatNote = 1;
                    }
                }
            }
            bar = gStewPictures[note + 0x16];
            if (halfLength + bar->mX == 0x28) {
                SetPictureCell(bar, 9);
                addFlags = work->mFlags;
                if ((addFlags & STEW_FLAG_ADD_DUE) != 0) {
                    work->mFlags = addFlags & 0xdfff;
                }
            }
            if (gStewNoteStates[note] == 0 && halfLength + gStewPictures[note + 0x16]->mX < 0x28) {
                isMissed = 1;
                gStewNoteStates[note] = NOTE_MISSED;
                work->mFlags |= STEW_FLAG_MISTAKE;
                SetPictureAnim(gStewPictures[0], 2);
                PlaySoundEffect(0xa);
                missedKind = gStewNoteList[note].mKind;
                if (missedKind == 4 || IsStewAddNote(missedKind) == TRUE || cooking->mCookMode == 4) {
                    gStewStage->mOutcome = 1;
                    RecordStepResultWrapper(2);
                    if (gStewNoteList[note].mKind == 4) {
                        PlaySoundEffect(0x2f);
                        cellOrResult = (work->mFlags & STEW_FLAG_SOUP_CHANGED) != 0 ? 0 : 2;
                        firstPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStewSp10Files, -1, cellOrResult + 7, 0);
                        pictureY = offsetY + 0x3f;
                        gStewPictures[0x4f] = firstPicture;
                        PlacePicture(firstPicture, 0x81, (s16) (s32) pictureY, 0x27);
                        secondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStewSp10Files, -1, cellOrResult + 8, 0);
                        gStewPictures[0x50] = secondPicture;
                        PlacePicture(secondPicture, 0x81, (s16) pictureY, 1);
                    }
                    StewStopHeatSound();
                    work->mUpdateCallback = StewWaitEnd;
                    return;
                }
            }
            if (halfLength + gStewPictures[note + 0x16]->mX <= -0x50) {
                FreePictureAndClearPointer(&gStewPictures[note + 2]);
                FreePictureAndClearPointer(&gStewPictures[note + 0x16]);
                work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                if (work->mFirstNoteIndex >= work->mNoteCount) {
                    if ((work->mFlags & STEW_FLAG_MISTAKE) == 0) {
                        progress = gStewStage;
                        if (progress->mStageCount - 1 <= progress->mStageIndex) {
                            progress->mOutcome = 2;
                        }
                        cellOrResult = 0;
                    } else {
                        gStewStage->mOutcome = 1;
                        cellOrResult = 1;
                    }
                    RecordStepResultWrapper(cellOrResult);
                    work->mUpdateCallback = StewWaitEnd;
                    StewStopHeatSound();
                    return;
                }
            }
        }
        blowFlags = work->mFlags;
        if ((blowFlags & STEW_FLAG_BLOWN) != 0) {
            work->mFlags = blowFlags & 0xfdff;
        }
    }
    if (stepCount <= 0) {
        return;
    }
    if (sawHeatNote == 0 && work->mTargetHeatLevel != work->mHeatLevel) {
        work->mFlags |= STEW_FLAG_MISTAKE;
        if (gStewPictures[0x52]->mX == -0x32 && isMissed == 0) {
            StopSound(0xa);
            PlaySoundEffect(0xa);
        }
        gStewPictures[0x52]->mX = 0xb4;
        if (cooking->mCookMode == 4) {
            gStewStage->mOutcome = 1;
            RecordStepResultWrapper(2);
            work->mUpdateCallback = StewWaitEnd;
            return;
        }
    } else {
        gStewPictures[0x52]->mX = -0x32;
    }
    tapFlags = work->mFlags;
    if ((tapFlags & STEW_FLAG_ADD_TAPPED) != 0) {
        work->mFlags = tapFlags & 0xefff;
    }
}
