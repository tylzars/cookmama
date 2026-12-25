#include "main/code_02033f08.h"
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
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02032a5c.h"
#include "main/code_020335b0.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

#define CAPTION_SHOWING 1
#define CAPTION_CLOSED 2
struct StewRecipe gStewRecipes[36] = {
    {12, 11, 0, 0, 0, 4, 4, 0, {"\177]", "W\207F\206", 0, 0, 0}},
    {4, 12, 0, 0, 0, 1, 0, 0, {"S\223v", 0, 0, 0, 0}},
    {7, 13, 2, 0, 0, 1, 1, 0, {"", 0, 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {12, 10, 0, 0, 0, 2, 2, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {14, 37, 0, 1, 0, 2, 0, 0, {"", "\357\253\341", "hFu", "\177]", 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {11, 14, 0, 0, 0, 1, 0, 0, {"h\212\313\257", "\333\374\353\310\336\310", "\357\244\363", "\355\374\352\250", 0}},
    {17, 15, 0, 0, 0, 3, 0, 0, {"h\212\313\257", "\277\336\315\256", "\313\363\270\363", 0, 0}},
    {11, 16, 0, 0, 16, 4, 4, 0, {"W\207F\206", "UhF", "\177\212\223", "UQ", 0}},
    {12, 17, 2, 0, 0, 1, 1, 0, {"\261\301\343\303\327", "UhF", "W\207F\206", "Y", 0}},
    {10, 18, 0, 0, 0, 1, 0, 0, {"\255\343\331\304", "WJ", 0, 0, 0}},
    {5, 19, 2, 0, 0, 1, 1, 0, {"\263\363\275\341", 0, 0, 0, 0}},
    {12, 20, 0, 0, 0, 2, 0, 0, {"\270\343\254\244\342", "k\223X\223", 0, 0, 0}},
    {8, 21, 0, 0, 0, 1, 0, 0, {"\321\271\277", "WJ", 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {1, 10, 0, 0, 0, 2, 2, 0, {"\353\374", 0, 0, 0, 0}},
    {9, 22, 0, 0, 0, 1, 0, 0, {"]p", 0, 0, 0, 0}},
    {7, 23, 2, 0, 5, 1, 1, 0, {"", 0, 0, 0, 0}},
    {11, 23, 2, 0, 0, 1, 1, 0, {"W\207F\206", "UhF", "UQ", "\177\212\223", 0}},
    {9,
     24,
     1,
     0,
     8,
     3,
     3,
     0,
     {"\310\336\310\324\345\374\354", "\252\244\271\277\374\275\374\271", "\355\374\352\250", 0, 0}},
    {5, 25, 0, 0, 0, 1, 0, 0, {"S\223v", "KdJvW", 0, 0, 0}},
    {11, 26, 0, 0, 0, 2, 0, 0, {"Fi\223", "\315\256", "W\207F\206", "WJ", 0}},
    {1, 26, 0, 0, 0, 1, 0, 0, {"Fi\223", 0, 0, 0, 0}},
    {15, 27, 1, 0, 8, 0, 0, 0, {"N\205Fk\205F", "WJ", "SW\207F", 0, 0}},
    {8, 28, 0, 0, 0, 1, 0, 0, {"\336\253\355\313", 0, 0, 0, 0}},
    {13, 29, 1, 0, 8, 0, 0, 0, {"W\207F\206", "UhF", "\177\212\223", "K_O\212S", 0}},
    {8, 30, 0, 0, 16, 5, 4, 0, {"\255\314\265\344", 0, 0, 0, 0}},
    {12, 31, 0, 0, 0, 1, 0, 0, {"\357\363\277\363", "W\207F\206", "WJ", "h\212L\211\271\374\327n\202h", 0}},
    {13, 32, 0, 0, 0, 3, 3, 0, {"\253\354\374\353\374", "\355\374\352\250", 0, 0, 0}},
    {9, 33, 0, 0, 0, 3, 3, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {10, 34, 0, 0, 0, 2, 2, 0, {"\253\354\374\353\374", 0, 0, 0, 0}},
    {14, 35, 0, 0, 0, 3, 3, 0, {"\310\336\310\324\345\374\354", "\357\244\363", "\263\363\275\341", 0, 0}},
    {9, 36, 0, 0, 0, 1, 1, 0, {"W\207F\206", "UhF", "UQ", "\177\212\223", 0}},
    {7, 20, 0, 0, 0, 1, 0, 0, {"\270\343\254\244\342", 0, 0, 0, 0}},
};

struct StewNote gStewNotes[36][20] = {
    {
        {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800}, {2, 200, 0x2000}, {3, 200, 0x1000},
        {1, 200, 0x1000}, {4, 200, 0x1000}, {0, 0, 0},       {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {4, 200, 0x800},  {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000},
        {1, 200, 0x1000}, {3, 200, 0x1000}, {0, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {1, 200, 0x1000}, {7, 200, 0x1000}, {0, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000},
        {3, 200, 0x1000}, {0, 200, 0x2000}, {7, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x800},  {5, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {6, 200, 0x1000}, {6, 200, 0x1000}, {0, 200, 0x1000}, {3, 200, 0x1000},
        {2, 200, 0x2000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000}, {4, 200, 0x1000},
        {2, 200, 0x1000}, {7, 200, 0x1000}, {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {2, 200, 0x2000}, {7, 200, 0x1000}, {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {3, 200, 0x1000}, {2, 200, 0x2000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {5, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {2, 200, 0x2000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {5, 200, 0x1000}, {0, 200, 0x2000},
        {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {6, 200, 0x800},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000},
        {6, 200, 0x1000}, {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {5, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800},  {3, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {7, 200, 0x1000}, {0, 200, 0x1000}, {4, 200, 0x1000},
        {4, 200, 0x800},  {3, 200, 0x1000}, {1, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {2, 200, 0x2000},
        {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {1, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {3, 200, 0x1000}, {1, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {0, 200, 0x2000}, {6, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {0, 200, 0x2000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {6, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {7, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {7, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x1000}, {5, 200, 0x1000}, {6, 200, 0x800},  {3, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x2000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {2, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800}, {2, 200, 0x2000},
        {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
    },
    {
        {2, 200, 0x2000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {6, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {7, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {3, 200, 0x1000},
        {1, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000}, {3, 200, 0x1000}, {5, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {4, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {1, 200, 0x1000},
        {3, 200, 0x1000}, {6, 200, 0x1000}, {0, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000},
        {4, 200, 0x800},  {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000},
        {0, 200, 0x2000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {2, 200, 0x2000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {4, 200, 0x800},  {2, 200, 0x2000}, {3, 200, 0x1000}, {5, 200, 0x1000},
        {3, 200, 0x1000}, {0, 200, 0x2000}, {4, 200, 0x1000}, {3, 200, 0x1000}, {1, 200, 0x1000},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {4, 200, 0x1000}, {3, 200, 0x1000}, {2, 200, 0x2000}, {5, 200, 0x1000}, {3, 200, 0x1000},
        {0, 200, 0x2000}, {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {3, 200, 0x1000},
        {4, 200, 0x1000}, {4, 200, 0x800},  {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {3, 200, 0x1000}, {5, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {1, 200, 0x1000},
        {6, 200, 0x1000}, {3, 200, 0x1000}, {6, 200, 0x1000}, {2, 200, 0x1000}, {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},
    },
    {
        {7, 200, 0x1000}, {3, 200, 0x1000}, {4, 200, 0x1000}, {4, 200, 0x800}, {3, 200, 0x1000},
        {2, 200, 0x2000}, {3, 200, 0x1000}, {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},        {0, 0, 0},       {0, 0, 0},
    },
};
struct CaptionTask *gCaptionTask;
struct Picture *gCaptionPicture;
s32 gCaptionText;

void AdvancePanFryDropOnPan(void) {
    struct Unk0203270cZ *work;
    struct Picture *drop;
    s32 *flags;
    struct Picture *landed;

    work = GetCurrentTask();
    drop = gPanFryPictures.mPanDropPicture;
    drop->mY = drop->mY + 5;
    if (gPanFryPictures.mPanDropPicture->mY < gPanFryPictures.mPanPicture->mY) {
        return;
    }
    flags = work->mFlags;
    *flags = *flags | PANFRY_FLAG_HAS_PAN_DROP;
    work->mRemoveRequested = 1;
    if ((*work->mFlags & PANFRY_FLAG_HAS_PAN_DROP) != 0) {
        landed = gPanFryPictures.mPanDropPicture;
        landed->mY = landed->mY - 5;
    }
}

void AdvancePanFrySpread(void) {
    struct Unk020346a0Z *work;
    struct Picture *drop;
    struct Picture *landed;
    struct Picture *hidden;
    s32 *flags;
    struct Picture *wider;
    struct Picture *taller;
    struct Picture *drifting;
    s32 y;
    struct Picture *grown;
    struct Picture *full;

    work = GetCurrentTask();
    if (work->mLandedFrames == 0) {
        drop = gPanFryPictures.mAddedPicture;
        drop->mY = drop->mY + 5;
        landed = gPanFryPictures.mAddedPicture;
        if (landed->mY < gPanFryPictures.mPanPicture->mY - 0xb) {
            return;
        }
        SetPictureCell(landed, 5);
        gPanFryPictures.mAddedPicture->mY = gPanFryPictures.mPanPicture->mY - 0xb;
        gPanFryPictures.mAddedPicture->mPriority = 0xf;
        gPanFryPictures.mAddedPicture->mScaleY = 0;
        hidden = gPanFryPictures.mAddedPicture;
        hidden->mScaleX = hidden->mScaleY;
        flags = work->mFlags;
        *flags = *flags | PANFRY_FLAG_HAS_ADDED;
        work->mLandedFrames = 1;
        return;
    }
    wider = gPanFryPictures.mAddedPicture;
    wider->mScaleX = wider->mScaleX + 0xc8;
    taller = gPanFryPictures.mAddedPicture;
    taller->mScaleY = taller->mScaleY + 0xc8;
    drifting = gPanFryPictures.mAddedPicture;
    y = drifting->mY;
    if (y > 0x46) {
        drifting->mY = y - 1;
    }
    grown = gPanFryPictures.mAddedPicture;
    if (grown->mScaleX < 0x1000) {
        return;
    }
    grown->mScaleY = 0x1000;
    full = gPanFryPictures.mAddedPicture;
    full->mScaleX = full->mScaleY;
    work->mRemoveRequested = 1;
}

void AdvancePanFryAddFood(void) {
    struct Unk0203270cZ *work;
    s32 *flags;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gPanFryPictures.mAddedPicture) == 0) {
        return;
    }
    PlaySoundEffect(0x29);
    FreePictureAndClearPointer(&gPanFryPictures.mAddedPicture);
    gPanFryPictures.mFoodPicture->mX = 0x81;
    gPanFryPictures.mUnk_04->mX = 0x81;
    PlaySoundEffect(0x26);
    flags = work->mFlags;
    *flags = *flags | PANFRY_FLAG_HAS_FOOD;
    work->mRemoveRequested = 1;
}

void AdvancePanFryDropOnFood(void) {
    struct Unk02031a8cZ *work;
    struct Picture *drop;
    s32 floorY;
    struct Picture *landed;

    work = GetCurrentTask();
    drop = gPanFryPictures.mFoodDropPicture;
    drop->mY = drop->mY + 4;
    floorY = gPanFryPictures.mFoodPicture->mY - 0xa;
    landed = gPanFryPictures.mFoodDropPicture;
    if (landed->mY < floorY) {
        return;
    }
    landed->mY = floorY;
    SetPictureAnim(gPanFryPictures.mFoodDropPicture, 0);
    work->mRemoveRequested = 1;
}

void AdvancePanFryFadeDrop(void) {
    struct Unk020346a0Z *work;
    s32 frames;
    struct Picture *drop;
    struct Picture *landed;
    s32 *flags;
    struct Picture *fading;
    s32 alpha;
    struct Picture *showing;

    work = GetCurrentTask();
    frames = work->mLandedFrames;
    if (frames == 0) {
        drop = gPanFryPictures.mAddedPicture;
        drop->mY = drop->mY + 5;
        landed = gPanFryPictures.mAddedPicture;
        if (landed->mY < 0x3c) {
            return;
        }
        landed->mY = gPanFryPictures.mPanPicture->mY;
        SetPictureAnim(gPanFryPictures.mAddedPicture, 0);
        gPanFryPictures.mAddedPicture->mAlpha = 0;
        PlaySoundEffect(0x29);
        flags = work->mFlags;
        *flags = *flags | PANFRY_FLAG_HAS_ADDED;
        work->mLandedFrames = 1;
        return;
    }
    if (frames < 0x19) {
        showing = gPanFryPictures.mAddedPicture;
        showing->mAlpha = showing->mAlpha + 1;
    } else if (frames >= 0x64) {
        fading = gPanFryPictures.mAddedPicture;
        alpha = fading->mAlpha;
        if (alpha != 0) {
            fading->mAlpha = alpha - 1;
        } else {
            work->mRemoveRequested = 1;
        }
    }
    work->mLandedFrames = work->mLandedFrames + 1;
}

void AdvancePanFrySpreadFood(void) {
    struct Unk020346a0Z *work;
    struct Picture *drop;
    struct Picture *landed;
    struct Picture *hidden;
    struct Picture *wider;
    struct Picture *taller;
    struct Picture *drifting;
    s32 y;
    s32 *flags;

    work = GetCurrentTask();
    if (work->mLandedFrames == 0) {
        drop = gPanFryPictures.mAddedPicture;
        drop->mY = drop->mY + 5;
        landed = gPanFryPictures.mAddedPicture;
        if (landed->mY < 0x3c) {
            return;
        }
        SetPictureCell(landed, 5);
        gPanFryPictures.mAddedPicture->mPriority = 5;
        gPanFryPictures.mAddedPicture->mScaleY = 0;
        hidden = gPanFryPictures.mAddedPicture;
        hidden->mScaleX = hidden->mScaleY;
        work->mLandedFrames = 1;
        return;
    }
    wider = gPanFryPictures.mAddedPicture;
    wider->mScaleX = wider->mScaleX + 0xc8;
    taller = gPanFryPictures.mAddedPicture;
    taller->mScaleY = taller->mScaleY + 0xc8;
    drifting = gPanFryPictures.mAddedPicture;
    y = drifting->mY;
    if (y > 0x46) {
        drifting->mY = y - 1;
    }
    if (gPanFryPictures.mAddedPicture->mScaleX < 0x1000) {
        return;
    }
    FreePictureAndClearPointer(&gPanFryPictures.mAddedPicture);
    gPanFryPictures.mFoodPicture->mX = 0x81;
    if (gPanFryRecipeIndex != 8) {
        gPanFryPictures.mUnk_04->mX = 0x81;
    }
    PlaySoundEffect(0x26);
    flags = work->mFlags;
    *flags = *flags | PANFRY_FLAG_HAS_FOOD;
    work->mRemoveRequested = 1;
}

BOOL IsPanFryAddNote(s32 kind) {
    return (u32) (kind - 5) <= 6;
}

BOOL UpdateHeatKnob(struct Picture **pictures, s16 *level, s32 prevLevel, s32 heatFirst, s32 trackIndex,
                    s32 knobIndex) {
    struct TouchState *touch;
    s32 trackX;
    s32 knobX;

    touch = GetTouch();
    if (touch->mTouch == 1) {
        if (pictures[knobIndex]->mX - 0x14 <= touch->mX && touch->mX <= pictures[knobIndex]->mX + 0x14) {
            if (pictures[knobIndex]->mY - 0x14 <= touch->mY && touch->mY <= pictures[knobIndex]->mY + 0x14 &&
                touch->mY >= pictures[knobIndex]->mY - 0xa) {
                pictures[knobIndex]->mX = touch->mX;
                if (pictures[knobIndex]->mX < pictures[trackIndex]->mX - 0x1c) {
                    pictures[knobIndex]->mX = pictures[trackIndex]->mX - 0x1c;
                }
                if (pictures[knobIndex]->mX > pictures[trackIndex]->mX + 0x1c) {
                    pictures[knobIndex]->mX = pictures[trackIndex]->mX + 0x1c;
                }
                trackX = pictures[trackIndex]->mX;
                knobX = pictures[knobIndex]->mX;
                if (knobX < trackX - 0xa) {
                    *level = 2;
                    if (prevLevel != *level) {
                        SetPictureAnim(pictures[heatFirst], 8);
                        SetPictureAnim(pictures[heatFirst + 1], 8);
                        SetPictureAnim(pictures[heatFirst + 2], 0xb);
                        SetPictureAnim(pictures[heatFirst + 3], 0xb);
                        SetPictureAnim(pictures[heatFirst + 4], 8);
                        SetPictureAnim(pictures[heatFirst + 5], 0xb);
                        return TRUE;
                    }
                } else if (knobX < trackX + 0xc) {
                    *level = 1;
                    if (prevLevel != *level) {
                        SetPictureAnim(pictures[heatFirst], 9);
                        SetPictureAnim(pictures[heatFirst + 1], 9);
                        SetPictureAnim(pictures[heatFirst + 2], 0xc);
                        SetPictureAnim(pictures[heatFirst + 3], 0xc);
                        SetPictureAnim(pictures[heatFirst + 4], 9);
                        SetPictureAnim(pictures[heatFirst + 5], 0xc);
                        return TRUE;
                    }
                } else {
                    *level = 0;
                    if (prevLevel != *level) {
                        SetPictureAnim(pictures[heatFirst], 0xa);
                        SetPictureAnim(pictures[heatFirst + 1], 0xa);
                        SetPictureAnim(pictures[heatFirst + 2], 0xd);
                        SetPictureAnim(pictures[heatFirst + 3], 0xd);
                        SetPictureAnim(pictures[heatFirst + 4], 0xa);
                        SetPictureAnim(pictures[heatFirst + 5], 0xd);
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

struct CaptionTask *CreateCaption(void *files, void *fontFiles) {
    struct Picture *picture;
    struct Picture *popup;
    struct CaptionTask *task;
    struct CaptionTask *result;

    picture = CreatePicture(PICTURE_KIND_3D_CELL, files, 7, -1, PICTURE_SCALED);
    gCaptionPicture = picture;
    PlacePicture(picture, 0x80, 0x60, 1);
    gCaptionPicture->mScaleY = 0;
    popup = gCaptionPicture;
    popup->mScaleX = popup->mScaleY;
    gCaptionText = -1;
    task = (struct CaptionTask *) AddTask(AdvanceCaption, 0x15);
    gCaptionTask = task;
    task->mFontFiles = fontFiles;
    result = gCaptionTask;
    result->mStatus = CAPTION_CLOSED;
    return result;
}

void ShowCaption(u8 *text) {
    ShowCaptionAt(text, 0x60);
}

void ShowCaptionAt(u8 *text, s16 y) {
    s32 handle;
    struct Picture *picture;
    struct Picture *popup;

    handle = gCaptionText;
    if (handle != -1) {
        DeleteText(PICTURE_KIND_MAIN, handle);
    }
    picture = gCaptionPicture;
    gCaptionText = -1;
    picture->mScaleY = 0;
    popup = gCaptionPicture;
    popup->mScaleX = popup->mScaleY;
    gCaptionPicture->mY = y;
    gCaptionTask->mShownFrames = 0;
    gCaptionTask->mText = text;
    gCaptionTask->mStatus = CAPTION_SHOWING;
    gCaptionTask->mY = y;
}

void AdvanceCaption(void) {
    struct CaptionTask *task;
    s32 frames;
    s32 scale;
    struct Picture *picture;
    struct CaptionTask *printer;
    struct Picture *closing;

    task = gCaptionTask;
    if (task->mStatus != CAPTION_SHOWING) {
        return;
    }
    task->mShownFrames = task->mShownFrames + 1;
    frames = gCaptionTask->mShownFrames;
    if (frames <= 5) {
        scale = frames << 0xc;
        gCaptionPicture->mScaleY = scale / 5;
        picture = gCaptionPicture;
        picture->mScaleX = picture->mScaleY;
    }
    printer = gCaptionTask;
    if (printer->mShownFrames == 5) {
        gCaptionText =
            CreateText(PICTURE_KIND_MAIN, 0x80, printer->mY, 0, printer->mFontFiles, printer->mText, -1, 0x10, 1);
    }
    if (gCaptionTask->mShownFrames < 0x64) {
        return;
    }
    DeleteText(PICTURE_KIND_MAIN, gCaptionText);
    gCaptionPicture->mScaleY = 0;
    closing = gCaptionPicture;
    closing->mScaleX = closing->mScaleY;
    gCaptionTask->mStatus = CAPTION_CLOSED;
}

void ReleaseCaption(void) {
    s32 handle;

    handle = gCaptionText;
    if (handle != -1) {
        DeleteText(PICTURE_KIND_MAIN, handle);
        gCaptionText = -1;
    }
    FreePictureAndClearPointer((&gCaptionPicture));
}

s32 GetNoteScrollCount(s32 speed, s32 frame) {
    s16 count;
    s32 rest;

    if (speed > 5) {
        speed = 5;
    }
    count = 0;
    if (speed == 2) {
        return 1;
    }
    if (speed == 5) {
        return 2;
    }
    if (speed >= 2) {
        count = 1;
    }
    rest = speed % 3;
    if (rest == 0) {
        if (frame % 3 == 0) {
            count++;
        }
    }
    if (rest == 1) {
        if (frame % 3 != 0) {
            count++;
        }
    }
    return count;
}

void StewInit(void) {
    void *task;
    s32 cooking;
    s32 variant;
    struct RandomState *random;
    s32 index;
    s32 recipeIndex;

    task = GetCurrentTask();
    cooking = (s32) GetCooking();
    *(s32 *) ((u8 *) &gStewStage) = cooking + 0x30;
    if (*(s16 *) ((u8 *) cooking + 0x16) != 4) {
        variant = *(s16 *) ((u8 *) cooking + 0x14);
        if (variant >= 0x24) {
            variant = 0x23;
        }
        *(u16 *) ((u8 *) &gStewRecipeIndex) = variant;
    } else {
        do {
            random = GetRandomState();
            *(s32 *) ((u8 *) random) =
                *(s32 *) ((u8 *) random + 4) * *(s32 *) ((u8 *) random) + *(s32 *) ((u8 *) random + 8);
            *(u16 *) ((u8 *) &gStewRecipeIndex) = (u32) (((u32) * (s32 *) ((u8 *) random) >> 0x10) * 0x24) >> 0x10;
            index = *(s16 *) ((u8 *) &gStewRecipeIndex);
        } while (index == 3 || index == 6 || index == 0xf || index == 0x10 || index == 0x11 || index == 0x13 ||
                 index == 0x18 || index == 0x1c || index == 0x22 ||
                 ((u32) * (u8 *) ((u8 *) *(s32 *) ((u8 *) &gStewStage)) >= 2 &&
                  *(s16 *) ((u8 *) gStewRecipes + (s16) index * 0x24) <= 0xa));
    }
    *(u8 *) ((u8 *) cooking + 0x31) = 3;
    recipeIndex = *(s16 *) ((u8 *) &gStewRecipeIndex);
    gStewNoteList = (struct StewNote *) (recipeIndex * 0x78 + (s32) gStewNotes);
    *(s32 *) ((u8 *) &gStewRecipe) = recipeIndex * 0x24 + (s32) gStewRecipes;
    StewLoadScreen();
    StewLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(StewStart, 0x10);
    *(s32 *) ((u8 *) task) = (s32) UpdateSceneRequest;
    *(s32 *) ((u8 *) task + 0x14) = (s32) StewExit;
    SetDisplaysOn(1);
}
