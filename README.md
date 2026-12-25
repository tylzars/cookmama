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
| Matched code | 99.79% (508,976 / 510,028 bytes) |
| Linked code (complete units) | 75.91% (387,156 bytes) |
| Overall accuracy (fuzzy) | 99.94% |
| Matched functions | 2,543 / 2,550 |
| Matched data | 66.30% (420,936 / 634,912 bytes) |
| Linked data (complete units) | 66.30% (420,936 bytes) |

_Last updated 2026-12-25. Over time: [graph](progress/usa/progress.svg), [`progress/usa/history.csv`](progress/usa/history.csv)._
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
