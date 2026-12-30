#include "sound_command_queue.h"

AlarmCallbackInfo sCallbackTable[8];

// Clears the handler, argument and id of each of the 8 alarm table entries.
void SND_AlarmInit(void) {
    s32 alarmNo;

    for (alarmNo = 0; alarmNo < 8; alarmNo++) {
        sCallbackTable[alarmNo].mFunc = NULL;
        sCallbackTable[alarmNo].mArg = NULL;
        sCallbackTable[alarmNo].mId = 0;
    }
}

// Raises the id byte of alarm table entry alarmNo and returns it.
u32 SNDi_IncAlarmId(u32 alarmNo) {
    AlarmCallbackInfo *info;
    u32 id;

    info = &sCallbackTable[alarmNo];
    id = info->mId + 1;
    info->mId = id;
    return id;
}

// Calls the handler of the alarm in the low byte of alarmNo when the id byte in the next byte is still the entry's id.
void SNDi_CallAlarmHandler(int alarmNo) {
    AlarmCallbackInfo *info;

    info = &sCallbackTable[alarmNo & 0xff];
    if (((alarmNo >> 8) & 0xff) != info->mId) {
        return;
    }
    if (info->mFunc == NULL) {
        return;
    }
    info->mFunc(info->mArg);
}
