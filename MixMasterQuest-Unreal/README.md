# Mix Master Quest (Unreal Engine 5.8)

This folder is the Unreal port of the SDL2/OpenGL game in the repo root (`src/Main.c`). The original code and `assets/` folder are left untouched; the Unreal project reads the original sprites straight from `../assets`.

## How it's built

| Piece | Replaces | Notes |
|---|---|---|
| `MMQ::FSim` (`MMQSim.h/.cpp`) | `update()`, the enemy state functions, animation, collision, menus and the record puzzle | Plain C++ with no engine types, so it can be tested without Unreal (see Tests below). Steps at a fixed 30 Hz with the original's tuning. |
| `AMMQGameMode` | `main()` and the game loop | Reads the keyboard and mouse, steps the simulation, plays music. |
| `AMMQHUD` | `glDrawSprite` and the GL setup | Draws the simulation's sprite list, scaled from 800x600 to the window with black bars, nearest filtering. |
| `UMMQTextureCache` | `glTexImageTGAFile` | Loads each `.tga` from disk on first use, by file name. |
| `AMMQPlayerController` | SDL mouse handling | Shows the cursor for the drag-and-drop record puzzle. |

Everything is in code, so the game runs without creating any Blueprints or levels.

## Controls (same as the original)

| Key | Action |
|---|---|
| Left / Right | Walk |
| Space | Jump (hold a direction for a running jump) |
| D | Punch |
| F | Shoot |
| P / Enter | Pause / resume |
| Up / Down, Enter | Title menu |
| Mouse drag | Place the records in the final puzzle |
| Esc | Quit |

## Setup

1. Install Unreal Engine 5.8 and Visual Studio 2022 with the "Game development with C++" workload.
2. Right-click `MixMasterQuest.uproject` > **Generate Visual Studio project files**.
3. Open `MixMasterQuest.sln`, set the configuration to **Development Editor** and platform **Win64**, then **Build > Rebuild Solution** with the editor closed.
4. Open `MixMasterQuest.uproject` and press **Play**. The game starts on the title screen.

If the editor opens on a different map, any empty level works: **File > New Level > Empty Level**, then Play. The game mode is set project-wide in `Config/DefaultEngine.ini`.

### Music

Unreal can't play the original `.mp3` files directly. To hear music:

1. Convert the six songs in `../assets` to `.wav` (Audacity or `ffmpeg -i in.mp3 out.wav` both work).
2. Import them into `Content/Music/` named like this:

| Asset | Original file | When it plays |
|---|---|---|
| `Track0` | The Adventures Of Grandmaster Flash On The Wheels Of Steel | Final puzzle, when the mouse isn't over a record |
| `Track1` | Blondie, Rapture | After picking up record 1 |
| `Track2` | Queen, Another One Bites the Dust | Record 2 |
| `Track3` | Grandmaster Flash and the Furious 5, The Birthday Party | Record 3 |
| `Track4` | Sugarhill Gang, 8th Wonder | Record 4 |
| `Track5` | Chic, Good Times | Record 5 |

To use other names or folders, change **Music Tracks** on a Blueprint subclass of `MMQGameMode`, or in `Config/DefaultGame.ini` under `[/Script/MixMasterQuest.MMQGameMode]`. Without the files the game runs silently and logs a warning.

### Packaging a build

The editor reads sprites from `../assets`. A packaged game can't reach that folder, so before packaging copy the contents of `../assets` (the `.tga` files are enough) into `MixMasterQuest/Content/LegacyAssets/`. `Config/DefaultGame.ini` already tells the packager to include that folder.

## Tests

`Tests/SimTests.cpp` plays through the game logic without Unreal: menus, jump height, gates, the ghost, fire, bombs, shooting, the puzzle, winning and dying, and checks that every sprite the game draws exists in `assets/`. From the repo root:

```
clang++ -std=c++17 -IMixMasterQuest/Source/MixMasterQuest/Public MixMasterQuest/Source/MixMasterQuest/Private/MMQSim.cpp MixMasterQuest/Tests/SimTests.cpp -o simtests
./simtests assets
```

(On Windows, `cl /std:c++17 /EHsc /I...` with the same files works too.)

## Differences from the original

The port keeps the original's speeds, jump arc, timings, enemy behaviour, level layout and screens. A few things that were clearly bugs were fixed instead of copied:

- **Collision.** The original's platform checks updated copies of the boxes, so walls never blocked and you could sink into platforms. Platforms and the building are now solid: you land on top, bump your head underneath and can't walk through the building.
- **Facing.** The player sprite now flips when walking left, and shots and punches go the way you face. The original always drew and shot to the right.
- **HUD.** Hearts and carried records are drawn on top of everything instead of under the sprites.
- **Stomping.** Landing on an enemy hurts it while you're falling. The original kept that state after landing until you pressed a key.
- **Puzzle screen.** The player sprite is no longer drawn on the record puzzle, and the player can't fall forever behind it.

## Before sharing it publicly

The songs are commercial recordings (Queen, Blondie, Chic, Grandmaster Flash, Sugarhill Gang), and the repo root still has Nintendo character sprites (`magikarp.tga`, `mario.fw.tga`) from the first prototype. Both are fine for a private build but need licences or replacements before anything is released.
