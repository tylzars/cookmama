#include "main/code_0201b118.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201aac4.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202d308.h"
#include "main/code_02053080.h"

char data_020a9834[4] = {0x25, 0, 0, 0};

void func_0201b174(void) {
    struct Unk020d3328 *v1;
    struct TextParams *v2;

    v1 = func_020197fc();
    if (v1->mUnk_16 == 3) {
        v2 = SetupTextParams(7);
        func_020537ac(v2->mString, data_020a9834);
        func_020537b8(v2->mString, func_02019684(v1->mUnk_04, v1->mUnk_08));
        CreateTextFromTable(7, data_020d3734);
        return;
    }
    SetupTextParams(4)->mString = v1->mUnk_24->mUnk_04;
    CreateTextFromTable(4, data_020d3734);
}

void func_0201b118(void) {
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    DeleteTextsOfKind(3);
    SetupTextParams(5)->mString = v1->mUnk_28->mUnk_10;
    CreateTextFromTable(5, &data_020d3594);
    SetupTextParams(6)->mString = v1->mUnk_28->mUnk_14;
    CreateTextFromTable(6, &data_020d3594);
}
