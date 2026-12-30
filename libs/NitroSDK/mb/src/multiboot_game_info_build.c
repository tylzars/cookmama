#include "multiboot_game_info_build.h"
#include "halfword_copy_clear_and_dma_transfers.h"

s32 mystrlen(const u16 *string);
u32 MBi_ReadIconInfo(const u8 *path, void *buffer, BOOL isLarge);
void MIi_CpuClearFast(u32 data, void *destp, u32 size);

void MBi_MakeGameInfo(GameInfoEntry *entry, MBGameRegistry *params, void *record) {
    u32 value;
    u32 iconPaletteMissing;

    MIi_CpuClear16(0, entry, 0x4c0);
    entry->mDataAttr = 0;
    value = MBi_ReadIconInfo(params->mIconCharPathp, entry, TRUE) == 0;
    iconPaletteMissing = MBi_ReadIconInfo(params->mIconPalettePathp, entry, FALSE) == 0;
    if (value | iconPaletteMissing) {
        entry->mDataAttr = 1;
        MIi_CpuClearFast(0, entry, 0x220);
    }
    entry->mGgid = params->mGgid;
    if (record != NULL) {
        MIi_CpuCopy16(record, entry->mParent, 22);
    }
    entry->mMaxPlayerNum = params->mMaxPlayerNum;
    MIi_CpuCopy16(params->mGameNamep, entry->mGameName, (u16) (mystrlen(params->mGameNamep) << 1));
    MIi_CpuCopy16(params->mGameIntroductionp, entry->mGameIntroduction, 0xc0);
    entry->mNowPlayerNum = 1;
    entry->mNowPlayerFlag = 1;
    entry->mBroadcastedPlayerFlag = 1;
}
