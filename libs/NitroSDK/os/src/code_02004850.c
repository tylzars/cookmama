#include "code_02004850.h"

void OS_SetThreadDestructor(OSThread *thread, void (*dtor)(void *)) {
    thread->mDestructor = dtor;
}
