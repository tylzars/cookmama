    .text
    .extern micWork
    .arm

// Waits while the first word of micWork is 1.
    .global MicWaitBusy
    .type MicWaitBusy, @function
MicWaitBusy:
    // ip = the word's address
    ldr ip, MicWaitBusy_word_address
MicWaitBusy_loop:
    // read it again as long as it is 1
    ldr r0, [ip]
    cmp r0, #1
    beq MicWaitBusy_loop
    // the word changed: return
    bx lr
MicWaitBusy_word_address:
    // the word watched
    .word micWork
    .size MicWaitBusy, . - MicWaitBusy
