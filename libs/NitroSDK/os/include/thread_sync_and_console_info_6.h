#pragma once

#include "types.h"
#include "wireless_init_and_command_send.h"

BOOL OS_JamMessage(OSMessageQueue *queue, OSMessage message, s32 flags);
BOOL OS_ReceiveMessage(OSMessageQueue *queue, OSMessage *message, s32 flags);
BOOL OS_SendMessage(OSMessageQueue *queue, OSMessage message, s32 flags);
void OS_InitMessageQueue(OSMessageQueue *queue, OSMessage *messages, s32 count);
