#include "child_id_validity_check.h"

u32 IsChildAidValid(u32 a) {
    if (a >= 1 && a <= 15) {
        return 1;
    }
    return 0;
}
