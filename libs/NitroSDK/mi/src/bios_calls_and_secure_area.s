    .text
// The bytes between the calls below are the filler of the secure area, read from the extracted ROM.
    .incbin "extract/usa/arm9/arm9.bin", 0x0, 0x6c
    .thumb

// Run-length decompression from memory r0 to r1 through the BIOS, written 8 bits at a time.
    .global RLUnCompReadNormalWrite8bit
    .type RLUnCompReadNormalWrite8bit, @function
RLUnCompReadNormalWrite8bit:
    // BIOS call 0x14; the arguments are already in the registers it reads
    swi 20
    // return to the caller
    bx lr
    .size RLUnCompReadNormalWrite8bit, . - RLUnCompReadNormalWrite8bit
    .incbin "extract/usa/arm9/arm9.bin", 0x70, 0x5a

// Resets through the BIOS; does not return.
    .global SoftReset
    .type SoftReset, @function
SoftReset:
    // BIOS call 0x00; the arguments are already in the registers it reads
    swi 0
    // return to the caller
    bx lr
    .size SoftReset, . - SoftReset
    .incbin "extract/usa/arm9/arm9.bin", 0xce, 0x7e

// Signed division r0 / r1 through the BIOS, returning the remainder.
    .global Mod
    .type Mod, @function
Mod:
    // BIOS call 0x09; the arguments are already in the registers it reads
    swi 9
    // return the remainder, which the call leaves in r1
    add r0, r1, #0
    // return to the caller
    bx lr
    .size Mod, . - Mod
    .incbin "extract/usa/arm9/arm9.bin", 0x152, 0x5e

// Halts the CPU in the BIOS until an interrupt arrives.
    .global Halt
    .type Halt, @function
Halt:
    // BIOS call 0x06; the arguments are already in the registers it reads
    swi 6
    // return to the caller
    bx lr
    .size Halt, . - Halt
    .incbin "extract/usa/arm9/arm9.bin", 0x1b4, 0x66

// Waits in the BIOS until the next VBlank interrupt.
    .global VBlankIntrWait
    .type VBlankIntrWait, @function
VBlankIntrWait:
    // r2 = 0 for the BIOS call
    mov r2, #0
    // BIOS call 0x05; the arguments are already in the registers it reads
    swi 5
    // return to the caller
    bx lr
    .size VBlankIntrWait, . - VBlankIntrWait
    .incbin "extract/usa/arm9/arm9.bin", 0x220, 0x70

// Signed division r0 / r1 through the BIOS: quotient in r0, remainder in r1.
    .global Div
    .type Div, @function
Div:
    // BIOS call 0x09; the arguments are already in the registers it reads
    swi 9
    // return to the caller
    bx lr
    .size Div, . - Div
    .incbin "extract/usa/arm9/arm9.bin", 0x294, 0x60

// Run-length decompression through the BIOS with the input read by callbacks, written 16 bits at a time.
    .global RLUnCompReadByCallbackWrite16bit
    .type RLUnCompReadByCallbackWrite16bit, @function
RLUnCompReadByCallbackWrite16bit:
    // BIOS call 0x15; the arguments are already in the registers it reads
    swi 21
    // return to the caller
    bx lr
    .size RLUnCompReadByCallbackWrite16bit, . - RLUnCompReadByCallbackWrite16bit
    .incbin "extract/usa/arm9/arm9.bin", 0x2f8, 0x62

// Waits in the BIOS for the interrupts flagged in r1; r0 nonzero discards flags already set.
    .global IntrWait
    .type IntrWait, @function
IntrWait:
    // BIOS call 0x04; the arguments are already in the registers it reads
    swi 4
    // return to the caller
    bx lr
    .size IntrWait, . - IntrWait
    .incbin "extract/usa/arm9/arm9.bin", 0x35e, 0x74

// Asks the BIOS whether it runs on debugger hardware; nonzero in r0 if so.
    .global IsDebugger
    .type IsDebugger, @function
IsDebugger:
    // BIOS call 0x0f; the arguments are already in the registers it reads
    swi 15
    // return to the caller
    bx lr
    .size IsDebugger, . - IsDebugger
    .incbin "extract/usa/arm9/arm9.bin", 0x3d6, 0x60

// Integer square root of r0 through the BIOS.
    .global Sqrt
    .type Sqrt, @function
Sqrt:
    // BIOS call 0x0d; the arguments are already in the registers it reads
    swi 13
    // return to the caller
    bx lr
    .size Sqrt, . - Sqrt
    .incbin "extract/usa/arm9/arm9.bin", 0x43a, 0x5c

// Busy-waits in the BIOS for r0 loop iterations.
    .global WaitByLoop
    .type WaitByLoop, @function
WaitByLoop:
    // BIOS call 0x03; the arguments are already in the registers it reads
    swi 3
    // return to the caller
    bx lr
    .size WaitByLoop, . - WaitByLoop
    .incbin "extract/usa/arm9/arm9.bin", 0x49a, 0x6a

// Huffman decompression through the BIOS with the input read by callbacks.
    .global HuffUnCompReadByCallback
    .type HuffUnCompReadByCallback, @function
HuffUnCompReadByCallback:
    // BIOS call 0x13; the arguments are already in the registers it reads
    swi 19
    // return to the caller
    bx lr
    .size HuffUnCompReadByCallback, . - HuffUnCompReadByCallback
    .incbin "extract/usa/arm9/arm9.bin", 0x508, 0x7a

// Unpacks bit fields from r0 to r1 through the BIOS, with the parameters at r2.
    .global BitUnPack
    .type BitUnPack, @function
BitUnPack:
    // BIOS call 0x10; the arguments are already in the registers it reads
    swi 16
    // return to the caller
    bx lr
    .size BitUnPack, . - BitUnPack
    .incbin "extract/usa/arm9/arm9.bin", 0x586, 0x56

// LZ77 decompression from memory r0 to r1 through the BIOS, written 8 bits at a time.
    .global LZ77UnCompReadNormalWrite8bit
    .type LZ77UnCompReadNormalWrite8bit, @function
LZ77UnCompReadNormalWrite8bit:
    // BIOS call 0x11; the arguments are already in the registers it reads
    swi 17
    // return to the caller
    bx lr
    .size LZ77UnCompReadNormalWrite8bit, . - LZ77UnCompReadNormalWrite8bit
    .incbin "extract/usa/arm9/arm9.bin", 0x5e0, 0x64

// Copies or fills from r0 to r1 through the BIOS, with count and mode in r2.
    .global CpuSet
    .type CpuSet, @function
CpuSet:
    // BIOS call 0x0b; the arguments are already in the registers it reads
    swi 11
    // return to the caller
    bx lr
    .size CpuSet, . - CpuSet
    .incbin "extract/usa/arm9/arm9.bin", 0x648, 0x5a

// Copies or fills 32-byte blocks from r0 to r1 through the BIOS, with count and mode in r2.
    .global CpuFastSet
    .type CpuFastSet, @function
CpuFastSet:
    // BIOS call 0x0c; the arguments are already in the registers it reads
    swi 12
    // return to the caller
    bx lr
    .size CpuFastSet, . - CpuFastSet
    .incbin "extract/usa/arm9/arm9.bin", 0x6a6, 0x5c

// CRC-16 through the BIOS: r0 initial value, r1 data, r2 length in bytes.
    .global GetCRC16
    .type GetCRC16, @function
GetCRC16:
    // BIOS call 0x0e; the arguments are already in the registers it reads
    swi 14
    // return to the caller
    bx lr
    .size GetCRC16, . - GetCRC16
    .incbin "extract/usa/arm9/arm9.bin", 0x706, 0x86

// LZ77 decompression through the BIOS with the input read by callbacks, written 16 bits at a time.
    .global LZ77UnCompReadByCallbackWrite16bit
    .type LZ77UnCompReadByCallbackWrite16bit, @function
LZ77UnCompReadByCallbackWrite16bit:
    // BIOS call 0x12; the arguments are already in the registers it reads
    swi 18
    // return to the caller
    bx lr
    .size LZ77UnCompReadByCallbackWrite16bit, . - LZ77UnCompReadByCallbackWrite16bit
    .incbin "extract/usa/arm9/arm9.bin", 0x790, 0x70
