#include "code_02004850.h"

void func_02004850(OSThread *a0, void (*a1)(void *)) {
    a0->mDestructor = a1;
}
