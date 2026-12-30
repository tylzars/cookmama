# Cooking Mama decompilation

A matching decompilation of *Cooking Mama* for the Nintendo DS. Built with the original compiler, the source
reproduces the game's code and data byte for byte. The source code was written with AI assistance.

**No game content is included.** The repository holds no ROM, no assets and no disassembly. To build, you need your
own dump of the game; see [INSTALL.md](INSTALL.md).

| Version | Game code | SHA-1 |
| --- | --- | --- |
| USA | `ACCE` | `c0f556a46f3ab77e559e3e9afac146c535c1663c` |

## Progress
The section below is recorded from a build (`python3 tools/configure.py`):
`ninja report && python3 tools/progress.py update`.

### USA
<!-- progress:usa:start -->
![USA: function bytes by module](progress/usa/treemap.svg)

| Measure | Progress |
|---|---|
| Matched code | 100.00% (510,028 / 510,028 bytes) |
| Linked code (complete units) | 100.00% (510,028 bytes) |
| Overall accuracy (fuzzy) | 100.00% |
| Matched functions | 2,550 / 2,550 |
| Matched data | 100.00% (634,912 / 634,912 bytes) |
| Linked data (complete units) | 100.00% (634,912 bytes) |

All code is linked from this repository's source and the ROM matches byte for byte.

_Last updated 2026-12-30. Over time: [graph](progress/usa/progress.svg), [`progress/usa/history.csv`](progress/usa/history.csv)._
<!-- progress:usa:end -->

## Documentation
- [INSTALL.md](INSTALL.md): setting up and building
- [CONTRIBUTING.md](CONTRIBUTING.md): repository layout, naming and workflow
- [docs/compiler.md](docs/compiler.md): how the compiler and flags were identified
- [docs/decompiling.md](docs/decompiling.md): workflow, units, data and placeholders
- [tools/README.md](tools/README.md): what each script in `tools/` does

## License
The code in this repository is under the [MIT License](LICENSE). It covers nothing of the game itself.

Built with [ds-decomp](https://github.com/AetiasHax/ds-decomp), Metrowerks CodeWarrior for DS run through
[wibo](https://github.com/decompals/wibo), and [objdiff](https://github.com/encounter/objdiff).
