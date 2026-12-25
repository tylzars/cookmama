#include "code_02012ed8.h"
#include "code_02004b18.h"
#include "code_020066a0.h"
#include "code_020084c8.h"
#include "code_0200e5a0.h"
#include "code_0201297c.h"
#include "code_020130c0.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "multiboot_communication.h"

extern MB_CommPWork *mbc;
extern MBiParam *p_mbi_param;
extern u16 data_020c6130;

u16 *data_02084ec4 = (u16 *) L"multiboot";

s32 MB_Init(u32 buffer, MBUserInfo *user, u32 ggid, u32 tgid, u32 dmaNo) {
    MBiParam *v6;
    MB_CommPWork *v7;
    u32 v8;
    s32 i;
    u16 *v9;
    u16 *v10;

    if (mbc != 0 && mbc->mIsMbInitialized != 0) {
        return 2;
    }
    v6 = (MBiParam *) (buffer + 31 & ~31);
    v7 = (MB_CommPWork *) ((u32) v6 + 0x1e1f & ~31);
    if (tgid == 0x10000) {
        tgid = WM_GetNextTgid();
    }
    v8 = OS_DisableInterrupts();
    data_020c6130 = dmaNo;
    p_mbi_param = v6;
    mbc = v7;
    func_020069d8(0, v6, 0x1e00);
    MIi_CpuClear16(0, v7, 0x1340);
    v10 = v6->mUname;
    for (i = 0; i < user->mNameLength; i++) {
        *(v10++) = user->mName[i];
    }

    v9 = v6->mGname;
    for (i = 0; i < 16; i++) {
        if (*data_02084ec4 == 0) {
            break;
        }
        *(v9++) = *(data_02084ec4++);
    }

    MI_CpuCopy8(user, &v7->mUser, 22);
    if (user->mNameLength < 10) {
        v7->mUser.mName[user->mNameLength] = 0;
    }
    v6->mSendDataSize = 0x100;
    v6->mReceiveDataSize = 8;
    v6->mSendBufferSize = 0;
    v6->mReceiveBufferSize = 0;
    v6->mContSend = 1;
    v6->mReceiveBuffer = v7->mRecvBuffer;
    v6->mEntryFlag = 0;
    v6->mMultiBootFlag = 0;
    v6->mCsFlag = 1;
    v6->mKsFlag = 0;
    v6->mGgid = ggid;
    v6->mTgid = tgid;
    v6->mBeaconPeriod = MBi_GetBeaconPeriodDispersion() + 200;
    v6->mMaxChildren = 15;
    v6->mDataQueued = 0;
    v6->mMbIsStarted = 0;
    v7->mIsMbInitialized = 1;
    v7->mStartMpBusy = 0;
    OS_RestoreInterrupts(v8);
    return 0;
}
