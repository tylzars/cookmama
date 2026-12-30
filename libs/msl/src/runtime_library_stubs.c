#include "runtime_library_stubs.h"

s32 NopAlwaysZeroUncalled(void) {
    return 0;
}

s32 NopMsl(s32 value) {
    return value;
}
