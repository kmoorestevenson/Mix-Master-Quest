#include "MMQSim.h"

#include <algorithm>
#include <cstdio>
#include <cmath>

namespace MMQ
{
	namespace
	{
		struct FFrame
		{
			const char* Texture;
			float W, H;        // Drawn size (the original drew most sprites at 2x their texture size).
			float Seconds;     // Frame time.
		};

		// Player frames, same indices as sprite[] in the original.
		const FFrame PlayerFrames[] = {
			{"Still1", 58, 96, .15f}, {"Still1_dim", 58, 96, .15f},
			{"Run1", 80, 82, .15f}, {"Run2", 80, 82, .15f}, {"Run1_dim", 80, 82, .15f}, {"Run2_dim", 80, 82, .15f},
			{"Jump", 70, 88, .15f},
			{"punch0", 84, 82, .15f}, {"punch1", 84, 82, .15f}, {"punch2", 84, 82, .15f}, {"punch3", 84, 82, .15f},
			{"Death2", 84, 96, .15f}, {"Death3", 84, 96, .15f}, {"Death5", 114, 56, .15f},
		};

		// Ghost frames, same indices as enemysprite[].
		const FFrame GhostFrames[] = {
			{"Ghost1 (1)", 86, 98, .015f}, {"Ghost2 (1)", 86, 98, .015f}, {"GhostSwing3", 160, 86, .015f},
			{"GhostIdle0", 24, 26, .015f}, {"GhostIdle1", 38, 38, .15f}, {"GhostIdle2", 50, 48, .15f}, {"GhostIdle3", 60, 66, .15f},
		};

		// Woman frames, same indices as womanSprite[].
		const FFrame WomanFrames[] = {
			{"0walk0", 44, 80, .25f}, {"0walk1", 44, 80, .25f}, {"1walk0", 44, 80, .25f}, {"1walk1", 44, 80, .25f},
			{"lure", 52, 80, .5f}, {"kiss", 60, 80, .5f}, {"pose0", 76, 80, .5f}, {"pose1", 44, 80, .5f},
		};

		// The helicopter was drawn at texture size.
		const FFrame HeliFrames[] = {
			{"helicopter1", 92, 60, .25f}, {"helicopter2", 103, 72, .25f}, {"helicopter3", 103, 72, .25f}, {"helicopter4", 103, 72, .25f},
		};

		const FFrame FireFrames[] = { {"fire1", 40, 40, .25f}, {"fire2", 40, 40, .25f}, {"fire3", 40, 40, .25f} };

		const char* RecordTextures[5] = { "record", "record2", "record3", "record4", "record5" };

		// Terrain box: the standing sprite's size, kept fixed so changing animation frames can't push the player
		// into walls.
		constexpr float PlayerW = 58.f;
		constexpr float PlayerH = 96.f;

		constexpr float RecordSize = 40.f;
		constexpr float SlotY = 300.f;
		const FBox CheckButton{660, 300, 160, 63};

		FBox SlotBox(int K) { return FBox{160.f + 100.f * K, SlotY, 80, 80}; }

		// Platforms that stop the helicopter's bombs (platform8, platform9, platform10 and the subway).
		const FBox BombStoppers[] = { {1640, 520, 760, 120}, {1840, 320, 120, 40}, {2280, 320, 120, 40}, {2000, 120, 200, 40} };
	}

	FSim::FSim(uint32_t Seed)
		: Rng(Seed)
	{
		BuildLevel();
		Reset();
	}

	void FSim::BuildLevel()
	{
		// Tile map from assignAssets(): 60x15 tiles of 40px. Later rules overwrite earlier ones, as in the original.
		std::string Grid[60][15];
		char Buf[64];
		for (int X = 0; X < 60; ++X)
		{
			for (int Y = 0; Y < 15; ++Y)
			{
				std::string& T = Grid[X][Y];
				if (X <= 26 && Y >= 8 && Y <= 12)
				{
					std::snprintf(Buf, sizeof(Buf), "jumpWall[%d][%d]", X % 9, Y - 8);
					T = Buf;
				}
				if (X >= 27 && X <= 40 && Y >= 2 && Y <= 14)
				{
					std::snprintf(Buf, sizeof(Buf), "building[%d][%d]", X - 27, Y - 2);
					T = Buf;
				}
				if (X < 27 && Y >= 13) T = "streetTile";
				if (X >= 41 && X <= 57 && Y >= 13)
				{
					std::snprintf(Buf, sizeof(Buf), "subway[%d][%d]", X - 41, Y - 13);
					T = Buf;
				}
				if ((X >= 8 && X <= 15 && Y == 7) || (X >= 27 && X <= 40 && Y == 7) ||
					(X <= 3 && Y == 2) || (X >= 17 && X <= 19 && Y == 2) ||
					(X >= 27 && X <= 31 && Y == 0) || (X >= 36 && X <= 40 && Y == 0) ||
					(X >= 57 && Y == 8) || (X >= 46 && X <= 49 && Y == 8) ||
					(X >= 50 && X <= 54 && Y == 3) || (X >= 58 && Y >= 13))
				{
					T = "streetTile";
				}
				if (!T.empty())
				{
					Tiles.push_back({X, Y, T});
				}
			}
		}

		// Collision, from the boxes in update() and reset().
		Building = FBox{1080, 320, 520, 280};
		Solids = {
			{0, 520, 1120, 80},     // street
			{1640, 520, 760, 120},  // subway
			Building,               // lower building (a wall; the original's side checks never took effect)
			{320, 280, 280, 40},    // platformBox
			{1080, 280, 280, 40},   // platformBox2 (building roof)
			{1360, 280, 280, 40},   // platformBox3 (building roof)
			{0, 80, 120, 40},       // platformBox4
			{680, 80, 120, 40},     // platform5
			{1080, 0, 200, 40},     // platform6
			{1440, 0, 200, 40},     // platform7
			{1840, 320, 120, 40},   // platform8
			{2280, 320, 120, 40},   // platform9
			{2000, 120, 200, 40},   // platform10
		};

		// Fire hazards, at the positions they were drawn (each sits on a platform).
		const float FirePos[][2] = {
			{560, 240}, {0, 40}, {40, 40}, {760, 40}, {1160, -40}, {1200, -40},
			{1240, -40}, {1520, -40}, {1560, -40}, {2360, 280}, {1840, 280}, {2080, 80},
		};
		for (const auto& P : FirePos)
		{
			Fires.push_back({P[0], P[1], 40, 40});
		}
	}

	void FSim::Reset()
	{
		ScreenState = EScreen::Home;
		MenuIndex = 0;
		bQuit = false;
		Track = -1;

		Player = FPlayer();
		Player.X = 10;
		Player.Bottom = 520;

		Ghost = FGhost();
		Woman = FWoman();
		Heli = FHelicopter();
		Bullets.clear();
		Bombs.clear();

		const float WorldPos[5][2] = { {400, 0}, {1120, 200}, {1400, -240}, {2080, -160}, {2360, 200} };
		const float HomeY[5] = { 130, 490, 250, 0, 370 };
		for (int I = 0; I < 5; ++I)
		{
			FRecord& R = Records[I];
			R = FRecord();
			R.WorldX = WorldPos[I][0];
			R.WorldY = WorldPos[I][1];
			R.HomeX = 0;
			R.HomeY = HomeY[I];
		}
		ResetPuzzle();

		CamX = 0;
		CamY = 0;
		bInPuzzle = false;
		FireAnim = FAnim();
		FireAnim.TimeToNext = FireFrames[0].Seconds;
		Player.Anim.TimeToNext = PlayerFrames[0].Seconds;
		Ghost.Anim.TimeToNext = GhostFrames[0].Seconds;
		Woman.Anim.TimeToNext = WomanFrames[0].Seconds;
		Heli.Anim.TimeToNext = HeliFrames[0].Seconds;
	}

	FBox FSim::PlayerTerrainBox() const
	{
		return FBox{Player.X, Player.Bottom - PlayerH, PlayerW, PlayerH};
	}

	FBox FSim::PlayerBox() const
	{
		const FFrame& F = PlayerFrames[Player.Anim.Frame];
		return FBox{Player.X, Player.Bottom - F.H, F.W, F.H};
	}

	void FSim::Step(const FInput& In)
	{
		if (In.QuitPressed)
		{
			bQuit = true;
			return;
		}

		switch (ScreenState)
		{
		case EScreen::Home:
			if (In.UpPressed) MenuIndex = (MenuIndex + 3) % 4;
			if (In.DownPressed) MenuIndex = (MenuIndex + 1) % 4;
			if (In.EnterPressed)
			{
				switch (MenuIndex)
				{
				case 0: ScreenState = EScreen::Playing; break;
				case 1: ScreenState = EScreen::Instructions; break;
				case 2: ScreenState = EScreen::Credits; break;
				default: bQuit = true; break;
				}
			}
			break;
		case EScreen::Instructions:
			if (In.SpacePressed) ScreenState = EScreen::Playing;
			break;
		case EScreen::Paused:
			if (In.EnterPressed) ScreenState = EScreen::Playing;
			break;
		case EScreen::Died:
		case EScreen::Win:
			if (In.EnterPressed) ScreenState = EScreen::Credits;
			break;
		case EScreen::Credits:
			if (In.SpacePressed) Reset();
			break;
		case EScreen::Playing:
			StepPlaying(In);
			break;
		}

		LastMouseX = In.MouseX;
		LastMouseY = In.MouseY;
	}

	void FSim::StepPlaying(const FInput& In)
	{
		if (In.PausePressed)
		{
			ScreenState = EScreen::Paused;
			return;
		}
		if (bInPuzzle)
		{
			StepPuzzle(In);
			return;
		}

		HandlePlayInput(In);
		TickPlayerAnim();
		UpdateWorld();
		TickAnims();
		UpdateCamera();

		if (Player.Health <= 0)
		{
			ScreenState = EScreen::Died;
		}
	}

	void FSim::HandlePlayInput(const FInput& In)
	{
		FPlayer& P = Player;
		auto Run = [&](int Dir, float Speed)
		{
			if (!P.Grounded) return;   // Keys only steer on the ground; the jump keeps its momentum.
			if (!Woman.Lure)
			{
				P.Facing = Dir;
				P.Still = false;
				P.Walking = true;
				P.VX = Dir * Speed;
				if (In.Jump)
				{
					P.VX = Dir * 200.f * LogicDt;
					P.JumpQueued = true;
					P.Walking = false;
				}
				if (In.Shoot)
				{
					P.Walking = false;
					FireBullet();
				}
			}
			P.Punching = In.Punch;
		};

		if (In.Right)
		{
			Run(1, 150.f * LogicDt);
		}
		else if (In.Left)
		{
			Run(-1, 160.f * LogicDt);
		}
		else if (In.Jump)
		{
			if (P.Grounded)
			{
				P.JumpQueued = true;
				P.Still = false;
				P.Walking = false;
			}
		}
		else if (In.Punch)
		{
			P.Punching = true;
			P.Still = false;
			P.Walking = false;
		}
		else if (In.Shoot)
		{
			if (!Woman.Lure)
			{
				P.Punching = true;
				P.Still = false;
				P.Walking = false;
				FireBullet();
			}
		}
		else
		{
			if (!Woman.Lure)
			{
				P.VX = 0;
			}
			P.Walking = false;
			P.Still = true;
			P.Punching = false;
		}
	}

	void FSim::FireBullet()
	{
		if (!Player.CanFire)
		{
			return;
		}
		const FBox B = PlayerBox();
		const float X = Player.Facing > 0 ? B.X + B.W : B.X - 40.f;
		Bullets.push_back({X, B.Y + B.H / 2, Player.Facing * 200.f * LogicDt, 0});
		Player.CanFire = false;
	}

	void FSim::UpdateWorld()
	{
		FPlayer& P = Player;

		// Reload: one shot every six steps.
		if (!P.CanFire && P.Reload < 5)
		{
			P.Reload++;
		}
		else
		{
			P.Reload = 0;
			P.CanFire = true;
		}

		MovePlayer();

		const FBox Body = PlayerBox();

		// Ghost sight.
		{
			const FFrame& F = GhostFrames[Ghost.Anim.Frame];
			const FBox Vision = Ghost.Direction == 0
				? FBox{Ghost.X - 200, Ghost.Y, 200, F.H}
				: FBox{Ghost.X + F.W, Ghost.Y, 200, F.H};
			Ghost.Chasing = Vision.Touches(Body) && !P.Invincible;
			if (Ghost.Chasing)
			{
				Ghost.Walking = false;
				Ghost.Idle = false;
			}
		}

		// Woman's lure. She only "sees" to her left (the original never updated her sight box when facing right).
		{
			const bool Sees = Woman.Direction == 0 && FBox{Woman.X - 240, Woman.Y, 40, 80}.Touches(Body);
			if (Sees && !P.Invincible && Woman.Active && P.Grounded && P.X > 1080)
			{
				Woman.Lure = true;
				Woman.Idle = false;
				Woman.Kiss = false;
				Woman.Walking = false;
			}
			else
			{
				Woman.Lure = false;
			}
			if (Woman.Lure && P.X > CamX)
			{
				P.X += 1.f;   // Pulled toward her.
			}
		}

		Ghost.Active = Ghost.Health > 0 && P.X <= 800;
		Woman.Active = Woman.Health > 0 && CamX == 800.f;
		Heli.Active = P.X >= 1600 && P.X <= 2400;

		UpdateGhost();
		UpdateWoman();
		UpdateHelicopter();

		Ghost.Active = Ghost.Health > 0 && P.X <= 800;
		Woman.Active = Woman.Health > 0 && CamX == 800.f;

		if (P.Health > 0)
		{
			UpdateCombat();
		}

		UpdateBullets();
		UpdateBombs();
		UpdateRecords();
		UpdateGates();

		// Patrol limits (applied in the main loop in the original).
		if (Ghost.X <= 0 && Ghost.Direction == 0) Ghost.Direction = 1;
		else if (Ghost.X >= 700 && Ghost.Direction == 1) Ghost.Direction = 0;
		if (Woman.X <= 1080 && Woman.Direction == 0) Woman.Direction = 1;
		else if (Woman.X >= 1600 && Woman.Direction == 1) Woman.Direction = 0;
		if (Heli.X >= 2400 && Heli.Direction == 1) Heli.Direction = 0;
		else if (Heli.X <= 1600 && Heli.Direction == 0) Heli.Direction = 1;
	}

	void FSim::MovePlayer()
	{
		FPlayer& P = Player;

		if (P.Grounded)
		{
			P.VY = 0;
			if (P.JumpQueued)
			{
				P.VY = 30;
				P.Grounded = false;
			}
		}
		P.JumpQueued = false;

		const float DY = -P.VY * LogicDt * 40.f;
		P.VY = std::clamp(P.VY - 1.5f * LogicDt * 40.f, -20.f, 80.f);

		// Horizontal, then vertical, resolving against the level.
		P.X += P.VX;
		for (const FBox& S : Solids)
		{
			const FBox B = PlayerTerrainBox();
			if (B.Overlaps(S))
			{
				const bool PushLeft = P.VX > 0 || (P.VX == 0 && B.X + B.W / 2 < S.X + S.W / 2);
				P.X = PushLeft ? S.X - PlayerW : S.X + S.W;
			}
		}

		P.Bottom += DY;
		for (const FBox& S : Solids)
		{
			const FBox B = PlayerTerrainBox();
			if (B.Overlaps(S))
			{
				if (DY >= 0)
				{
					P.Bottom = S.Y;            // Landed.
				}
				else
				{
					P.Bottom = S.Y + S.H + PlayerH;   // Bumped head.
				}
				P.VY = 0;
			}
		}

		P.Grounded = false;
		for (const FBox& S : Solids)
		{
			if (std::fabs(P.Bottom - S.Y) < 0.5f && P.X < S.X + S.W && P.X + PlayerW > S.X)
			{
				P.Grounded = true;
				break;
			}
		}
	}

	void FSim::UpdateGhost()
	{
		FGhost& G = Ghost;
		if (!G.Active)
		{
			return;
		}
		if (G.Chasing)
		{
			if (Player.X > G.X) G.X += 140.f * LogicDt;
			else if (Player.X < G.X) G.X -= 140.f * LogicDt;
			return;
		}
		if (G.StateTimer == 0)
		{
			G.Walking = RandInt(2) == 1;
			G.Idle = !G.Walking;
			G.StateTimer += LogicDt * 2;
		}
		else if (G.StateTimer < 10)
		{
			if (G.Walking)
			{
				G.X += (G.Direction == 0 ? -120.f : 120.f) * LogicDt;
			}
			G.StateTimer += LogicDt * 2;
		}
		else
		{
			G.StateTimer = 0;
		}
	}

	void FSim::UpdateWoman()
	{
		FWoman& W = Woman;
		if (!W.Active)
		{
			W.Lure = false;
			W.Idle = true;
			W.Walking = false;
			return;
		}
		if (W.Lure)
		{
			if (Player.X > W.X)
			{
				Player.VX = 10.f * LogicDt;
				Player.Facing = 1;
			}
			W.Walking = false;
			W.Idle = false;
			W.Kiss = false;
			return;
		}
		if (W.StateTimer == 0)
		{
			W.Walking = RandInt(2) == 1;
			W.Idle = !W.Walking;
			W.StateTimer += LogicDt * 2;
		}
		else if (W.StateTimer < 10)
		{
			if (W.Walking)
			{
				W.X += (W.Direction == 0 ? -50.f : 50.f) * LogicDt;
			}
			W.StateTimer += LogicDt * 2;
		}
		else
		{
			W.StateTimer = 0;
		}
	}

	void FSim::UpdateHelicopter()
	{
		FHelicopter& H = Heli;
		if (!H.Active)
		{
			return;
		}
		if (H.StateTimer == 0)
		{
			const int R = RandInt(3);
			H.Moving = R == 1;
			H.Firing = R == 2;
			H.Still = R == 0;
			H.StateTimer += LogicDt * 4;
		}
		else if (H.StateTimer < 10)
		{
			if (H.Moving)
			{
				H.X += (H.Direction == 0 ? -75.f : 75.f) * LogicDt;
			}
			if (H.Firing)
			{
				Bombs.push_back({H.X + 46, H.Y + 60, 0, 120.f * LogicDt});
				H.Firing = false;
			}
			H.StateTimer += LogicDt * 4;
		}
		else
		{
			H.StateTimer = 0;
		}
	}

	void FSim::Hurt()
	{
		Player.Health = std::max(0, Player.Health - 1);
		Player.Invincible = true;
		Player.InvincibleTimer = 0;
	}

	void FSim::UpdateCombat()
	{
		FPlayer& P = Player;
		const FBox Body = PlayerBox();
		const FBox Punch = P.Facing > 0 ? FBox{Body.X + Body.W, Body.Y + 30, 10, 10} : FBox{Body.X - 10, Body.Y + 30, 10, 10};
		const bool Falling = !P.Grounded && P.VY < 0;   // The original's "direction 3/6/7" jump-fall states.

		{
			const FFrame& F = GhostFrames[Ghost.Anim.Frame];
			const FBox GB{Ghost.X, Ghost.Y, F.W, F.H};
			const bool Contact = Body.Touches(GB);
			if (P.Punching && Punch.Touches(GB) && Ghost.Active)
			{
				Ghost.Health--;
			}
			else if (Falling && Contact && Ghost.Active)
			{
				Ghost.Health--;   // Stomp.
			}
			else if (Contact && !P.Invincible && Ghost.Active)
			{
				Records[0].Collected = false;   // The ghost knocks record 1 back to where it was found.
				Hurt();
			}
		}

		{
			const FFrame& F = WomanFrames[Woman.Anim.Frame];
			const FBox WB{Woman.X, Woman.Y, F.W, F.H};
			const bool Contact = Body.Touches(WB);
			if (P.Punching && Punch.Touches(WB) && Woman.Active)
			{
				Woman.Lure = false;
				Woman.Health -= 5;
			}
			else if (Falling && Contact && Woman.Active)
			{
				Woman.Health -= 10;
			}
			else if (Contact && !P.Invincible && Woman.Active)
			{
				// A kiss costs record 2, or record 3 if 2 is not held.
				if (Records[1].Collected) Records[1].Collected = false;
				else if (Records[2].Collected) Records[2].Collected = false;
				Woman.Kiss = true;
				Hurt();
			}
		}

		if (!P.Invincible)
		{
			for (const FBox& F : Fires)
			{
				if (Body.Touches(F))
				{
					Hurt();
					break;
				}
			}
		}

		if (P.Invincible && P.InvincibleTimer < 5)
		{
			P.InvincibleTimer += LogicDt;
		}
		else
		{
			P.Invincible = false;
		}
	}

	void FSim::UpdateBullets()
	{
		const FFrame& GF = GhostFrames[Ghost.Anim.Frame];
		const FFrame& WF = WomanFrames[Woman.Anim.Frame];
		const FBox GB{Ghost.X, Ghost.Y, GF.W, GF.H};
		const FBox WB{Woman.X, Woman.Y, WF.W, WF.H};

		for (FProjectile& B : Bullets)
		{
			B.X += B.VX;
			const FBox Box{B.X, B.Y, 40, 40};
			if (Woman.Active && Box.Touches(WB))
			{
				Woman.Health--;
				B.Alive = false;
			}
			else if (Ghost.Active && Box.Touches(GB))
			{
				Ghost.Health--;
				B.Alive = false;
			}
			else if (B.X < CamX - 100 || B.X > CamX + ScreenW + 100)
			{
				B.Alive = false;
			}
			else
			{
				for (const FBox& S : Solids)
				{
					if (Box.Overlaps(S)) { B.Alive = false; break; }
				}
			}
		}
		Bullets.erase(std::remove_if(Bullets.begin(), Bullets.end(), [](const FProjectile& B) { return !B.Alive; }), Bullets.end());
	}

	void FSim::UpdateBombs()
	{
		if (!Heli.Active)
		{
			Bombs.clear();
			return;
		}
		const FBox Body = PlayerBox();
		for (FProjectile& B : Bombs)
		{
			B.Y += B.VY;
			const FBox Box{B.X, B.Y, 20, 20};
			if (Box.Touches(Body) && !Player.Invincible)
			{
				Hurt();
				B.Alive = false;
				continue;
			}
			for (const FBox& S : BombStoppers)
			{
				if (Box.Touches(S)) { B.Alive = false; break; }
			}
			if (B.Y > 800) B.Alive = false;
		}
		Bombs.erase(std::remove_if(Bombs.begin(), Bombs.end(), [](const FProjectile& B) { return !B.Alive; }), Bombs.end());
	}

	void FSim::UpdateRecords()
	{
		const FBox Body = PlayerBox();
		bool Any = false;
		for (int I = 0; I < 5; ++I)
		{
			FRecord& R = Records[I];
			if (!R.Collected && Body.Touches(FBox{R.WorldX, R.WorldY, RecordSize, RecordSize}))
			{
				R.Collected = true;
				Track = I + 1;   // Picking up a record plays its song.
			}
			Any |= R.Collected;
		}
		if (!Any)
		{
			Track = -1;
		}
	}

	void FSim::UpdateGates()
	{
		FPlayer& P = Player;
		const float W = PlayerW;
		if (P.X < CamX)
		{
			P.X = CamX;
		}
		// Each 800px screen is locked until its records are found.
		if (P.X + W >= 800 && !Records[0].Collected)
		{
			P.X = 800 - W;
		}
		if (P.X + W >= 1600 && (!Records[1].Collected || !Records[2].Collected))
		{
			P.X = 1600 - W;
		}
		if (P.X + W >= 2400)
		{
			if (!Records[3].Collected || !Records[4].Collected)
			{
				P.X = 2400 - W;
			}
			else
			{
				EnterPuzzle();
			}
		}
	}

	void FSim::UpdateCamera()
	{
		if (bInPuzzle)
		{
			return;
		}
		// Flip a whole screen at a time.
		if (Player.X > CamX + ScreenW)
		{
			CamX += ScreenW;
		}
		const float Top = Player.Bottom - PlayerH;
		if (Top < 200 + CamY)
		{
			CamY -= 10;
		}
		if (Top + 44 > 300 + CamY && CamY < 0)
		{
			CamY += 10;
		}
	}

	void FSim::TickAnims()
	{
		TickGhostAnim();
		TickWomanAnim();

		Heli.Anim.TimeToNext -= AnimDt;
		if (Heli.Anim.TimeToNext < 0)
		{
			Heli.Anim.Frame = (Heli.Anim.Frame + 1) % 4;
			Heli.Anim.TimeToNext += HeliFrames[Heli.Anim.Frame].Seconds;
		}

		FireAnim.TimeToNext -= AnimDt;
		if (FireAnim.TimeToNext < 0)
		{
			FireAnim.Frame = (FireAnim.Frame + 1) % 3;
			FireAnim.TimeToNext += FireFrames[FireAnim.Frame].Seconds;
		}
	}

	void FSim::TickPlayerAnim()
	{
		FAnim& A = Player.Anim;
		const FPlayer& P = Player;
		A.TimeToNext -= AnimDt;
		if (A.TimeToNext >= 0)
		{
			return;
		}

		int& F = A.Frame;
		if (!P.Grounded)
		{
			F = 6;
		}
		else if (!P.Invincible)
		{
			if (P.Still) F = 0;
			else if (P.Walking) F = (F == 2) ? 3 : 2;
			else if (P.Punching) F = (F >= 7 && F <= 9) ? F + 1 : 7;
		}
		else
		{
			// Invincible: alternate with the dimmed frames so the player blinks.
			if (P.Still) F = (F == 0) ? 1 : 0;
			else if (P.Walking) F = (F >= 2 && F <= 4) ? F + 1 : 2;
		}
		A.TimeToNext += PlayerFrames[F].Seconds;
	}

	void FSim::TickGhostAnim()
	{
		FAnim& A = Ghost.Anim;
		A.TimeToNext -= AnimDt;
		if (A.TimeToNext >= 0)
		{
			return;
		}
		int& F = A.Frame;
		const int Facing = Ghost.Direction == 0 ? 0 : 1;
		if (Ghost.Idle)
		{
			// Fade-in idle cycle: 3, 4, 5, 6, then back to the walk frame.
			switch (F)
			{
			case 3: case 4: case 5: F++; break;
			case 0: case 1: F = 3; break;
			default: F = Facing; break;
			}
		}
		else if (Facing == 0)
		{
			F = 0;
		}
		else
		{
			F = Ghost.Chasing ? 2 : 1;   // Lunge when chasing to the right.
		}
		A.TimeToNext += GhostFrames[F].Seconds;
	}

	void FSim::TickWomanAnim()
	{
		FAnim& A = Woman.Anim;
		A.TimeToNext -= AnimDt;
		if (A.TimeToNext >= 0)
		{
			return;
		}
		int& F = A.Frame;
		if (Woman.Walking)
		{
			if (Woman.Direction == 0)
			{
				F = (F == 0) ? 1 : (F == 1) ? 7 : 0;   // 0, 1, 7 walking left.
			}
			else
			{
				F = (F == 2) ? 3 : 2;                 // 2, 3 walking right.
			}
		}
		else if (Woman.Lure) F = 4;
		else if (Woman.Kiss) F = 5;
		else if (Woman.Idle) F = (F == 6) ? 7 : 6;
		else F = 7;
		A.TimeToNext += WomanFrames[F].Seconds;
	}

	void FSim::EnterPuzzle()
	{
		bInPuzzle = true;
		CamX = 2400;
		CamY = 0;
		Bullets.clear();
		Bombs.clear();
		ResetPuzzle();
	}

	void FSim::ResetPuzzle()
	{
		for (FRecord& R : Records)
		{
			R.PX = R.HomeX;
			R.PY = R.HomeY;
			R.Dragging = false;
		}
		for (bool& T : SlotTaken)
		{
			T = false;
		}
	}

	void FSim::StepPuzzle(const FInput& In)
	{
		const FBox Mouse{In.MouseX, In.MouseY, 20, 20};

		// Hovering a record previews its song; anywhere else plays the original track.
		Track = 0;
		for (int I = 0; I < 5; ++I)
		{
			if (Mouse.Touches(FBox{Records[I].PX, Records[I].PY, 80, 80}))
			{
				Track = I + 1;
				break;
			}
		}

		if (In.MousePressed)
		{
			for (int I = 0; I < 5; ++I)
			{
				const FBox RB{Records[I].PX, Records[I].PY, 80, 80};
				if (!Mouse.Touches(RB))
				{
					continue;
				}
				for (int K = 0; K < 5; ++K)
				{
					if (RB.Touches(SlotBox(K))) SlotTaken[K] = false;
				}
				for (int J = 0; J < 5; ++J)
				{
					Records[J].Dragging = (J == I);
				}
			}
		}

		const float DX = In.MouseX - LastMouseX;
		const float DY = In.MouseY - LastMouseY;
		for (FRecord& R : Records)
		{
			if (R.Dragging)
			{
				R.PX += DX;
				R.PY += DY;
			}
		}

		if (In.MouseReleased)
		{
			for (FRecord& R : Records)
			{
				if (!R.Dragging)
				{
					continue;
				}
				R.Dragging = false;
				bool OverAnySlot = false;
				for (int K = 0; K < 5; ++K) OverAnySlot |= Mouse.Touches(SlotBox(K));
				if (!OverAnySlot)
				{
					continue;   // Dropped elsewhere: stays where it was let go.
				}
				bool Placed = false;
				for (int K = 4; K >= 0 && !Placed; --K)
				{
					if (Mouse.Touches(SlotBox(K)) && !SlotTaken[K])
					{
						SlotTaken[K] = true;
						R.PX = SlotBox(K).X;
						R.PY = SlotBox(K).Y;
						Placed = true;
					}
				}
				if (!Placed)
				{
					R.PX = R.HomeX;
					R.PY = R.HomeY;
				}
			}
			if (Mouse.Touches(CheckButton))
			{
				CheckPuzzle();
			}
		}
	}

	void FSim::CheckPuzzle()
	{
		for (int I = 0; I < 5; ++I)
		{
			if (!FBox{Records[I].PX, Records[I].PY, 80, 80}.Touches(SlotBox(I)))
			{
				ResetPuzzle();
				return;
			}
		}
		ScreenState = EScreen::Win;
	}

	void FSim::BuildDrawList(std::vector<FDrawCmd>& Out) const
	{
		Out.clear();
		auto Full = [&](const char* Tex) { Out.push_back({Tex, 0, 0, ScreenW, ScreenH}); };

		switch (ScreenState)
		{
		case EScreen::Home:
			Full("splashPage");
			Out.push_back({"record", 760, 250.f + 105.f * MenuIndex, 40, 40});
			return;
		case EScreen::Instructions: Full("instruction-screen"); return;
		case EScreen::Paused: Full("pause_screen"); return;
		case EScreen::Died: Full("DeathScreen"); return;
		case EScreen::Win: Full("WinScreen"); return;
		case EScreen::Credits: Full("endCredits"); return;
		case EScreen::Playing: break;
		}

		if (bInPuzzle)
		{
			for (int K = 0; K < 5; ++K)
			{
				const FBox S = SlotBox(K);
				Out.push_back({"recordPlaceholder" + std::to_string(K + 1), S.X, S.Y, 80, 80});
			}
			Out.push_back({"checkButton", CheckButton.X, CheckButton.Y, 160, 53});
			for (int I = 0; I < 5; ++I)
			{
				Out.push_back({RecordTextures[I], Records[I].PX, Records[I].PY, 80, 80});
			}
			return;
		}

		Full("background");

		for (const FTile& T : Tiles)
		{
			const float X = T.TX * 40.f - CamX;
			const float Y = T.TY * 40.f - CamY;
			if (X > -40 && X < ScreenW && Y > -40 && Y < ScreenH)
			{
				Out.push_back({T.Texture, X, Y, 40, 40});
			}
		}

		for (int I = 0; I < 5; ++I)
		{
			if (!Records[I].Collected)
			{
				Out.push_back({RecordTextures[I], Records[I].WorldX - CamX, Records[I].WorldY - CamY, RecordSize, RecordSize});
			}
		}

		{
			const FFrame& F = PlayerFrames[Player.Anim.Frame];
			Out.push_back({F.Texture, Player.X - CamX, Player.Bottom - F.H - CamY, F.W, F.H, Player.Facing < 0});
		}
		if (Ghost.Active)
		{
			const FFrame& F = GhostFrames[Ghost.Anim.Frame];
			Out.push_back({F.Texture, Ghost.X - CamX, Ghost.Y - CamY, F.W, F.H});
		}
		if (Woman.Active)
		{
			const FFrame& F = WomanFrames[Woman.Anim.Frame];
			Out.push_back({F.Texture, Woman.X - CamX, Woman.Y - CamY, F.W, F.H});
		}
		if (Heli.Active)
		{
			const FFrame& F = HeliFrames[Heli.Anim.Frame];
			Out.push_back({F.Texture, Heli.X - CamX, Heli.Y - CamY, F.W, F.H});
		}
		for (const FBox& Fi : Fires)
		{
			Out.push_back({FireFrames[FireAnim.Frame].Texture, Fi.X - CamX, Fi.Y - CamY, 40, 40});
		}
		for (const FProjectile& B : Bullets)
		{
			Out.push_back({"red_projectile", B.X - CamX, B.Y - CamY, 20, 20, B.VX < 0});
		}
		for (const FProjectile& B : Bombs)
		{
			Out.push_back({"a-bomb", B.X - CamX, B.Y - CamY, 12, 25});
		}

		// HUD: hearts, then the records you're carrying.
		for (int I = 0; I < Player.Health; ++I)
		{
			Out.push_back({"heart", I * 20.f, 0, 20, 20});
		}
		for (int I = 0; I < 5; ++I)
		{
			if (Records[I].Collected)
			{
				Out.push_back({RecordTextures[I], 160.f + 40.f * I, 0, 20, 20});
			}
		}
	}
}
