    .text
    .extern BuildInfo
    .extern MIi_UncompressBackward
    .extern OS_IrqHandler
    .extern OSi_IrqThreadQueue
    .extern do_autoload
    .extern INITi_CpuClear32
    .extern NitroStartUp
    .extern NopMsl
    .extern __call_static_initializers
    .extern init_cp15
    .extern main
    .arm

// Program entry: interrupts off, CP15, the stacks, memory clears, decompression, autoload, the IRQ handler, then main.
    .global Entry
    .type Entry, @function
Entry:
    // ip = the I/O base; storing it to IME clears bit 0: interrupts off
    mov ip, #67108864
    str ip, [ip, #520]
    // CP15: caches, protection regions and TCMs
    bl init_cp15
    // supervisor mode (0x13): sp near the end of data TCM
    mov r0, #19
    msr cpsr_c, r0
    ldr r0, Entry_dtcm
    add r0, r0, #16320
    mov sp, r0
    // IRQ mode (0x12): sp = the supervisor sp - 0x40 - 4
    mov r0, #18
    msr cpsr_c, r0
    ldr r0, Entry_dtcm
    add r0, r0, #16320
    sub r0, r0, #64
    sub sp, r0, #4
    // r1 = below the bytes kept for the IRQ stack
    ldr r1, Entry_irq_stack_size
    sub r1, r0, r1
    // system mode (0x1f): sp = r1 - 4
    mov r0, #31
    msr cpsr_fsxc, r0
    sub sp, r1, #4
    // fill data TCM (0x4000 bytes) with 0
    mov r0, #0
    ldr r1, Entry_dtcm
    mov r2, #16384
    bl INITi_CpuClear32
    // fill palette RAM (0x400 bytes) with 0
    mov r0, #0
    ldr r1, Entry_palette
    mov r2, #1024
    bl INITi_CpuClear32
    // fill OAM (0x400 bytes) with 0x200 (objects hidden)
    mov r0, #512
    ldr r1, Entry_oam
    mov r2, #1024
    bl INITi_CpuClear32
    // decompress the static module from its compressed end, the word at 0x14 (0: not compressed)
    ldr r1, Entry_module_params
    ldr r0, [r1, #20]
    bl MIi_UncompressBackward
    // copy the autoload blocks to their addresses
    bl do_autoload
    // r1 = bss start, r2 = bss end, r3 = the start again
    ldr r0, Entry_module_params
    ldr r1, [r0, #12]
    ldr r2, [r0, #16]
    mov r3, r1
    mov r0, #0
Entry_clear_bss:
    // zero the bss a word at a time
    cmp r1, r2
    strcc r0, [r1], #4
    bcc Entry_clear_bss
    // from the 32-byte line holding the bss start
    bic r1, r3, #31
Entry_flush_bss_lines:
    // drain the write buffer, invalidate the instruction line, clean and invalidate the data line
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r1, c7, c5, 1
    mcr p15, 0, r1, c7, c14, 1
    // next line until the bss end
    add r1, r1, #32
    cmp r1, r2
    blt Entry_flush_bss_lines
    // the word at Entry_cleared_word = 0
    ldr r1, Entry_cleared_word
    str r0, [r1]
    // the word at data TCM + 0x3ffc = OS_IrqHandler: the IRQ handler address
    ldr r1, Entry_dtcm
    add r1, r1, #16320
    add r1, r1, #60
    ldr r0, Entry_irq_handler
    str r0, [r1]
    // three init calls
    bl NopMsl
    bl NitroStartUp
    bl __call_static_initializers
    // jump to main; a return from main goes to Entry_return_address
    ldr r1, Entry_main
    ldr lr, Entry_return_address
    bx r1
Entry_dtcm:
    // data TCM base: the stacks and the IRQ handler address
    .word OSi_IrqThreadQueue
Entry_irq_stack_size:
    // bytes kept for the IRQ stack
    .word 0x00000400
Entry_palette:
    // palette RAM
    .word 0x05000000
Entry_oam:
    // object attribute memory
    .word 0x07000000
Entry_module_params:
    // the module parameters in BuildInfo
    .word BuildInfo
Entry_cleared_word:
    // a word set to 0 at start
    .word 0x027fff9c
Entry_irq_handler:
    // the IRQ dispatch function
    .word OS_IrqHandler
Entry_main:
    // the address of main
    .word main
Entry_return_address:
    // lr for main
    .word 0xffff0000
    .size Entry, . - Entry
