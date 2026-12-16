#pragma once

// Gameplay simulation for Mix Master Quest, ported from src/Main.c.
//
// This file is deliberately plain C++ (no Unreal types) so the whole game can be stepped and tested
// without the engine. Unreal code feeds it input (AMMQPlayerController), steps it at a fixed 30 Hz
// (AMMQGameMode), draws its sprite list (AMMQHUD) and plays the music track it asks for.
//
// Coordinates match the original: pixels, origin top-left, Y down. The screen is 800x600.

#include <cstdint>
#include <random>
#include <string>
#include <vector>

namespace MMQ
{
	constexpr float ScreenW = 800.f;
	constexpr float ScreenH = 600.f;

	/** The original game loop ran at ~30 fps and clamped every frame's delta to 0.04, so its tuning assumes these. */
	constexpr float StepSeconds = 1.f / 30.f;
	constexpr float LogicDt = 0.04f;
	constexpr float AnimDt = 0.033f;

	struct FBox
	{
		float X = 0, Y = 0, W = 0, H = 0;

		/** Inclusive test, same as AABBIntersect in the original (touching edges count). */
		bool Touches(const FBox& O) const
		{
			return !(X > O.X + O.W || X + W < O.X || Y > O.Y + O.H || Y + H < O.Y);
		}
		/** Strict overlap, used for terrain so standing on a surface is not "inside" it. */
		bool Overlaps(const FBox& O) const
		{
			return X < O.X + O.W && X + W > O.X && Y < O.Y + O.H && Y + H > O.Y;
		}
	};

	enum class EScreen : uint8_t { Home, Instructions, Playing, Paused, Died, Win, Credits };

	/** Input for one simulation step. "Pressed" flags are edges that happened since the previous step. */
	struct FInput
	{
		bool Left = false, Right = false, Jump = false, Punch = false, Shoot = false;
		bool UpPressed = false, DownPressed = false, EnterPressed = false, SpacePressed = false;
		bool PausePressed = false, QuitPressed = false;

		float MouseX = 0, MouseY = 0;     // In 800x600 screen space.
		bool MousePressed = false, MouseReleased = false;
	};

	/** One sprite to draw, in 800x600 screen space. Texture is the asset's file name without ".tga". */
	struct FDrawCmd
	{
		std::string Texture;
		float X, Y, W, H;
		bool FlipX = false;
	};

	struct FAnim
	{
		int Frame = 0;
		float TimeToNext = 0.f;
	};

	struct FPlayer
	{
		float X = 0;          // Left edge.
		float Bottom = 0;     // Feet.
		float VX = 0;         // Pixels per step.
		float VY = 0;         // Original units (up is positive); one unit moves 1.6 px per step.
		int Facing = 1;       // 1 right, -1 left.
		int Health = 6;
		bool Grounded = true;
		bool JumpQueued = false;
		bool Still = true, Walking = false, Punching = false;
		bool Invincible = false;
		float InvincibleTimer = 0.f;
		bool CanFire = false;
		int Reload = 0;
		FAnim Anim;
	};

	struct FGhost
	{
		float X = 700, Y = 440;
		int Health = 10;
		int Direction = 0;     // 0 left, 1 right (as in the original).
		bool Active = true, Chasing = false, Walking = false, Idle = false;
		float StateTimer = 0.f;
		FAnim Anim;
	};

	struct FWoman
	{
		float X = 1500, Y = 200;
		int Health = 10;
		int Direction = 0;
		bool Active = false, Lure = false, Walking = false, Kiss = false, Idle = false;
		float StateTimer = 0.f;
		FAnim Anim;
	};

	struct FHelicopter
	{
		float X = 2308, Y = -240;
		int Direction = 1;
		bool Active = false, Moving = false, Still = false, Firing = false;
		float StateTimer = 0.f;
		FAnim Anim;
	};

	struct FProjectile
	{
		float X, Y, VX, VY;
		bool Alive = true;
	};

	struct FRecord
	{
		float WorldX, WorldY;   // Where it sits in the level.
		bool Collected = false;
		// End-of-level puzzle (screen space, 80x80).
		float HomeX, HomeY;
		float PX, PY;
		bool Dragging = false;
	};

	class FSim
	{
	public:
		explicit FSim(uint32_t Seed = std::random_device{}());

		/** Back to the title screen with a fresh level (the original's reset()). */
		void Reset();

		/** Advance one fixed 30 Hz step. */
		void Step(const FInput& In);

		/** Sprites for the current frame, back to front. */
		void BuildDrawList(std::vector<FDrawCmd>& Out) const;

		/** Music to play: -1 silence, 0 the original track, 1..5 a record's song. */
		int DesiredTrack() const { return Track; }
		bool WantsQuit() const { return bQuit; }
		EScreen Screen() const { return ScreenState; }

		// Read-only access for tests and debugging.
		const FPlayer& GetPlayer() const { return Player; }
		const FGhost& GetGhost() const { return Ghost; }
		const FWoman& GetWoman() const { return Woman; }
		const FHelicopter& GetHelicopter() const { return Heli; }
		const FRecord& GetRecord(int I) const { return Records[I]; }
		bool InPuzzle() const { return bInPuzzle; }
		float CameraX() const { return CamX; }
		float CameraY() const { return CamY; }
		FBox PlayerBox() const;          // Current animation frame's hit box (world).
		FBox PlayerTerrainBox() const;   // Fixed box used against the level (world).

		// Test hooks.
		void DebugSetScreen(EScreen S) { ScreenState = S; }
		void DebugPlacePlayer(float X, float Bottom) { Player.X = X; Player.Bottom = Bottom; Player.VX = 0; Player.VY = 0; }
		void DebugCollect(int I) { Records[I].Collected = true; }

	private:
		void StepPlaying(const FInput& In);
		void HandlePlayInput(const FInput& In);
		void UpdateWorld();
		void MovePlayer();
		void UpdateGhost();
		void UpdateWoman();
		void UpdateHelicopter();
		void UpdateBullets();
		void UpdateBombs();
		void UpdateCombat();
		void UpdateRecords();
		void UpdateGates();
		void UpdateCamera();
		void TickAnims();
		void Hurt();
		void FireBullet();

		void EnterPuzzle();
		void StepPuzzle(const FInput& In);
		void ResetPuzzle();
		void CheckPuzzle();

		void TickPlayerAnim();
		void TickGhostAnim();
		void TickWomanAnim();

		void BuildLevel();

		std::mt19937 Rng;
		int RandInt(int N) { return int(Rng() % uint32_t(N)); }

		EScreen ScreenState = EScreen::Home;
		bool bQuit = false;
		int MenuIndex = 0;   // 0 Play, 1 How to play, 2 Credits, 3 Quit.

		FPlayer Player;
		FGhost Ghost;
		FWoman Woman;
		FHelicopter Heli;
		std::vector<FProjectile> Bullets;
		std::vector<FProjectile> Bombs;
		FRecord Records[5];
		int Track = -1;

		float CamX = 0, CamY = 0;
		bool bInPuzzle = false;
		bool SlotTaken[5] = {};
		float LastMouseX = 0, LastMouseY = 0;

		struct FTile { int TX, TY; std::string Texture; };
		std::vector<FTile> Tiles;
		std::vector<FBox> Solids;     // Ground, platforms and the building.
		std::vector<FBox> Fires;
		FAnim FireAnim;
		FBox Building;
	};
}
