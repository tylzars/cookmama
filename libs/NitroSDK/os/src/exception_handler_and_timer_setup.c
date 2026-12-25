#include "exception_handler_and_timer_setup.h"
#include "console_type_detection.h"

void OSi_ExceptionHandler(void);
u32 OSi_UserExceptionHandler;
u32 OSi_DebuggerHandler;
u32 OSi_UserExceptionHandlerArg;
u8 OSi_ExContext[0x80];

void OS_InitException(void) {
    u32 handler = *(u32 *) 0x027ffd9c;
    u8 *block = (u8 *) 0x027e3000;

    if (handler >= 0x2600000 && handler < 0x2800000) {
        OSi_DebuggerHandler = handler;
    } else {
        OSi_DebuggerHandler = 0;
    }
    if (OSi_DebuggerHandler == 0 || (OS_GetConsoleType() & 0x40000000) == 0) {
        *(u32 *) 0x027ffd9c = (u32) OSi_ExceptionHandler;
        *(u32 *) (block + 0xfdc) = (u32) OSi_ExceptionHandler;
    }
    OSi_UserExceptionHandler = 0;
}
