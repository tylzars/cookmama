    .text
    .extern micWork
    .arm

// Waits while the first word of micWork is 1.
    .global MicWaitBusy
    .type MicWaitBusy, @function
MicWaitBusy:
    // ip = the word's address
    ldr ip, func_0200ac58_word
func_0200ac58_loop:
    // read it again as long as it is 1
    ldr r0, [ip]
    cmp r0, #1
    beq func_0200ac58_loop
    // the word changed: return
    bx lr
func_0200ac58_word:
    // the word watched
    .word micWork
    .size MicWaitBusy, . - MicWaitBusy
