    .text
    .arm

// Fills r2 bytes at r1 with the word r0, a word at a time.
    .global func_020069d8
    .type func_020069d8, @function
func_020069d8:
    // ip = end address
    add ip, r1, r2
func_020069d8_loop:
    // below the end: store the word, step 4 bytes, go round
    cmp r1, ip
    stmltia r1!, {r0}
    blt func_020069d8_loop
    // the end is reached: return
    bx lr
    .size func_020069d8, . - func_020069d8
