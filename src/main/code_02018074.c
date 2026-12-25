#include "main/code_02018074.h"

extern u16 *gMultiBootMaskPointers[6];

u16 GetMultiBootChildMask(u32 index) {
    return *gMultiBootMaskPointers[index];
}
