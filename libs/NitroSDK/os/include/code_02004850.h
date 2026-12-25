#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

void OS_SetThreadDestructor(OSThread *thread, void (*dtor)(void *));
