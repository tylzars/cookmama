# Compiler

## Result
| Code | Compiler | Flags | Proof |
| --- | --- | --- | --- |
| Game code (`src/`) | 1.2/sp4 | `-O4,p -inline on,noauto` | 1,158 of 1,554 functions against 1,152 with 1.2/sp3; the one function that sp3 alone matched has a plainer spelling that both match. In straight-line code past about 60 instructions the ROM sets a call's arguments in the order only sp4 gives (`CreateRecipeSelectPictures`, `PanFryEggCreatePictures`). 1.2/b56 to sp2p3, 2.0 and the DSi builds match at most 1 of 8 small functions with a frame |
| NitroSDK | 1.2/base | `-O4,p -inline on,noauto` | 196 of 196 functions that tell builds apart (1.2/b56 188, 1.2/sp3 40) |
| NitroSystem | 1.2/base | `-O4,p -inline on,noauto` | 181 of 181 (1.2/b56 162, 1.2/sp3 13) |
| C runtime (`libs/msl/`) | 1.2/sp4 | `-O4,p -inline on,noauto` | `memset` returns with `pop {r4, pc}`, which 1.2/base does not give; the others match with both. The microphone code (`code_0200ac70.c`) is library code: 1.2/base 3 of 3, sp4 1 of 3 |

## Where Each Begins
- Main module: libraries from 0x02000c44 to 0x0201525c, game code from 0x02015344 to 0x02072f10, libraries again from 0x02073074 to
  0x0207c1b8. The ITCM block is library code. The game has no overlays and, but for the BIOS calls, no Thumb code.

## Method
- Library code that other finished decompilations have in source is compiled with every installed build; the build whose functions are
  in this ROM byte for byte, addresses aside, is the one. The flags are found the same way.
- Small functions are written as plain C or C++ and compiled with every installed build and flag set; a function
  matches when its bytes equal the ROM's with only relocated words masked (`tools/probe_compilers.py`).
- A miss that every build shares is a spelling of the probe, not a compiler signal, and is rewritten before counting.
- Game code and each library are identified on their own: they are often built with different compilers.
- 1.2 compilers emit a file's functions in reverse definition order, 2.0 compilers in definition order.
- To settle for each: compiler version and service pack, `-O4,p` or `-O4,s`, inlining, ARM or Thumb, exceptions and
  RTTI, and whether equal strings share one copy (`-str`).

## Not Separated
- Game code: `-O4,s` is ruled out (6 of 9); `-O3,p` and `-inline auto` give
  the same bytes for the nine functions.
- Libraries: 1.2/base, sp2 and sp2p3 give the same bytes for every function compared; base is in use.
- `-str reuse` and `-str noreuse`: no library function tells them apart.
