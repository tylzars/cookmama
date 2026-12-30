#include "multiboot_volatile_beacon_send.h"
#include "multiboot_game_info_add_and_update.h"
#include "halfword_copy_clear_and_dma_transfers.h"

void MB_UpdateGameInfoMember(GameInfoEntry *entry, const void *records, u32 recordMask, u16 value) {
    s32 recordIndex;
    u8 count;

    count = 1;
    MIi_CpuCopy16(records, entry->mMember, 0x14a);
    for (recordIndex = 0; recordIndex < 15; recordIndex++) {
        if (recordMask & (2 << recordIndex)) {
            count++;
        }
    }
    entry->mNowPlayerNum = count;
    entry->mNowPlayerFlag = recordMask | 1;
    entry->mChangePlayerFlag = value;
    entry->mSeqNoVolat++;
}

s32 mystrlen(const u16 *string) {
    s32 length;

    length = 0;
    while (*string++ != 0) {
        length++;
    }
    return length;
}

void MB_AddGameInfo(GameInfoEntry *newEntry) {
    GameInfoEntry *lastEntry;

    lastEntry = mbss.mFirst;
    if (lastEntry == NULL) {
        mbss.mFirst = newEntry;
    } else {
        while (lastEntry->mNext != NULL) {
            lastEntry = lastEntry->mNext;
        }
        lastEntry->mNext = newEntry;
    }
    newEntry->mNext = NULL;
}
