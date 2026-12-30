#include "terminate_by_endless_halt.h"
#include "card_enabled_check.h"
#include "card_common_init_and_resource_lock.h"
#include "types.h"

void CARD_CheckEnabled(void) {
    if (CARD_IsEnabled() != 0) {
        return;
    }
    OS_Terminate();
}
