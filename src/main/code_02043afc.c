#include "main/code_02043afc.h"
#include "code_020084c8.h"
#include "code_020775bc.h"
#include "main/code_0202c648.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020422b4.h"
#include "main/code_02042e20.h"
#include "main/code_0206da04.h"
#include "main/code_0206d580.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"

void RollDoughInit(void) {
    struct Unk02008cf8B *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 3) {
        variant = 2;
    }
    gRollDoughVariant = variant;
    RollDoughLoadScreen();
    RollDoughLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(RollDoughStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = RollDoughExit;
    SetDisplaysOn(1);
}
