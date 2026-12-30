#include "card_result_code.h"

extern CARDiCommon gAccessState;

CARDResult CARD_GetResultCode(void) {
    return (CARDResult) gAccessState.mCmd->mResult;
}
