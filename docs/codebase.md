# Codebase

What is where in this repository. The game is one main program with no overlays. Every folder under `src/` has a header folder of the same
name under `include/`.

## How A Dish Runs
- `src/system/main.c` starts the game, reads the save data and runs the task list once per frame. Everything on screen is a task: a function
  called each frame until it asks to be removed.
- A scene has an `Init`, an `Update` and an `Exit` function. Scenes change through `FadeOutToNextScene`, which also saves changed data.
- `include/cooking/recipe_tables.h` holds the recipes and their steps, `include/cooking/recipe_and_step_ids.h` their ids,
  `src/cooking/recipes_and_cooking_progress.c` the code that reads them and `AdvanceCooking`, which picks the next scene. Each step
  names the `Init` function of a file in `src/steps/`.

## Game Code
| Folder | Contents |
| --- | --- |
| `src/system` (`include/system`) | Start-up, tasks, scene changes, save data, files, sound, memory, keys, touch and microphone |
| `src/cooking` (`include/cooking`) | Recipes and steps, the flow of a dish, the result of a step and the messages between steps |
| `src/steps` (`include/steps`) | One file per kind of cooking step (chop, stew, melt butter ...) |
| `src/menu` (`include/menu`) | Opening, title menu, recipe and step selection, pause, results, information pages and the error screen |
| `src/widgets` (`include/widgets`) | Parts the steps share: clock, meters, counters, captions, buttons and arrows |
| `src/graphics` (`include/graphics`) | Pictures, shapes, text and video memory |
| `src/wireless` (`include/wireless`) | Local multiplayer and sending the game to other consoles |

## Libraries
| Folder | Contents |
| --- | --- |
| `libs/NitroSDK/` | The console's system library, one folder per module: `card`, `cp`, `ctrdg`, `dc`, `fs`, `fx`, `gx`, `init`, `mb`, `mi`, `mic`, `os`, `pm`, `pxi`, `rtc`, `snd`, `tp`, `wbt`, `wm` |
| `libs/NitroSystem/` | The layer above it: `fnd` (memory and lists), `g2d` and `g3d` (graphics), `snd` (sound) |
| `libs/msl/`, `libs/mathlib/` | The C runtime and number conversions |
| `libs/itcm/` | Library code that runs from fast memory |

## Everything Else
- `include/`: beside the game headers, `types.h` and `registers.h`.
- `config/`: the build layout: symbols, relocations and file boundaries.
- `tools/`: build and check scripts ([tools/README.md](../tools/README.md)).
- `docs/`: this page, [compiler.md](compiler.md) and [decompiling.md](decompiling.md).
- `extract/`, `build/`: the extracted ROM and the build output; `progress/`: the progress graph.
