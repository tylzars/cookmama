#include "card_result_code.h"
#include "card_enable_and_async_wait.h"

CARDResult CARD_GetResultCode(void) {
    return (CARDResult) gAccessState.mCmd->mResult;
}
