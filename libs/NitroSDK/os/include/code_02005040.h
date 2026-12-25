#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue);
OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread);
OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue);
