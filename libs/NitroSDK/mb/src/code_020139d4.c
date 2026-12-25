#include "code_020139d4.h"
#include "code_020129bc.h"

void MBi_ChildPortCallback(struct Unk020139d4 *portMessage) {
    if (portMessage->mUnk_02 != 0) {
        return;
    }
    switch (portMessage->mUnk_04) {
        case 7:
            break;
        case 9:
            break;
        case 21:
            p_mbi_param->mCallback(9, portMessage);
            break;
        case 25:
            break;
        case 26:
            break;
    }
}
