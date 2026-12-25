    .text
    .extern rtcWork
    .arm

// Waits while the first word of rtcWork is 1.
    .global func_0200be54
    .type func_0200be54, @function
func_0200be54:
    // ip = the word's address
    ldr ip, func_0200be54_word
func_0200be54_loop:
    // read it again as long as it is 1
    ldr r0, [ip]
    cmp r0, #1
    beq func_0200be54_loop
    // the word changed: return
    bx lr
func_0200be54_word:
    // the word watched
    .word rtcWork
    .size func_0200be54, . - func_0200be54
