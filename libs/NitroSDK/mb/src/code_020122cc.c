#include "code_020122cc.h"
#include "code_020066a0.h"

extern Unk020c6090 mbss;

void MB_UpdateGameInfoMember(GameInfoEntry *entry, const void *records, u32 recordMask, u16 value) {
    s32 i;
    u8 e;

    e = 1;
    MIi_CpuCopy16(records, entry->mMember, 0x14a);
    for (i = 0; i < 15; i++) {
        if (recordMask & (2 << i)) {
            e++;
        }
    }
    entry->mNowPlayerNum = e;
    entry->mNowPlayerFlag = recordMask | 1;
    entry->mChangePlayerFlag = value;
    entry->mSeqNoVolat++;
}

s32 mystrlen(const u16 *string) {
    s32 b;

    b = 0;
    while (*string++ != 0) {
        b++;
    }
    return b;
}

void MB_AddGameInfo(GameInfoEntry *a) {
    GameInfoEntry *b;

    b = mbss.mUnk_00;
    if (b == 0) {
        mbss.mUnk_00 = a;
    } else {
        while (b->mNext != 0) {
            b = b->mNext;
        }
        b->mNext = a;
    }
    a->mNext = 0;
}
