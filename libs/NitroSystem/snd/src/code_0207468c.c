#include "code_0207468c.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_02009990.h"
#include "code_020730bc.h"
#include "code_020740f4.h"
#include "code_02074470.h"
#include "main/code_0202ec14.h"

void NNS_SndArcInit(struct Unk02100c04 *arc, u8 *filePath, struct NNSSndHeap *heap, s32 symbolLoadFlag) {
    arc->mUnk_8c = 0;
    arc->mUnk_84 = 0;
    arc->mUnk_88 = 0;
    if (FS_ConvertPathToFileID(&arc->mUnk_7c, (const char *) filePath) == 0) {
        return;
    }
    FS_InitFile(&arc->mUnk_34);
    if (FS_OpenFileFast(&arc->mUnk_34, arc->mUnk_7c) == 0) {
        return;
    }
    arc->mUnk_30 = 1;
    if (NNS_SndArcSetup(arc, heap, symbolLoadFlag) != 0) {
        sCurrent = arc;
    }
}
