# Mix Master Quest (Unreal Engine 5.8)

This folder is the Unreal rebuild of the original SDL2/OpenGL prototype in the repo root (`src/Main.c`). The original code is left untouched for reference.

## What's in code

| Class | Replaces | Notes |
|---|---|---|
| `AMMQGameMode` | `main()` and the game loop | Sets the default pawn. `OnPlayerCaught` is a hook for ending a round. |
| `AMMQPlayerPawn` | `spritePos` and the arrow-key half of `move()` | Paper2D sprite, fixed orthographic camera framing 800x600, Enhanced Input built in code (arrows, WASD, gamepad stick, Esc to quit). |
| `AMMQChaser` | `sprite2Pos` and the chase half of `move()` | Steps toward the player; mirrors the player's direction while the player moves, as the original did. Fires `OnCaughtPlayer` on contact. |
| `MMQ::FromLegacyTopLeft` | `glOrtho(0,800,600,0)` coordinates | Converts an old top-left (x, y) to an Unreal center location in the XZ plane. |

Behaviour toggles carried over from the original, all editable per instance:

- `MoveSpeed` 120 and `ChaseSpeed` 60 (pixels per second). The original was frame-rate dependent and stalled above about 100 fps; these match how it felt at 60 fps.
- `bSingleAxisMovement` (on): one arrow key at a time, Left > Right > Up > Down.
- `bMirrorPlayerMovement` (on): the chaser copies the player's moves instead of chasing while a key is held.
- `PlayArea`: X 0..800, Z 0..600. Sprites stay fully inside it.

## Setup checklist (needs the Unreal editor)

These steps create `.uasset`/`.umap` files, which can only be made in the editor.

1. Install Unreal Engine 5.8 and Visual Studio 2022 with the "Game development with C++" workload.
2. Install Git LFS (`git lfs install`). `.gitattributes` in this folder routes `.uasset`, `.umap` and source art through LFS.
3. Right-click `MixMasterQuest.uproject` > **Generate Visual Studio project files**, open the `.sln`, build **Development Editor | Win64**, then open the project.
4. **Import art.** Make `Content/Art/`, import the sprite TGAs. Select the textures, right-click > **Sprite Actions > Apply Paper2D Texture Settings** (nearest filtering, no mips), then **Create Sprite** for each.
   - `magikarp.tga` and `mario.fw.tga` are Nintendo characters. Use them only as private placeholders and replace them with original art before anything is shown publicly.
5. **Blueprints.** In `Content/Blueprints/`:
   - `BP_Player` (parent `MMQPlayerPawn`): set the Sprite component's sprite.
   - `BP_Chaser` (parent `MMQChaser`): set the Sprite component's sprite.
   - `BP_MMQGameMode` (parent `MMQGameMode`): set **Default Pawn Class** to `BP_Player`.
6. **Level.** File > New Level > **Empty Level**, save as `Content/Maps/L_Main`.
   - World Settings > **GameMode Override** = `BP_MMQGameMode`.
   - Add a **Player Start** at X 159, Y 0, Z 539 (the original player start, converted to a center point).
   - Drag in `BP_Chaser` at X 19, Y 0, Z 579.
   - Drag the third sprite (`32191`) in as a Paper Sprite Actor at X 724, Y 0, Z 38. In the original it hung off the right edge of the window; move it in if you want it fully visible.
   - Sprite sizes: the original accidentally drew the player at the chaser's size (18x23). Paper2D draws each sprite at its real size, so the player is now 44x57. Scale the Sprite component in `BP_Player` by about 0.4 if you want the old look.
7. Project Settings > **Maps & Modes**: set Editor Startup Map and Game Default Map to `L_Main`, and Default GameMode to `BP_MMQGameMode`.
8. Press Play. Arrow keys move, the chaser follows, Esc quits (in a packaged build).

## Parity check

- Movement speed and chase feel match the original at 60 fps.
- Behaviour is the same at 30 fps and uncapped (`t.MaxFPS 30`, `t.MaxFPS 0` in the console).
- Package a Windows build (Platforms > Windows > Package Project) and run it outside the editor; the window should open at 800x600.
