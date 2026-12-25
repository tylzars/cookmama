#include "code_0200c754.h"

extern CARDiCommon gAccessState;

CARDResult CARD_GetResultCode(void) {
    return (CARDResult) gAccessState.mCmd->mResult;
}
