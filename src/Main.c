#define SDL_MAIN_HANDLED
#include<SDL.h>
#include <stdio.h>
#include<GL/glew.h>
#include<stdio.h>
#include<string.h>
#include<assert.h>
#include"DrawUtils.h"
#include<dos.h>
#include <time.h>
#include <stdlib.h>
#include <fmod.h>
#include <fmod_errors.h>




// Set this to true to make the game loop exit.
char shouldExit = 0;

// The previous frame's keyboard state.
unsigned char kbPrevState[SDL_NUM_SCANCODES] = { 0 };

// The current frame's keyboard state.
const unsigned char* kbState = NULL;

// Position of the sprite.

// Texture for the sprite.

GLuint tile;
GLuint jumpWallTiles[9][5];
GLuint heart;

int mouseX, mouseY, mouseDeltaX, mouseDeltaY;
Uint32 mouseButtons;


// Size of the sprite.
int spriteSize[2];
int fireSize[2];
int univTileSize[2];
int backgroundSize[2];
int deathSize1[2];
int deathSize2[2];

int currentTrack = 0;
bool isGrounded = true;
bool jumpButtonPressed = false;
bool collectRecord = false;
bool bottomColl = false;
bool topColl = false;
bool rightColl = false;
bool leftColl = false;
int currentState = 1;
float velocityX = 0;
float velocityY = 0;
float gravity = 1.5;

FMOD_RESULT result;
FMOD_SOUND* recordMusic1;
FMOD_SOUND* recordMusic2;
FMOD_SOUND* recordMusic3;
FMOD_SOUND* recordMusic4;
FMOD_SOUND* recordMusic5;
FMOD_SOUND* orginalSong;
FMOD_SYSTEM* soundSystem;
FMOD_CHANNEL* bgChan;
FMOD_CHANNELINDEX mainChannel;
enum State {
	PLAYING,
	PAUSE,
	END,
	HOME,
	INSTRUCTIONS,
	ENDCREDITS,
	DIED,
	WIN
}gameState;


struct AABB {
	float x, y, w, h;
	bool right, left, bottom, up;
};

struct AABB recordCollision, mouseBox, recordCollision1, recordCollision2, recordCollision3, recordCollision4, recordCollision5, streetTileBox, platformBox, platformBox2, platformBox3, collisionBox1, subwayBox, lowerBuilding, checkButtonBox;
struct AABB platformBox4, platform5, platform6, platform7, platform8, platform9, platform10, levelBox, levelBox2, recordPlaceholder1, recordPlaceholder2, recordPlaceholder3, recordPlaceholder4, recordPlaceholder5;
typedef struct AnimFrameDef {
	int frameNum;
	float frameTime;
}AnimFrameDef;

typedef struct AnimDef {
	const char* name;
	AnimFrameDef frames[19];
	int numFrames;
}AnimDef;

typedef struct Bullet {
	GLuint filename;
	float xPosW;
	float yPosW;
	float xPosC;
	float yPosC;
	float initxPosW;
	float inityPosW;
	struct AABB bulletBox;
	int bulletSize[2];
	bool isVisible;
	bool collision;
}Bullet;

typedef struct AnimData {
	AnimDef* def;
	int curFrame;
	float timeToNextFrame;
	bool isPlaying;
} AnimData;

typedef struct {
	AnimData anim;
	/* pixel position in world*/
	float xPosW;
	float xPosWLast;
	float yPosW;
	float yPosWLast;
	/* velocity */
	float xVel;
	float yVel;
	float xPosC;
	float yPosC;
	int direction;
	int health;
	float invincibleTimer;
	struct AABB punchBox;
	struct AABB bodyBox;
	int stillSize[2];
	int runSize[2];
	int punchSize[2];
	int jumpSize[2];
	int bulletCount;
	float reloadCount;
	int recordCollectCount;
	bool isStill;
	bool isWalking;
	bool isPunch;
	bool isInvincible;
	bool isFiring;
} Player;

typedef struct {
	AnimData anim;
	float xPosW;
	float xPosWLast;
	float yPosW;
	float yPosWLast;
	float xPosC;
	float yPosC;
	int bulletCount;
	float reloadCount;
	int stillSize[2];
	int moveSize[2];
	int direction;
	float randStateTimer;
	bool isStill;
	bool isMoving;
	bool isFiring;
	bool isVisible;
} Helicopter;

typedef struct {
	int xPos;
	int yPos;
	/* defines the boundaries of the "inner box" the player
	* character pushes against before camera begins to move */
	int left;
	int right;
	int top;
	int bottom;
	int xScroll;
	int yScroll;
} Camera;

typedef struct {
	AnimData anim;
	float xPosW;
	float yPosW;
	float xPosC;
	float yPosC;
	int health;
	int direction;
	float randStateTimer;
	int maxPosW;
	int enemySize[2];
	int enemyLungeSize[2];
	int ghostIdle0[2];
	int ghostIdle1[2];
	int ghostIdle2[2];
	int ghostIdle3[2];
	struct AABB visionBox;
	struct AABB lungeBox;
	struct AABB bodyBox;
	bool isChasing;
	bool isWalking;
	bool isIdle;
	bool isVisible;
} Enemy;

typedef struct {
	AnimData anim;
	float xPosW;
	float yPosW;
	float xPosC;
	float yPosC;
	int health;
	int direction;
	int walkSize[2];
	int lureSize[2];
	int kissSize[2];
	int poseSize[2];
	int maxPosw;
	float randStateTimer;
	struct AABB visionBox;
	struct AABB kissBox;
	struct AABB bodyBox;
	bool isLure;
	bool isWalking;
	bool isKiss;
	bool isIdle;
	bool isVisible;
} Woman;

struct magicDisk {
	GLuint filename;
	int xPos;
	int yPos;
	int w;
	int h;
	bool isDrag;
	bool collision;
} record1, record2, record3, record4, record5, menuPlaceholder;
     
struct bgTile {
	float x, y;
	GLuint filename;
}streetTile[4][29];

typedef struct{
	AnimData anim;
	float x, y;
	struct AABB fireBox;
	bool collision;
	bool isVisible;
} FIRETILE;
Camera camera;
struct bgTile wallAsset[9][5];
struct bgTile buildingAsset[14][13];
struct bgTile platformAsset[8];
struct bgTile unTouchableArea[2][15];
struct bgTile subway[17][3];
struct bgTile bgArt[11];
struct Bullet bullet[1000];
struct Bullet bomb[1000];
struct bgTile level[60][15];
GLuint sprite[19];
GLuint enemysprite[15];
GLuint womanSprite[15];
GLuint helicopterSprite[4];
GLuint fireSprite[4];
GLuint background;
GLuint home_screen;
GLuint how_to_play_screen;
GLuint endOfCredits;
GLuint pauseScreen;
GLuint recordPlaceholder[5];
GLuint checkButton;
GLuint deathScreen;
GLuint winScreen;
Player player;
Enemy ghost;
Woman woman;
Helicopter helicopter;
FIRETILE fireTile[20];
bool isSongChange;
bool isTaken1;
bool isTaken2;
bool isTaken3;
bool isTaken4;
bool isTaken5;
int currentSong;
int prevSong;
int placeholderSize[2];
int checkButtonSize[2];

void resetRecordPos();
void assignAssets()
{
	srand(time(NULL));
	glDrawSprite(record1.filename, 0, 0, univTileSize[0] * 2, univTileSize[1] * 2);
	
	isTaken1 = false;
	isTaken2 = false;
	isTaken3 = false;
	isTaken4 = false;
	isTaken5 = false;

	resetRecordPos();
	mouseBox.h = 20;
	mouseBox.w = 20;

	checkButtonBox.w = 160;
	checkButtonBox.h = 63;

	home_screen = glTexImageTGAFile("assets/splashPage.tga", &backgroundSize[0], &backgroundSize[1]);
	how_to_play_screen = glTexImageTGAFile("assets/instruction-screen.tga", &backgroundSize[0], &backgroundSize[1]);
	background = glTexImageTGAFile("assets/background.tga", &backgroundSize[0], &backgroundSize[1]);
	heart = glTexImageTGAFile("assets/heart.tga", &univTileSize[0], &univTileSize[1]);
	menuPlaceholder.filename = glTexImageTGAFile("assets/record.tga", &univTileSize[0], &univTileSize[1]);
	endOfCredits = glTexImageTGAFile("assets/endCredits.tga", &backgroundSize[0], &backgroundSize[1]);
	pauseScreen = glTexImageTGAFile("assets/pause_screen.tga", &backgroundSize[0], &backgroundSize[1]);
	checkButton = glTexImageTGAFile("assets/checkButton.tga", &checkButtonSize[0], &checkButtonSize[1]);
	winScreen = glTexImageTGAFile("assets/WinScreen.tga", &backgroundSize[0], &backgroundSize[1]);
	deathScreen = glTexImageTGAFile("assets/DeathScreen.tga", &backgroundSize[0], &backgroundSize[1]);
	recordPlaceholder[0] = glTexImageTGAFile("assets/recordPlaceholder1.tga", &placeholderSize[0], &placeholderSize[1]);
	recordPlaceholder[1] = glTexImageTGAFile("assets/recordPlaceholder2.tga", &placeholderSize[0], &placeholderSize[1]);
	recordPlaceholder[2] = glTexImageTGAFile("assets/recordPlaceholder3.tga", &placeholderSize[0], &placeholderSize[1]);
	recordPlaceholder[3] = glTexImageTGAFile("assets/recordPlaceholder4.tga", &placeholderSize[0], &placeholderSize[1]);
	recordPlaceholder[4] = glTexImageTGAFile("assets/recordPlaceholder5.tga", &placeholderSize[0], &placeholderSize[1]);

	for (int i = 0; i < 1000; i++)
	{
		bullet[i].filename = glTexImageTGAFile("assets/red_projectile.tga", &bullet[i].bulletSize[0], &bullet[i].bulletSize[1]);
	}
	recordPlaceholder1.h = 80;
	recordPlaceholder1.w = 80;
	recordPlaceholder1.x = 2560;
	recordPlaceholder1.y = 300;

	recordPlaceholder2.h = 80;
	recordPlaceholder2.w = 80;
	recordPlaceholder2.x = 2660;
	recordPlaceholder2.y = 300;

	recordPlaceholder3.h = 80;
	recordPlaceholder3.w = 80;
	recordPlaceholder3.x = 2760;
	recordPlaceholder3.y = 300;

	recordPlaceholder4.h = 80;
	recordPlaceholder4.w = 80;
	recordPlaceholder4.x = 2860;
	recordPlaceholder4.y = 300;

	recordPlaceholder5.h = 80;
	recordPlaceholder5.w = 80;
	recordPlaceholder5.x = 2960;
	recordPlaceholder5.y = 300;

	result = FMOD_Channel_SetVolume(bgChan, 1.0);
	for (int x = 0; x < 60; x++)
	{
		for (int y = 0; y < 15; y++)
		{
			//wall1
			if ((x >= 0 && x <= 8) && (y >= 8 && y <= 12))
			{
				const char fileName[50] = "";
				sprintf(fileName, "assets/jumpWall[%d][%d].tga", x, y - 8);
				level[x][y].filename = glTexImageTGAFile(fileName, (int)&univTileSize[0], (int)&univTileSize[1]); //wallAsset[x][y - 8].filename;
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}
			//wall2
			if ((x >= 9 && x <= 17) && (y >= 8 && y <= 12))
			{
				const char fileName[50] = "";
				sprintf(fileName, "assets/jumpWall[%d][%d].tga", x - 9, y - 8);
				level[x][y].filename = glTexImageTGAFile(fileName, (int)&univTileSize[0], (int)&univTileSize[1]); //wallAsset[x - 9][y - 8].filename;
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}
			//wall3
			if ((x >= 18 && x <= 26) && (y >= 8 && y <= 12))
			{
				const char fileName[50] = "";
				sprintf(fileName, "assets/jumpWall[%d][%d].tga", x - 18, y - 8);
				level[x][y].filename = glTexImageTGAFile(fileName, (int)&univTileSize[0], (int)&univTileSize[1]); //wallAsset[x - 18][y - 8].filename;
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}
			//building
			if ((x >= 27 && x <= 40) && (y >= 2 && y <= 14))
			{
				const char fileName[50] = "";
				sprintf(fileName, "assets/building[%d][%d].tga", x - 27, y - 2);
				level[x][y].filename = glTexImageTGAFile(fileName, (int)&univTileSize[0], (int)&univTileSize[1]);
				level[x][y].x = (int) ( x * 40 - camera.xPos);
				level[x][y].y =(int) (y * 40 - camera.yPos);
			}

			//street
			if ((x >= 0 && x < 27) && (y >= 13 && y <= 14))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", (int)&univTileSize[0], (int)&univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			//subway
			if ((x >= 41 && x <= 57) && (y >= 13 && y <= 14))
			{
				const char fileName[50] = "";
				sprintf(fileName, "assets/subway[%d][%d].tga", x - 41, y - 13);
				level[x][y].filename = glTexImageTGAFile(fileName, &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 8 && x <= 15) && (y == 7))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 27 && x <= 40) && (y == 7))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 0 && x <= 3) && (y == 2))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 17 && x <= 19) && (y == 2))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 27 && x <= 31) && (y == 0))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 36 && x <= 40) && (y == 0))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 57 && x <= 59) && (y == 8))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 46 && x <= 49) && (y == 8))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 50 && x <= 54) && (y == 3))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}

			if ((x >= 58 && x <= 59) && (y >= 13 && y <= 14))
			{
				level[x][y].filename = glTexImageTGAFile("assets/streetTile.tga", &univTileSize[0], &univTileSize[1]);
				level[x][y].x = x * 40 - camera.xPos;
				level[x][y].y = y * 40 - camera.yPos;
			}
		}
	}
	record1.filename = glTexImageTGAFile("assets/record.tga", &univTileSize[0], &univTileSize[1]);
	record2.filename = glTexImageTGAFile("assets/record2.tga", &univTileSize[0], &univTileSize[1]);
	record3.filename = glTexImageTGAFile("assets/record3.tga", &univTileSize[0], &univTileSize[1]);
	record4.filename = glTexImageTGAFile("assets/record4.tga", &univTileSize[0], &univTileSize[1]);
	record5.filename = glTexImageTGAFile("assets/record5.tga", &univTileSize[0], &univTileSize[1]);

	for (int x = 0; x < 17; x++)
	{
		for (int y = 0; y < 3; y++)
		{
			const char fileName[50] = "";
			sprintf(fileName, "assets/subway[%d][%d].tga", x, y);
			subway[x][y].filename = glTexImageTGAFile(fileName, &univTileSize[0], &univTileSize[1]);
		}
	}
	
	int check = 0;
	int version = 0;
	result = FMOD_System_Create(&soundSystem);
	if (result != FMOD_OK) {
		printf("FMOD  error creating soundSystem %s\n", FMOD_ErrorString(result));

	}
	
	// Initalize FMOD with up to 100 sounds playing at once
	result = FMOD_System_Init(soundSystem, 6, FMOD_INIT_NORMAL, NULL);
	if (result != FMOD_OK) {
		printf("FMOD  error init soundSystem %s\n", FMOD_ErrorString(result));

	}
	FMOD_Channel_SetLoopCount(bgChan, 3);
	mainChannel = 0;
	//FMOD_Channel_SetLoopCount(bgChan, -1);
	result = FMOD_System_CreateStream(soundSystem, "assets/BLONDIE  RAPTURE-[AudioTrimmer.com].mp3", FMOD_DEFAULT, 0, &recordMusic1);
	if (result != FMOD_OK) {
		printf("FMOD  error loading song1! %s\n", FMOD_ErrorString(result));

	}
	result = FMOD_System_CreateStream(soundSystem, "assets/Another One Bites the Dust - Queen-[AudioTrimmer.com].mp3", FMOD_DEFAULT, 0, &recordMusic2);
	if (result != FMOD_OK) {
		printf("FMOD  error loading song2! %s\n", FMOD_ErrorString(result));

	}
	result = FMOD_System_CreateStream(soundSystem, "assets/Grandmaster Flash  The Furious 5 - The Birthday Party-[AudioTrimmer.com].mp3", FMOD_DEFAULT, 0, &recordMusic3);
	if (result != FMOD_OK) {
		printf("FMOD  error loading song3! %s\n", FMOD_ErrorString(result));

	}
	result = FMOD_System_CreateStream(soundSystem, "assets/Sugarhill gang - 8th wonder-[AudioTrimmer.com].mp3", FMOD_DEFAULT, 0, &recordMusic4);
	if (result != FMOD_OK) {
		printf("FMOD  error loading song4! %s\n", FMOD_ErrorString(result));

	}
	result = FMOD_System_CreateStream(soundSystem, "assets/Chic - Good Times (Atlantic Records 1979)-[AudioTrimmer.com].mp3", FMOD_DEFAULT, 0, &recordMusic5);
	if (result != FMOD_OK) {
		printf("FMOD  error loading song5! %s\n", FMOD_ErrorString(result));

	}
	result = FMOD_System_CreateStream(soundSystem, "assets/The Adventures Of Grandmaster Flash On The Wheels Of Steel (Long Version).mp3", FMOD_DEFAULT, 0, &orginalSong);
	if (result != FMOD_OK) {
		printf("FMOD  error loading original Song! %s\n", FMOD_ErrorString(result));

	}
	
}

bool AABBIntersect(struct AABB box1, struct AABB box2)
{
	// box1 to the right

	if (box1.x > box2.x + box2.w) {
		return false;
	}
	// box1 to the left
	if (box1.x + box1.w < box2.x) {
		return false;
	}
	// box1 below
	if (box1.y > box2.y + box2.h) {
		return false;
	}
	// box1 above
	if (box1.y + box1.h < box2.y) {
		return false;
	}
	return true;
}

bool platformCollision(struct AABB box1, struct AABB box2, float deltaTime)
{
	float projectedPosY;
	float projectedPosX;
	float projectedPosUp;
	float projectedPosRight;
	float projectedPosLeft;
	projectedPosY = player.yPosW - player.yVel * deltaTime * 40;
	projectedPosUp = player.yPosW + player.bodyBox.h - player.yVel  * deltaTime * 40;
	projectedPosRight = player.xPosW + player.bodyBox.w + player.xVel;
	projectedPosLeft = player.xPosW + player.xVel;
	if (box1.x > box2.x + box2.w) {
		if (projectedPosRight >= box2.x && projectedPosRight < box2.x + box2.w)
		{
			box2.right = true;
		}
		return false;
	}
	// box1 to the left0
	if (box1.x + box1.w < box2.x) {
		if (projectedPosLeft > box2.x && projectedPosLeft <= box2.x + box2.w)
		{
			box2.left = true;
		}
		return false;
	}
	if (box1.y + box1.h < box2.y)
	{
		if (projectedPosUp >= box2.y && projectedPosUp < box2.y + box2.h)
		{
			box2.up = true;
		}
		return false;
	}

	if (box1.y > box2.y + box2.h) {
		if (projectedPosY <= box2.y + box2.h)
		{
			bottomColl = true;
		}
		return false;
	}

	return true;
}

void updateEnemyBox()
{
	switch (woman.anim.curFrame)
	{
	case 0: woman.bodyBox.w = woman.walkSize[0] * 2; woman.bodyBox.h = woman.walkSize[1] * 2; break;
	case 1: woman.bodyBox.w = woman.walkSize[0] * 2; woman.bodyBox.h = woman.walkSize[1] * 2; break;
	case 2: woman.bodyBox.w = woman.walkSize[0] * 2; woman.bodyBox.h = woman.walkSize[1] * 2; break;
	case 3: woman.bodyBox.w = woman.walkSize[0] * 2; woman.bodyBox.h = woman.walkSize[1] * 2; break;
	case 4: woman.bodyBox.w = woman.lureSize[0] * 2; woman.bodyBox.h = woman.lureSize[1] * 2; break;
	case 5: woman.bodyBox.w = woman.kissSize[0] * 2; woman.bodyBox.h = woman.kissSize[1] * 2; break;
	case 6: woman.bodyBox.w = woman.poseSize[0] * 2; woman.bodyBox.h = woman.poseSize[1] * 2; break;
	case 7: woman.bodyBox.w = woman.walkSize[0] * 2; woman.bodyBox.h = woman.walkSize[1] * 2; break;
	}

	switch (ghost.anim.curFrame)
	{
	case 0: ghost.bodyBox.w = ghost.enemySize[0] * 2; ghost.bodyBox.h = ghost.enemySize[1] * 2; break;
	case 1: ghost.bodyBox.w = ghost.enemySize[0] * 2; ghost.bodyBox.h = ghost.enemySize[1] * 2; break;
	case 2: ghost.bodyBox.w = ghost.enemyLungeSize[0] * 2; ghost.bodyBox.h = ghost.enemyLungeSize[1] * 2; break;
	case 3: ghost.bodyBox.w = ghost.ghostIdle0[0] * 2; ghost.bodyBox.h = ghost.ghostIdle0[1] * 2; break;
	case 4: ghost.bodyBox.w = ghost.ghostIdle1[0] * 2; ghost.bodyBox.h = ghost.ghostIdle1[1] * 2; break;
	case 5: ghost.bodyBox.w = ghost.ghostIdle2[0] * 2; ghost.bodyBox.h = ghost.ghostIdle2[1] * 2; break;
	case 6: ghost.bodyBox.w = ghost.ghostIdle3[0] * 2; ghost.bodyBox.h = ghost.ghostIdle3[1] * 2; break;
	}

	ghost.bodyBox.x = ghost.xPosW - camera.xPos;
	ghost.bodyBox.y = ghost.yPosW - camera.yPos;
	ghost.visionBox.h = ghost.bodyBox.h;
	ghost.visionBox.w = 200;

	if (ghost.direction == 0)
	{
		ghost.visionBox.x = ghost.xPosW - 200 - camera.xPos;
		ghost.visionBox.y = ghost.yPosW - camera.yPos;
		ghost.lungeBox.h = 0;
		ghost.lungeBox.w = 0;
	}
	else
	{
		ghost.visionBox.x = ghost.xPosW - camera.xPos + ghost.bodyBox.w;
		ghost.visionBox.y = ghost.yPosW - camera.yPos;
		ghost.visionBox.w = 200;
	}

	if (woman.direction == 0)
	{
		woman.visionBox.x = woman.xPosW - 240 - camera.xPos;
		woman.visionBox.y = woman.yPosW - camera.yPos;
		woman.visionBox.w = 40;
		woman.visionBox.h = 80;
	}
	
	woman.bodyBox.x = woman.xPosW - camera.xPos;
	woman.bodyBox.y = woman.yPosW - camera.yPos;
}
void womanState(float deltaTime)
{
	if (camera.left == 800)
	{
		woman.isVisible = true;

		if (woman.isLure)
		{
			if (player.xPosW - camera.xPos > woman.xPosW - camera.xPos)
			{
				player.xVel = deltaTime * 10;
				player.direction = 1;
			}
			woman.isWalking = false;
			woman.isIdle = false;
			woman.isKiss = false;
		}
		else
		{

			double r = rand() % 2;
			if (woman.randStateTimer == 0)
			{
				if (r == 1)
				{
					woman.isWalking = true;
					woman.isIdle = false;
				}
				else
				{
					woman.isWalking = false;
					woman.isIdle = true;
				}
				woman.randStateTimer += deltaTime * 2;
			}
			else
			{
				if (woman.randStateTimer < 10)
				{
					if (woman.isWalking)
					{
						if (woman.direction == 0)
						{
							woman.xPosW += -deltaTime * 50;
						}
						else
						{
							woman.xPosW += deltaTime * 50;
						}
					}
					woman.randStateTimer += deltaTime * 2;
				}
				else
				{
					woman.randStateTimer = 0;
				}
			}
		}
	}
	else
	{
		woman.isLure = false;
		woman.isIdle = true;
		woman.isWalking = false;
		woman.isVisible = false;
		return;
	}	
}

void ghostState(float deltaTime)
{
	if (player.xPosW > ghost.maxPosW)
	{
		ghost.isVisible = true;
	}
	if (!ghost.isVisible) {
		return;
	}
	if (ghost.isChasing)
	{
		if (player.xPosW - camera.xPos > ghost.xPosW - camera.xPos)
		{
			ghost.xPosW += deltaTime * 140;
		}
		else if (player.xPosW - camera.xPos < ghost.xPosW - camera.xPos)
		{
			ghost.xPosW += -deltaTime * 140;
		}
	}
	else
	{
		double r = rand() % 2;
		if (ghost.randStateTimer == 0)
		{
			if (r == 1)
			{
				ghost.isWalking = true;
				ghost.isIdle = false;
			}
			else
			{
				ghost.isWalking = false;
				ghost.isIdle = true;
			}
			ghost.randStateTimer += deltaTime * 2;
		}
		else
		{
			if (ghost.randStateTimer < 10)
			{
				if (ghost.isWalking)
				{
					//facing left
					if (ghost.direction == 0)
					{
						ghost.xPosW += -deltaTime * 120;
					}
					else
					{
						ghost.xPosW += deltaTime * 120;
					}
				}
				ghost.randStateTimer += deltaTime * 2;
			}
			else
			{
				ghost.randStateTimer = 0;
			}
		}
	}
}

void helicopterState(float deltaTime)
{
	if (player.xPosW >= 1600 && player.xPosW <= 2400)
	{
		helicopter.isVisible = true;
	}
	else
	{
		helicopter.isVisible = false;
	}

	if (!helicopter.isVisible) {
		return;
	}
		double r = rand() % 3;
		if (helicopter.randStateTimer == 0)
		{
			if (r == 1)
			{
				helicopter.isMoving = true;
				helicopter.isStill = false;
				helicopter.isFiring = false;
			}
			else if (r == 2)
			{
				helicopter.isMoving = false;
				helicopter.isStill = false;
				helicopter.isFiring = true;
			}
			else
			{
				helicopter.isMoving = false;
				helicopter.isStill = true;
				helicopter.isFiring = false;
			}
			helicopter.randStateTimer += deltaTime * 4;
		}
		else
		{
			if (helicopter.randStateTimer < 10)
			{
				if (helicopter.isMoving)
				{
					//facing left
					if (helicopter.direction == 0)
					{
						helicopter.xPosW += -deltaTime * 75;
					}
					else
					{
						helicopter.xPosW += deltaTime * 75;
					}
				}
				if (helicopter.isFiring)
				{
					bomb[helicopter.bulletCount].filename = glTexImageTGAFile("assets/a-bomb.tga", &bomb[helicopter.bulletCount].bulletSize[0], &bomb[helicopter.bulletCount].bulletSize[1]);
					bomb[helicopter.bulletCount].xPosW = helicopter.xPosW + helicopter.stillSize[0] / 2;
					bomb[helicopter.bulletCount].yPosW = helicopter.yPosW + helicopter.stillSize[1];
					bomb[helicopter.bulletCount].isVisible = true;
					helicopter.bulletCount++;
					helicopter.isFiring = false;
				}
				helicopter.randStateTimer += deltaTime * 4;
			}
			else
			{
				helicopter.randStateTimer = 0;
			}
		}
}
void updateBomb(float deltaTime)
{
	if (helicopter.isVisible)
	{
		for (int x = 0; x < helicopter.bulletCount; x++)
		{
			if (bomb[x].isVisible)
			{
				bomb[x].yPosW += deltaTime * 120;
				bomb[x].bulletBox.h = 20;
				bomb[x].bulletBox.w = 20;
				bomb[x].bulletBox.x = bomb[x].xPosW - camera.xPos;
				bomb[x].bulletBox.y = bomb[x].yPosW - camera.yPos;
			}
			platform9.y = 320 - camera.yPos;
			platform8.y = 320 - camera.yPos;
			platform10.y = 120 - camera.yPos;
			bool playerCollision = AABBIntersect(bomb[x].bulletBox, player.bodyBox);
			bool subwayCollision = AABBIntersect(bomb[x].bulletBox, subwayBox);
			bool platformCollision = AABBIntersect(bomb[x].bulletBox, platform8);
			bool platformCollision2 = AABBIntersect(bomb[x].bulletBox, platform9);
			bool platformCollision3 = AABBIntersect(bomb[x].bulletBox, platform10);
			if (playerCollision && bomb[x].isVisible && !player.isInvincible)
			{
				if (player.health < 0)
				{
					player.health = 0;
				}
				else
				{
					player.health--;
				}

				player.isInvincible = true;
				player.invincibleTimer = 0;
				bomb[x].isVisible = false;
			}
			else if (subwayCollision | platformCollision | platformCollision2 | platformCollision3)
			{
				bomb[x].isVisible = false;
			}
		}
	}
	else
	{
		for (int x = 0; x < helicopter.bulletCount; x++)
		{
			bomb[x].isVisible = false;
		}
	}
}
void updateBullet(float deltaTime)
{
	for (int x = 0; x < player.bulletCount; x++)
	{
		if (bullet[x].isVisible)
		{
			bullet[x].xPosW += deltaTime * 200;
			bullet[x].bulletBox.h = 40;
			bullet[x].bulletBox.w = 40;
			bullet[x].bulletBox.x = bullet[x].xPosW - camera.xPos;
			bullet[x].bulletBox.y = bullet[x].yPosW - camera.yPos;

			bool womanCollision = AABBIntersect(bullet[x].bulletBox, woman.bodyBox);
			bool ghostCollision = AABBIntersect(bullet[x].bulletBox, ghost.bodyBox);
			bool lowerBuildingCollision = AABBIntersect(bullet[x].bulletBox, lowerBuilding);
			bool platformCollision1 = AABBIntersect(bullet[x].bulletBox, platformBox);
			bool platformCollision2 = AABBIntersect(bullet[x].bulletBox, platformBox2);
			bool platformIntersect5 = platformCollision(player.bodyBox, platform5, deltaTime);
			bool platformIntersect6 = platformCollision(player.bodyBox, platform6, deltaTime);
			bool platformIntersect7 = platformCollision(player.bodyBox, platform7, deltaTime);
			bool platformIntersect8 = platformCollision(player.bodyBox, platform8, deltaTime);
			bool platformIntersect9 = platformCollision(player.bodyBox, platform9, deltaTime);
			bool platformIntersect10 = platformCollision(player.bodyBox, platform10, deltaTime);
			if (womanCollision && woman.isVisible)
			{
				woman.health--;
				bullet[x].isVisible = false;
			}
			else if (ghostCollision && ghost.isVisible)
			{
				ghost.health--;
				bullet[x].isVisible = false;
			}
			else if (lowerBuildingCollision | platformCollision1 | platformCollision2 | platformIntersect5 | platformIntersect6 | platformIntersect7 | platformIntersect8 | platformIntersect9 | platformIntersect10)
			{
				bullet[x].isVisible = false;
			}
		}
	}
}
void resetRecordPos()
{
	recordCollision1.w = 80;
	recordCollision1.h = 80;

	recordCollision2.w = 80;
	recordCollision2.h = 80;

	recordCollision3.w = 80;
	recordCollision3.h = 80;

	recordCollision4.w = 80;
	recordCollision4.h = 80;

	recordCollision5.w = 80;
	recordCollision5.h = 80;

	recordCollision1.x = 0;
	recordCollision1.y = 130;
	record1.xPos = 0;
	record1.yPos = 130;

	recordCollision2.x = 0;
	recordCollision2.y = 490;
	record2.xPos = 0;
	record2.yPos = 490;

	recordCollision3.x = 0;
	recordCollision3.y = 250;
	record3.xPos = 0;
	record3.yPos = 250;

	recordCollision4.x = 0;
	recordCollision4.y = 0;
	record4.xPos = 0;
	record4.yPos = 0;

	recordCollision5.x = 0;
	recordCollision5.y = 370;
	record5.xPos = 0;
	record5.yPos = 370;

	isTaken1 = false;
	isTaken2 = false;
	isTaken3 = false;
	isTaken4 = false;
	isTaken5 = false;
}
void checkRecordPosition()
{
	if (AABBIntersect(recordCollision1, recordPlaceholder1) && AABBIntersect(recordCollision2, recordPlaceholder2) && AABBIntersect(recordCollision3, recordPlaceholder3) && AABBIntersect(recordCollision4, recordPlaceholder4) && AABBIntersect(recordCollision5, recordPlaceholder5))
	{
		gameState = WIN;
	}
	else
	{
		resetRecordPos();
	}
}
void update(float deltaTime)
{
	if (!player.isFiring && player.reloadCount < 5)
	{
		player.reloadCount++;
	}
	else
	{
		player.reloadCount = 0;
		player.isFiring = true;
	}
	if (isGrounded)
	{
		player.yVel = 0;
	}
	if (isGrounded && jumpButtonPressed)
	{
		player.yVel = 30;
		jumpButtonPressed = false;
		isGrounded = false;
	}
	player.yPosW = player.yPosW - player.yVel * deltaTime * 40;
	player.yVel = player.yVel - gravity * deltaTime * 40;

	if (player.yVel < -20)
	{
		player.yVel = -20;
	}
	if (player.yVel > 80)
	{
		player.yVel = 80;
	}
	if (player.direction == 4 && player.yVel < 0)
	{
		player.direction = 7;
	}
	else if (player.direction == 5 && player.yVel < 0)
	{
		player.direction = 6;
	}
	else if (player.direction == 2 && player.yVel < 0)
	{
		player.direction = 3;
	}

	player.xPosW += player.xVel;

	player.bodyBox.x = player.xPosW - camera.xPos; //the player position before camera update x
	player.bodyBox.y = player.yPosW - camera.yPos; //the player position before camera update y

	player.punchBox.x = player.xPosC + player.bodyBox.w;
	player.punchBox.y = player.yPosC + 30;

	//update playerBodybox size depending on which state it is in
	switch (player.anim.curFrame)
	{
		case 0: player.bodyBox.w = player.stillSize[0] * 2; player.bodyBox.h = player.stillSize[1] * 2; break;
		case 1:  player.bodyBox.w = player.stillSize[0] * 2; player.bodyBox.h = player.stillSize[1] * 2; break;
		case 2:  player.bodyBox.w = player.runSize[0] * 2; player.bodyBox.h = player.runSize[1] * 2; break;
		case 3:  player.bodyBox.w = player.runSize[0] * 2; player.bodyBox.h = player.runSize[1] * 2; break;
		case 4:  player.bodyBox.w = player.runSize[0] * 2; player.bodyBox.h = player.runSize[1] * 2; break;
		case 5:  player.bodyBox.w = player.runSize[0] * 2; player.bodyBox.h = player.runSize[1] * 2; break;
		case 6:  player.bodyBox.w = player.jumpSize[0] * 2; player.bodyBox.h = player.jumpSize[1] * 2; break;
		case 7:  player.bodyBox.w = player.punchSize[0] * 2; player.bodyBox.h = player.punchSize[1] * 2; break;
	}

	bool ghostFindPlayer = AABBIntersect(ghost.visionBox, player.bodyBox);
	bool womanFindPlayer = AABBIntersect(woman.visionBox, player.bodyBox);

	if (ghostFindPlayer && !player.isInvincible)
	{
		ghost.isChasing = true;
		ghost.isWalking = false;
		ghost.isIdle = false;
	}
	else if (player.isInvincible)
	{
		ghost.isChasing = false;
	}
	else
	{
		ghost.isChasing = false;
	}


	if (womanFindPlayer && !player.isInvincible && woman.isVisible && isGrounded && player.xPosW > 1080)
	{
		woman.isLure = true;
		woman.isIdle = false;
		woman.isKiss = false;
		woman.isWalking = false;
	}
	else
	{
		woman.isLure = false;
	}

	if (woman.isLure && player.xPosW > camera.left)
	{
		player.xPosW += 1;
	}

	ghostState(deltaTime);
	womanState(deltaTime);
	helicopterState(deltaTime);


	updateEnemyBox();
	if (ghost.health <= 0)
	{
		ghost.isVisible = false;
	}

	if (woman.health <= 0)
	{
		woman.isVisible = false;
	}
	if (player.health > 0)
	{
		bool enemyCollision = AABBIntersect(player.bodyBox, ghost.bodyBox);
		bool punchCollision = AABBIntersect(player.bodyBox, ghost.bodyBox);
		bool womanCollision = AABBIntersect(player.bodyBox, woman.bodyBox);
		bool womanPunchCollision = AABBIntersect(player.punchBox, woman.bodyBox);
		bool ghostPunchCollision = AABBIntersect(player.punchBox, ghost.bodyBox);
		if (player.isPunch && ghostPunchCollision && ghost.isVisible)
		{
			ghost.health--;
		}
		else if ((player.direction == 3 | player.direction == 6 | player.direction == 7) && enemyCollision && ghost.isVisible)
		{
			ghost.health--;
		}
		else if (enemyCollision && !player.isInvincible && ghost.isVisible)
		{
			if (record1.collision)
			{
				record1.collision = false;
			}
			if (player.health < 0)
			{
				player.health = 0;
			}
			else
			{
				player.health--;
			}
			player.isInvincible = true;
			player.invincibleTimer = 0;
		}

		if (player.isPunch && womanPunchCollision && woman.isVisible)
		{
			woman.isLure = false;
			woman.health -= 5;
		}
		else if ((player.direction == 3 | player.direction == 6 | player.direction == 7) && womanCollision && woman.isVisible)
		{
			woman.health -= 10;
		}
		else if (womanCollision && !player.isInvincible && woman.isVisible)
		{
			if ((record2.collision | record3.collision))
			{
				if (record2.collision)
				{
					record2.collision = false;
				}
				else if (record3.collision)
				{
					record3.collision = false;
				}
			}
			woman.isKiss = true;
			player.isInvincible = true;
			player.invincibleTimer = 0;
			if (player.health < 0)
			{
				player.health = 0;
			}
			else
			{
				player.health--;
			}
		}

		if ((fireTile[0].collision | fireTile[1].collision | fireTile[2].collision | fireTile[3].collision | fireTile[4].collision | fireTile[5].collision | fireTile[6].collision | fireTile[7].collision | fireTile[8].collision | fireTile[9].collision | fireTile[10].collision | fireTile[11].collision) && !player.isInvincible)
		{
			player.isInvincible = true;
			if (player.health < 0)
			{
				player.health = 0;
			}
			else
			{
				player.health--;
			}
			player.invincibleTimer = 0;
		}

		if (player.isInvincible && player.invincibleTimer < 5)
		{
			player.invincibleTimer += deltaTime;
		}
		else
		{
			player.isInvincible = false;
		}
	}
	platform5.w = 120;
	platform5.h = 40;
	platform5.x = 680 - camera.xPos;
	platform5.y = 80 - camera.yPos;

	platform6.w = 200;
	platform6.h = 40;
	platform6.x = 1080 - camera.xPos;
	platform6.y = 0 - camera.yPos;

	platform7.w = 200;
	platform7.h = 40;
	platform7.x = 1440 - camera.xPos;
	platform7.y = 0 - camera.yPos;

	platform8.w = 120;
	platform8.h = 40;
	platform8.x = 1840 - camera.xPos;
	platform8.y = 320 - camera.yPos;

	platform9.w = 120;
	platform9.h = 40;
	platform9.x = 2280 - camera.xPos;
	platform9.y = 320 - camera.yPos;

	platform10.w = 200;
	platform10.h = 40;
	platform10.x = 2000 - camera.xPos;
	platform10.y = 120 - camera.yPos;

	streetTileBox.x = 0 - camera.xPos; //street position before camera update x
	streetTileBox.y = 520 - camera.yPos; //street position before camera update y

	platformBox.x = 320 - camera.xPos; //platform position before camera update x
	platformBox.y = 280 - camera.yPos; //platform position before camera update y

	platformBox2.x = streetTileBox.w - 40 - camera.xPos;
	platformBox2.y = 280 - camera.yPos;

	platformBox3.x = streetTileBox.w + 240 - camera.xPos;
	platformBox3.y = 280 - camera.yPos;

	subwayBox.x = 1080 + 560 - camera.xPos;
	subwayBox.y = 520 - camera.yPos;

	platformBox4.x = 0 - camera.xPos;
	platformBox4.y = 80 - camera.yPos;

	fireTile[0].fireBox.x = 560 - camera.xPos;
	fireTile[0].fireBox.y = 240 - camera.yPos;

	fireTile[1].fireBox.x = 0 - camera.xPos;
	fireTile[1].fireBox.y = 40 - camera.yPos;

	fireTile[2].fireBox.x = 40 - camera.xPos;
	fireTile[2].fireBox.y = 40 - camera.yPos;

	fireTile[3].fireBox.x = 760 - camera.xPos;
	fireTile[3].fireBox.y = 40 - camera.yPos;

	fireTile[4].fireBox.x = 1160 - camera.xPos;
	fireTile[4].fireBox.y = 0 - camera.yPos;

	fireTile[5].fireBox.x = 1200 - camera.xPos;
	fireTile[5].fireBox.y = 0 - camera.yPos;

	fireTile[6].fireBox.x = 1240 - camera.xPos;
	fireTile[6].fireBox.y = 0 - camera.yPos;

	fireTile[7].fireBox.x = 1520 - camera.xPos;
	fireTile[7].fireBox.y = 0 - camera.yPos;

	fireTile[8].fireBox.x = 1560 - camera.xPos;
	fireTile[8].fireBox.y = 0 - camera.yPos;

	fireTile[9].fireBox.x = 2360 - camera.xPos;
	fireTile[9].fireBox.y = 280 - camera.yPos;

	fireTile[10].fireBox.x = 1840 - camera.xPos;
	fireTile[10].fireBox.y = 280 - camera.yPos;

	fireTile[11].fireBox.x = 2080 - camera.xPos;
	fireTile[11].fireBox.y = 80 - camera.yPos;

	bool streetIntersect = AABBIntersect(player.bodyBox, streetTileBox);
	bool groundLevelStop = AABBIntersect(player.bodyBox, collisionBox1);
	bool platformIntersect = platformCollision(player.bodyBox, platformBox, deltaTime);
	bool platformIntersect2 = platformCollision(player.bodyBox, platformBox2, deltaTime);
	bool platformIntersect3 = platformCollision(player.bodyBox, platformBox3, deltaTime);
	bool platformIntersect4 = platformCollision(player.bodyBox, platformBox4, deltaTime);
	bool platformIntersect5 = platformCollision(player.bodyBox, platform5, deltaTime);
	bool platformIntersect6 = platformCollision(player.bodyBox, platform6, deltaTime);
	bool platformIntersect7 = platformCollision(player.bodyBox, platform7, deltaTime);
	bool platformIntersect8 = platformCollision(player.bodyBox, platform8, deltaTime);
	bool platformIntersect9 = platformCollision(player.bodyBox, platform9, deltaTime);
	bool platformIntersect10 = platformCollision(player.bodyBox, platform10, deltaTime);
	bool subwayIntersect = platformCollision(player.bodyBox, subwayBox, deltaTime);


	fireTile[0].x = 560 - camera.xPos;
	fireTile[0].y = 240 - camera.yPos;
	fireTile[1].x = 0 - camera.xPos;
	fireTile[1].y = 40 - camera.yPos;
	fireTile[2].x = 40 - camera.xPos;
	fireTile[2].y = 40 - camera.yPos;
	fireTile[3].x = 760 - camera.xPos;
	fireTile[3].y = 40 - camera.yPos;
	fireTile[4].x = 1160 - camera.xPos;
	fireTile[4].y = -40 - camera.yPos;
	fireTile[5].x = 1200 - camera.xPos;
	fireTile[5].y = -40 - camera.yPos;
	fireTile[6].x = 1240 - camera.xPos;
	fireTile[6].y = -40 - camera.yPos;
	fireTile[7].x = 1520 - camera.xPos;
	fireTile[7].y = -40 - camera.yPos;
	fireTile[8].x = 1560 - camera.xPos;
	fireTile[8].y = -40 - camera.yPos;
	fireTile[9].x = 2360 - camera.xPos;
	fireTile[9].y = 280 - camera.yPos;
	fireTile[10].x = 1840 - camera.xPos;
	fireTile[10].y = 280 - camera.yPos;
	fireTile[11].x = 2080 - camera.xPos;
	fireTile[11].y = 80 - camera.yPos;

	fireTile[0].collision = AABBIntersect(player.bodyBox, fireTile[0].fireBox);
	fireTile[1].collision = AABBIntersect(player.bodyBox, fireTile[1].fireBox);
	fireTile[2].collision = AABBIntersect(player.bodyBox, fireTile[2].fireBox);
	fireTile[3].collision = AABBIntersect(player.bodyBox, fireTile[3].fireBox);
	fireTile[4].collision = AABBIntersect(player.bodyBox, fireTile[4].fireBox);
	fireTile[5].collision = AABBIntersect(player.bodyBox, fireTile[5].fireBox);
	fireTile[6].collision = AABBIntersect(player.bodyBox, fireTile[6].fireBox);
	fireTile[7].collision = AABBIntersect(player.bodyBox, fireTile[7].fireBox);
	fireTile[8].collision = AABBIntersect(player.bodyBox, fireTile[8].fireBox);
	fireTile[9].collision = AABBIntersect(player.bodyBox, fireTile[9].fireBox);
	fireTile[10].collision = AABBIntersect(player.bodyBox, fireTile[10].fireBox);
	fireTile[11].collision = AABBIntersect(player.bodyBox, fireTile[11].fireBox);
	lowerBuilding.x = 1080 - camera.xPos;
	lowerBuilding.y = 320 - camera.yPos;
	bool lowerBuildingColl = platformCollision(player.bodyBox, lowerBuilding, deltaTime);

	if (streetIntersect | platformIntersect | platformIntersect2 | platformIntersect3 | subwayIntersect | platformIntersect4 | platformIntersect5 | platformIntersect6 | platformIntersect7 | platformIntersect8 | platformIntersect9 | platformIntersect10)
	{
		// box1 to the left
		if (streetIntersect | subwayIntersect)
		{
			isGrounded = true;
			player.isStill = true;
			player.yVel = 0;
			if (player.yPosW > 500)
			{
				player.yPosW = 500;
			}
		}
		else if (platformIntersect2 | platformIntersect3)
		{
			isGrounded = true;
			player.isStill = true;
			player.yVel = 0;
			if (player.yPosW + player.bodyBox.h > 320)
			{
				player.yPosW = 290 - player.bodyBox.h;
			}
		}
		else if (platformIntersect | platformIntersect2 | platformIntersect3 | platformIntersect4 | platformIntersect5| platformIntersect6 | platformIntersect7 | platformIntersect8 | platformIntersect9 | platformIntersect10)
		{
			if (bottomColl)
			{
				player.yVel = 2;
				player.xPosW += 4;
				player.yPosW += player.bodyBox.h / 2;
				bottomColl = false;
				isGrounded = false;
			}
			else
			{
				if (!platform5.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platform5.up = false;
					player.yVel = 0;
				}
				else if (!platform6.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platform5.up = false;
					player.yVel = 0;
				}
				else if (!platformBox.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;
				}

				if (!platform6.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;
				}
				else if (!platform7.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;
				}
				else if (!platformBox2.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;
				}
				else if (!platformBox3.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;
				}

				if (!platform10.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;
				}
				else if (!platform9.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;

					if (player.yPosW + player.bodyBox.h > 350)
					{
						player.yPosW = 350 - player.bodyBox.h;
					}
				}
				else if (!platform8.up && !bottomColl)
				{
					isGrounded = true;
					player.isStill = true;
					platformBox.up = false;
					player.yVel = 0;

					if (player.yPosW + player.bodyBox.h > 350)
					{
						player.yPosW = 350 - player.bodyBox.h;
					}
				}
			}
		}
	}
	else
	{
		isGrounded = false;
	}

	if (lowerBuildingColl && !platformIntersect9)
	{
		if (lowerBuilding.left)
		{
			player.xPosW = 1080 + lowerBuilding.w + player.bodyBox.w;
			leftColl = false;
		}
		if (lowerBuilding.right)
		{
			player.xPosW = 1080 - player.bodyBox.w;
			rightColl = false;
		}
	}

	updateBullet(deltaTime);
	updateBomb(deltaTime);

	if (!record1.collision)
	{
		recordCollision.x = 400 - camera.xPos;
		recordCollision.y = 0 - camera.yPos;
		record1.collision = AABBIntersect(player.bodyBox, recordCollision);
		if(AABBIntersect(player.bodyBox, recordCollision))
		{
			player.recordCollectCount = 1;
			prevSong = currentSong;
		}
	}
	
	if (!record2.collision)
	{
		recordCollision.x = 1120 - camera.xPos;
		recordCollision.y = 200 - camera.yPos;
		record2.collision = AABBIntersect(player.bodyBox, recordCollision);
		if (AABBIntersect(player.bodyBox, recordCollision))
		{
			player.recordCollectCount = 2;
			prevSong = currentSong;
		}
	}
	
	if (!record3.collision)
	{
		recordCollision.x = 1400 - camera.xPos;
		recordCollision.y = -240 - camera.yPos;
		record3.collision = AABBIntersect(player.bodyBox, recordCollision);
		if (AABBIntersect(player.bodyBox, recordCollision))
		{
			player.recordCollectCount = 3;
			prevSong = currentSong;
		}
	}
	
	if (!record4.collision)
	{
		recordCollision.x = 2080 - camera.xPos;
		recordCollision.y = -160 - camera.yPos;
		record4.collision = AABBIntersect(player.bodyBox, recordCollision);
		if (AABBIntersect(player.bodyBox, recordCollision))
		{
			player.recordCollectCount = 4;
			prevSong = currentSong;
		}

	}
	
	if (!record5.collision)
	{
		recordCollision.x = 2360 - camera.xPos;
		recordCollision.y = 200 - camera.yPos;
		record5.collision = AABBIntersect(player.bodyBox, recordCollision);
		if (AABBIntersect(player.bodyBox, recordCollision))
		{
			player.recordCollectCount = 5;
			prevSong = currentSong;
		}
	}

	mouseButtons = SDL_GetMouseState(&mouseX, &mouseY);
	if (player.xPosW  < camera.left)
	{
		player.xPosW = camera.left;
	}

	if ((int)player.xPosW + (int)player.bodyBox.w >= 800)
	{
		if (!record1.collision)
		{
			player.xPosW = 800 - player.bodyBox.w;
		}
	}
	
	if ((int)player.xPosW + (int)player.bodyBox.w >= 1600)
	{
		if (!record2.collision | !record3.collision)
		{
			player.xPosW = 1600 - player.bodyBox.w;
		}
	}

	if (player.xPosW > 800)
	{
		ghost.isVisible = false;
	}

	if (player.xPosW > 1600 && player.xPosW < 800)
	{
		woman.isVisible = false;
	}

	if (player.xPosW > 2400 && player.xPosW < 1600)
	{
		helicopter.isVisible = false;
	}
	if (player.xPosW + player.bodyBox.w >= 2400)
	{
		if (!record4.collision | !record5.collision)
		{
			player.xPosW = 2400 - player.bodyBox.w;
		}
		else
		{
			player.xPosW = 3000;
			player.yPosW = 500;
			mouseBox.x = mouseX;
			mouseBox.y = mouseY;

			if (AABBIntersect(mouseBox, recordCollision1))
			{
				player.recordCollectCount = 1;
				prevSong = currentSong;
				currentTrack = 1;
			}
			else if (AABBIntersect(mouseBox, recordCollision2))
			{
				player.recordCollectCount = 2;
				prevSong = currentSong;
				currentTrack = 2;
			}
			else if (AABBIntersect(mouseBox, recordCollision3))
			{
				player.recordCollectCount = 3;
				prevSong = currentSong;
				currentTrack = 3;
			}
			else if (AABBIntersect(mouseBox, recordCollision4))
			{
				player.recordCollectCount = 4;
				prevSong = currentSong;
				currentTrack = 4;
			}
			else if (AABBIntersect(mouseBox, recordCollision5))
			{
				player.recordCollectCount = 5;
				prevSong = currentSong;
				currentTrack = 5;
			}
			else{
				player.recordCollectCount = 0;
				prevSong = currentSong;
				currentTrack = 0;
			}
		}
	}
}

void drawLevel()
{
	levelBox.x = 0 - camera.xPos;
	levelBox.y = 0 - camera.yPos;
	levelBox2.y = -600 - camera.yPos;
	levelBox2.x = 0 - camera.xPos;
	
	float tile_x = (float)camera.xPos / 40;
	float tile_y = ((float)camera.yPos + 600) / 40;

	tile_y = roundf(tile_y);
	if (camera.xPos < 2400)
	{
		glDrawSprite(background, 0, 0, backgroundSize[0], backgroundSize[1]);
		for (int x = tile_x; x < (int)tile_x + 20; x++)
		{
			for (int y = 0; y < (int)tile_y + 1; y++)
			{
				if (level[x][y].filename)
				{
					level[x][y].x = 40 * x - camera.xPos;
					level[x][y].y = 40 * y - camera.yPos;
					glDrawSprite(level[x][y].filename, level[x][y].x, level[x][y].y, univTileSize[0], univTileSize[1]);
				}
			}
		}
	}

	if (player.xPosW >= 2400)
	{
		recordPlaceholder1.x = 160;
		recordPlaceholder1.y = 300;

		recordPlaceholder2.x = 260;
		recordPlaceholder2.y = 300;

		recordPlaceholder3.x = 360;
		recordPlaceholder3.y = 300;

		recordPlaceholder4.x = 460;
		recordPlaceholder4.y = 300;

		recordPlaceholder5.x = 560;
		recordPlaceholder5.y = 300;

		checkButtonBox.x = 660;
		checkButtonBox.y = 300;

		glDrawSprite(recordPlaceholder[0], 160, 300, placeholderSize[0], placeholderSize[1]);
		glDrawSprite(recordPlaceholder[1], 260, 300, placeholderSize[0], placeholderSize[1]);
		glDrawSprite(recordPlaceholder[2], 360, 300, placeholderSize[0], placeholderSize[1]);
		glDrawSprite(recordPlaceholder[3], 460, 300, placeholderSize[0], placeholderSize[1]);
		glDrawSprite(recordPlaceholder[4], 560, 300, placeholderSize[0], placeholderSize[1]);
		glDrawSprite(checkButton, 660, 300, checkButtonSize[0], checkButtonSize[1]);
	}
}

void drawAddons()
{
	if (player.xPosW < 2400)
	{
		for (int i = 0; i < player.health; i++)
		{
			glDrawSprite(heart, i * 20, 0, univTileSize[0] / 2, univTileSize[1] / 2);
		}
	}
	if (player.xPosW >= 2400)
	{
		glDrawSprite(record1.filename, record1.xPos, record1.yPos, univTileSize[0] * 2, univTileSize[1] * 2);
	}
	else if (record1.collision)
	{
		glDrawSprite(record1.filename, 160, 0, univTileSize[0] / 2, univTileSize[1] / 2);
	}
	else 
	{
		glDrawSprite(record1.filename, 400 - camera.xPos, 0 - camera.yPos, univTileSize[0], univTileSize[1]);
		if (!record1.collision && !record2.collision && !record3.collision && !record4.collision && !record5.collision)
		{
			player.recordCollectCount = 6;
			prevSong = currentSong;
		}
	}

	if (player.xPosW >= 2400)
	{
		glDrawSprite(record2.filename, record2.xPos, record2.yPos, univTileSize[0] * 2, univTileSize[1] * 2);
	}
	else if(record2.collision)
	{
		glDrawSprite(record2.filename, 200, 0, univTileSize[0] / 2, univTileSize[1] / 2);
	}
	else
	{
		glDrawSprite(record2.filename, 1120 - camera.xPos, 200 - camera.yPos, univTileSize[0], univTileSize[1]);
		if (!record1.collision && !record2.collision && !record3.collision && !record4.collision && !record5.collision)
		{
			player.recordCollectCount = 6;
			prevSong = currentSong;
		}
	}

	if (player.xPosW >= 2400)
	{
		glDrawSprite(record3.filename, record3.xPos, record3.yPos, univTileSize[0] * 2, univTileSize[1] * 2);
	}
	else if (record3.collision)
	{
		glDrawSprite(record3.filename, 240, 0, univTileSize[0] / 2, univTileSize[1] / 2);
	}
	else
	{
		glDrawSprite(record3.filename, 1400 - camera.xPos, -240 - camera.yPos, univTileSize[0], univTileSize[1]);
		if (!record1.collision && !record2.collision && !record3.collision && !record4.collision && !record5.collision)
		{
			player.recordCollectCount = 6;
			prevSong = currentSong;
		}
	}

	if (player.xPosW >= 2400)
	{
		glDrawSprite(record4.filename, record4.xPos, record4.yPos, univTileSize[0] * 2, univTileSize[1] * 2);
	}
	else if (record4.collision)
	{
		glDrawSprite(record4.filename, 280, 0, univTileSize[0] / 2 , univTileSize[1] / 2);
	}
	else
	{
		glDrawSprite(record4.filename, 2080 - camera.xPos, -160 - camera.yPos, univTileSize[0], univTileSize[1]);
		if (!record1.collision && !record2.collision && !record3.collision && !record4.collision && !record5.collision)
		{
			player.recordCollectCount = 6;
			prevSong = currentSong;
		}
	}

	if (player.xPosW >= 2400)
	{
		glDrawSprite(record5.filename, record5.xPos, record5.yPos, univTileSize[0] * 2, univTileSize[1] * 2);
	}
	else if (record5.collision)
	{
		glDrawSprite(record5.filename, 320, 0, univTileSize[0] / 2, univTileSize[1] / 2);
	}
	else
	{
		glDrawSprite(record5.filename, 2360 - camera.xPos, 200 - camera.yPos, univTileSize[0], univTileSize[1]);
		if (!record1.collision && !record2.collision && !record3.collision && !record4.collision && !record5.collision)
		{
			player.recordCollectCount = 6;
			prevSong = currentSong;
		}
	}
}

void songChange(int i)
{
	if (isSongChange)
	{
		switch (i)
		{
		case 0:
			result = FMOD_System_PlaySound(soundSystem, 0, orginalSong, false, &bgChan);
			isSongChange = false;
			break;
		case 1:
			result = FMOD_System_PlaySound(soundSystem, 1, recordMusic1, false, &bgChan);
			isSongChange = false;
			break;
		case 2:
			result = FMOD_System_PlaySound(soundSystem, 2, recordMusic2, false, &bgChan);
			isSongChange = false;
			break;
		case 3:
			result = FMOD_System_PlaySound(soundSystem, 3, recordMusic3, false, &bgChan);
			isSongChange = false;
			break;
		case 4:
			result = FMOD_System_PlaySound(soundSystem, 4, recordMusic4, false, &bgChan);
			isSongChange = false;
			break;
		case 5:
			result = FMOD_System_PlaySound(soundSystem, 5, recordMusic5, false, &bgChan);
			isSongChange = false;
			break;
		default:
			result = FMOD_System_PlaySound(soundSystem, 6, NULL, true, &bgChan);
			isSongChange = false;
			break;
		}
		switch (prevSong)
		{
		case 0:
			result = FMOD_System_PlaySound(soundSystem, 0, orginalSong, true, &bgChan);
			isSongChange = false;
			break;
		case 1:
			result = FMOD_System_PlaySound(soundSystem, 1, recordMusic1, true, &bgChan);
			isSongChange = false;
			break;
		case 2:
			result = FMOD_System_PlaySound(soundSystem, 2, recordMusic2, true, &bgChan);
			isSongChange = false;
			break;
		case 3:
			result = FMOD_System_PlaySound(soundSystem, 3, recordMusic3, true, &bgChan);
			isSongChange = false;
			break;
		case 4:
			result = FMOD_System_PlaySound(soundSystem, 4, recordMusic4, true, &bgChan);
			isSongChange = false;
			break;
		case 5:
			result = FMOD_System_PlaySound(soundSystem, 5, recordMusic5, true, &bgChan);
			isSongChange = false;
			break;
		default:
			result = FMOD_System_PlaySound(soundSystem, 6, NULL, true, &bgChan);
			isSongChange = false;
			break;
		}
	}
}
void animTick(AnimData*, float);
void animEnemyTick(AnimData*, float);
void animSet(AnimData*, AnimDef*);
void animJumpSet(AnimData*, AnimDef*);
void animJump(AnimData*);
void animReset(AnimData*);
void animDraw(AnimData*, int, int, int, int);
void animEnemyDraw(AnimData*, int, int, int, int);

void play(float deltaTime)
{
	// Handle OS message pump.
	
	// Game logic goes here.
	

	
}

void reset()
{
	// Game initialization goes here.
	sprite[0] = glTexImageTGAFile("assets/Still1.tga", &player.stillSize[0], &player.stillSize[1]);
	sprite[1] = glTexImageTGAFile("assets/Still1_dim.tga", &player.stillSize[0], &player.stillSize[1]);
	sprite[2] = glTexImageTGAFile("assets/Run1.tga", &player.runSize[0], &player.runSize[1]);
	sprite[3] = glTexImageTGAFile("assets/Run2.tga", &player.runSize[0], &player.runSize[1]);
	sprite[4] = glTexImageTGAFile("assets/Run1_dim.tga", &player.runSize[0], &player.runSize[1]);
	sprite[5] = glTexImageTGAFile("assets/Run2_dim.tga", &player.runSize[0], &player.runSize[1]);
	sprite[6] = glTexImageTGAFile("assets/Jump.tga", &player.jumpSize[0], &player.jumpSize[1]);
	sprite[7] = glTexImageTGAFile("assets/punch0.tga", &player.punchSize[0], &player.punchSize[1]);
	sprite[8] = glTexImageTGAFile("assets/punch1.tga", &player.punchSize[0], &player.punchSize[1]);
	sprite[9] = glTexImageTGAFile("assets/punch2.tga", &player.punchSize[0], &player.punchSize[1]);
	sprite[10] = glTexImageTGAFile("assets/punch3.tga", &player.punchSize[0], &player.punchSize[1]);
	sprite[11] = glTexImageTGAFile("assets/death2.tga", &deathSize1[0], &deathSize1[1]);
	sprite[12] = glTexImageTGAFile("assets/death3.tga", &deathSize1[0], &deathSize1[1]);
	sprite[13] = glTexImageTGAFile("assets/death5.tga", &deathSize2[0], &deathSize2[1]);

	enemysprite[0] = glTexImageTGAFile("assets/Ghost1 (1).tga", &ghost.enemySize[0], &ghost.enemySize[1]);
	enemysprite[1] = glTexImageTGAFile("assets/Ghost2 (1).tga", &ghost.enemySize[0], &ghost.enemySize[1]);
	enemysprite[2] = glTexImageTGAFile("assets/GhostSwing3.tga", &ghost.enemyLungeSize[0], &ghost.enemyLungeSize[1]);
	enemysprite[3] = glTexImageTGAFile("assets/GhostIdle0.tga", &ghost.ghostIdle0[0], &ghost.ghostIdle0[1]);
	enemysprite[4] = glTexImageTGAFile("assets/GhostIdle1.tga", &ghost.ghostIdle1[0], &ghost.ghostIdle1[1]);
	enemysprite[5] = glTexImageTGAFile("assets/GhostIdle2.tga", &ghost.ghostIdle2[0], &ghost.ghostIdle2[1]);
	enemysprite[6] = glTexImageTGAFile("assets/GhostIdle3.tga", &ghost.ghostIdle3[0], &ghost.ghostIdle3[1]);

	womanSprite[0] = glTexImageTGAFile("assets/0walk0.tga", &woman.walkSize[0], &woman.walkSize[1]);
	womanSprite[1] = glTexImageTGAFile("assets/0walk1.tga", &woman.walkSize[0], &woman.walkSize[1]);
	womanSprite[2] = glTexImageTGAFile("assets/1walk0.tga", &woman.walkSize[0], &woman.walkSize[1]);
	womanSprite[3] = glTexImageTGAFile("assets/1walk1.tga", &woman.walkSize[0], &woman.walkSize[1]);
	womanSprite[4] = glTexImageTGAFile("assets/lure.tga", &woman.lureSize[0], &woman.lureSize[1]);
	womanSprite[5] = glTexImageTGAFile("assets/kiss.tga", &woman.kissSize[0], &woman.kissSize[1]);
	womanSprite[6] = glTexImageTGAFile("assets/pose0.tga", &woman.poseSize[0], &woman.poseSize[1]);
	womanSprite[7] = glTexImageTGAFile("assets/pose1.tga", &woman.walkSize[0], &woman.walkSize[1]);

	helicopterSprite[0] = glTexImageTGAFile("assets/helicopter1.tga", &helicopter.stillSize[0], &helicopter.stillSize[1]);
	helicopterSprite[1] = glTexImageTGAFile("assets/helicopter2.tga", &helicopter.moveSize[0], &helicopter.moveSize[1]);
	helicopterSprite[2] = glTexImageTGAFile("assets/helicopter3.tga", &helicopter.moveSize[0], &helicopter.moveSize[1]);
	helicopterSprite[3] = glTexImageTGAFile("assets/helicopter4.tga", &helicopter.moveSize[0], &helicopter.moveSize[1]);

	fireSprite[0] = glTexImageTGAFile("assets/fire1.tga", &fireSize[0], &fireSize[1]);
	fireSprite[1] = glTexImageTGAFile("assets/fire2.tga", &fireSize[0], &fireSize[1]);
	fireSprite[2] = glTexImageTGAFile("assets/fire3.tga", &fireSize[0], &fireSize[1]);

	recordCollision.w = 40;
	recordCollision.h = 40;

	player.recordCollectCount = 0;
	isSongChange = false;
	

	player.health = 6;
	player.xVel = 0;
	player.yVel = 0;
	player.xPosW = 10;
	player.xPosWLast = player.xPosW;
	player.yPosW = 430;
	player.yPosWLast = player.yPosW;
	player.punchBox.h = 10;
	player.punchBox.w = 10;
	player.bulletCount = 0;
	player.reloadCount = 0;
	player.isFiring = false;
	player.recordCollectCount = 6;

	player.bodyBox.w = player.stillSize[0] * 2;
	player.bodyBox.h = player.stillSize[1] * 2;

	player.xPosC = player.xPosW - camera.xPos;
	player.yPosC = player.yPosW - camera.yPos;
	player.isInvincible = false;
	player.isPunch = false;

	camera.xPos = 0;
	camera.yPos = 0;
	camera.left = 0;
	camera.right = 800;
	camera.top = 200;
	camera.bottom = 300;
	camera.yScroll = 10;
	camera.xScroll = 800;

	ghost.xPosW = 700;
	ghost.yPosW = 440;
	ghost.health = 10;
	ghost.isIdle = false;
	ghost.isWalking = false;
	ghost.isChasing = false;
	ghost.direction = 0;
	ghost.isVisible = true;
	ghost.randStateTimer = 0;
	ghost.maxPosW = 700;
	isGrounded = true;

	woman.xPosW = 1500;
	woman.yPosW = 200;
	woman.health = 10;
	woman.direction = 0;
	woman.randStateTimer = 0;
	woman.isIdle = false;
	woman.isWalking = false;
	woman.isLure = false;
	woman.isIdle = false;
	woman.isVisible = false;
	woman.randStateTimer = 0;

	helicopter.xPosW = 2400 - helicopter.stillSize[0];
	helicopter.yPosW = -240;
	helicopter.isMoving = false;
	helicopter.isStill = false;
	helicopter.isFiring = false;
	helicopter.isVisible = false;
	helicopter.direction = 1;
	helicopter.randStateTimer = 0;
	helicopter.bulletCount = 0;

	streetTileBox.h = 80;
	streetTileBox.w = 1120;

	collisionBox1.h = 280;
	collisionBox1.w = 120;

	platformBox.h = 40;
	platformBox.w = 280;

	platformBox2.h = 40;
	platformBox2.w = 280;

	platformBox3.h = 40;
	platformBox3.w = 280;

	lowerBuilding.h = 280;
	lowerBuilding.w = 520;

	platformBox4.w = 120;
	platformBox4.h = 40;


	subwayBox.w = 760;
	subwayBox.h = 120;

	record1.collision = false;
	record2.collision = false;
	record3.collision = false;
	record4.collision = false;
	record5.collision = false;

	levelBox.w = 800;
	levelBox.h = 600;

	fireTile[0].fireBox.w = 40;
	fireTile[0].fireBox.h = 40;

	fireTile[1].fireBox.w = 40;
	fireTile[1].fireBox.h = 40;

	fireTile[2].fireBox.w = 40;
	fireTile[2].fireBox.h = 40;

	fireTile[3].fireBox.w = 40;
	fireTile[3].fireBox.h = 40;

	fireTile[4].fireBox.w = 40;
	fireTile[4].fireBox.h = 40;

	fireTile[5].fireBox.w = 40;
	fireTile[5].fireBox.h = 40;

	fireTile[6].fireBox.w = 40;
	fireTile[6].fireBox.h = 40;

	fireTile[7].fireBox.w = 40;
	fireTile[7].fireBox.h = 40;

	fireTile[8].fireBox.w = 40;
	fireTile[8].fireBox.h = 40;

	fireTile[9].fireBox.w = 40;
	fireTile[9].fireBox.h = 40;

	fireTile[10].fireBox.w = 40;
	fireTile[10].fireBox.h = 40;

	fireTile[11].fireBox.w = 40;
	fireTile[11].fireBox.h = 40;

	menuPlaceholder.xPos = 760;
	menuPlaceholder.yPos = 250;
	assignAssets();
}
int main(void)
{
	// Initialize SDL.
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		fprintf(stderr, "Could not initialize SDL. ErrorCode=%s\n", SDL_GetError());
		return 1;
	}

	// Create the window and OpenGL context.
	SDL_GL_SetAttribute(SDL_GL_BUFFER_SIZE, 32);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_Window* window = SDL_CreateWindow(
		"SDLTemplate",
		SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
		800, 600,
		SDL_WINDOW_OPENGL);
	if (!window) {
		fprintf(stderr, "Could not create window. ErrorCode=%s\n", SDL_GetError());
		SDL_Quit();
		return 1;
	}
	SDL_GL_CreateContext(window);

	// Make sure we have a recent version of OpenGL.
	GLenum glewError = glewInit();
	if (glewError != GLEW_OK) {
		fprintf(stderr, "Could not initialize glew. ErrorCode=%s\n", glewGetErrorString(glewError));
		SDL_Quit();
		return 1;
	}
	if (GLEW_VERSION_2_0) {
		fprintf(stderr, "OpenGL 2.0 or greater supported: Version=%s\n",
			glGetString(GL_VERSION));
	}
	else {
		fprintf(stderr, "OpenGL max supported version is too low.\n");
		SDL_Quit();
		return 1;
	}

	// Setup OpenGL state.
	glViewport(0, 0, 800, 600);
	glMatrixMode(GL_PROJECTION);
	glOrtho(0, 800, 600, 0, 0, 100);
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	reset();
	AnimDef playerAnim;
	playerAnim.name = "Zeke";
	playerAnim.frames[0].frameNum = 0;
	playerAnim.frames[0].frameTime = .15;
	playerAnim.frames[1].frameNum = 1;
	playerAnim.frames[1].frameTime = .15;
	playerAnim.frames[2].frameNum = 2;
	playerAnim.frames[2].frameTime = 0.15;
	playerAnim.frames[3].frameNum = 3;
	playerAnim.frames[3].frameTime = 0.15;
	playerAnim.frames[4].frameNum = 4;
	playerAnim.frames[4].frameTime = 0.15;
	playerAnim.frames[5].frameNum = 5;
	playerAnim.frames[5].frameTime = 0.15;
	playerAnim.frames[6].frameNum = 6;
	playerAnim.frames[6].frameTime = 0.15;
	playerAnim.frames[7].frameNum = 7;
	playerAnim.frames[7].frameTime = 0.15;
	playerAnim.frames[8].frameNum = 8;
	playerAnim.frames[8].frameTime = 0.15;
	playerAnim.frames[9].frameNum = 9;
	playerAnim.frames[9].frameTime = 0.15;
	playerAnim.frames[10].frameNum = 10;
	playerAnim.frames[10].frameTime = 0.15;
	playerAnim.frames[11].frameNum = 11;
	playerAnim.frames[11].frameTime = 0.15;
	playerAnim.frames[12].frameNum = 12;
	playerAnim.frames[12].frameTime = 0.15;
	playerAnim.frames[13].frameNum = 13;
	playerAnim.frames[13].frameTime = 0.15;
	playerAnim.numFrames = 14;

	AnimDef enemyAnim;
	enemyAnim.name = "Ghost";
	enemyAnim.frames[0].frameNum = 0;
	enemyAnim.frames[0].frameTime = 0.015;
	enemyAnim.frames[1].frameNum = 1;
	enemyAnim.frames[1].frameTime = 0.015;
	enemyAnim.frames[2].frameNum = 2;
	enemyAnim.frames[2].frameTime = 0.015;
	enemyAnim.frames[3].frameNum = 3;
	enemyAnim.frames[3].frameTime = 0.015;
	enemyAnim.frames[4].frameNum = 4;
	enemyAnim.frames[4].frameTime = .15;
	enemyAnim.frames[5].frameNum = 5;
	enemyAnim.frames[5].frameTime = .15;
	enemyAnim.frames[6].frameNum = 6;
	enemyAnim.frames[6].frameTime = .15;
	enemyAnim.numFrames = 6;

	AnimDef womanAnim;
	womanAnim.name = "Molly";
	womanAnim.frames[0].frameNum = 0;
	womanAnim.frames[0].frameTime = .25;
	womanAnim.frames[1].frameNum = 1;
	womanAnim.frames[1].frameTime = .25;
	womanAnim.frames[2].frameNum = 2;
	womanAnim.frames[2].frameTime = .25;
	womanAnim.frames[3].frameNum = 3;
	womanAnim.frames[3].frameTime = 0.25;
	womanAnim.frames[4].frameNum = 4;
	womanAnim.frames[4].frameTime = 0.5;
	womanAnim.frames[5].frameNum = 5;
	womanAnim.frames[5].frameTime = 0.5;
	womanAnim.frames[6].frameNum = 6;
	womanAnim.frames[6].frameTime = 0.5;
	womanAnim.frames[7].frameNum = 7;
	womanAnim.frames[7].frameTime = 0.5;
	womanAnim.numFrames = 7;

	AnimDef helicopterAnim;
	helicopterAnim.name = "Chopper";
	helicopterAnim.frames[0].frameNum = 0;
	helicopterAnim.frames[0].frameTime = .25;
	helicopterAnim.frames[1].frameNum = 1;
	helicopterAnim.frames[1].frameTime = .25;
	helicopterAnim.frames[2].frameNum = 2;
	helicopterAnim.frames[2].frameTime = .25;
	helicopterAnim.frames[3].frameNum = 3;
	helicopterAnim.frames[3].frameTime = .25;
	helicopterAnim.numFrames = 3;

	AnimDef fireAnim;
	fireAnim.name = "fire";
	fireAnim.frames[0].frameNum = 0;
	fireAnim.frames[0].frameTime = .25;
	fireAnim.frames[1].frameNum = 1;
	fireAnim.frames[1].frameTime = .25;
	fireAnim.frames[2].frameNum = 2;
	fireAnim.frames[2].frameTime = .25;
	fireAnim.numFrames = 2;

	animSet(&player.anim, &playerAnim);
	animSet(&ghost.anim, &enemyAnim);
	animSet(&woman.anim, &womanAnim);
	animSet(&helicopter.anim, &helicopterAnim);
	for (int i = 0; i < 20; i++)
	{
		animSet(&fireTile[i].anim, &fireAnim);
	}
	// The game loop.
	kbState = SDL_GetKeyboardState(NULL);
	Uint32 currentTime = SDL_GetTicks();
	Uint32 lastTime = 0;
	
	//glDrawSprite(home_screen, 0, 0, backgroundSize[0], backgroundSize[1]);
	gameState = HOME;
	while (!shouldExit) {
		lastTime = currentTime;
		assert(glGetError() == GL_NO_ERROR);
		memcpy(kbPrevState, kbState, sizeof(kbPrevState));

		currentTime = SDL_GetTicks();
		float deltaTime = (float)(currentTime - lastTime);
		if (deltaTime > .04)
		{
			deltaTime = 0.04;
		}
		struct magicDisk temp;
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_MOUSEBUTTONUP:
				if (record1.isDrag && (AABBIntersect(mouseBox, recordPlaceholder1)| AABBIntersect(mouseBox, recordPlaceholder2)| AABBIntersect(mouseBox, recordPlaceholder3)| AABBIntersect(mouseBox, recordPlaceholder4)| AABBIntersect(mouseBox, recordPlaceholder5)))
				{
					if (AABBIntersect(mouseBox, recordPlaceholder5) && !isTaken5)
					{
						record1.isDrag = false;
						isTaken5 = true;
						record1.xPos = recordPlaceholder5.x;
						record1.yPos = recordPlaceholder5.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder4) && !isTaken4)
					{
						record1.isDrag = false;
						isTaken4 = true;
						record1.xPos = recordPlaceholder4.x;
						record1.yPos = recordPlaceholder4.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder3) && !isTaken3)
					{
						record1.isDrag = false;
						isTaken3 = true;
						record1.xPos = recordPlaceholder3.x;
						record1.yPos = recordPlaceholder3.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder2) && !isTaken2)
					{
						record1.isDrag = false;
						isTaken2 = true;
						record1.xPos = recordPlaceholder2.x;
						record1.yPos = recordPlaceholder2.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder1) && !isTaken1)
					{
						record1.isDrag = false;
						isTaken1 = true;
						record1.xPos = recordPlaceholder1.x;
						record1.yPos = recordPlaceholder1.y;
					}
					else
					{
						record1.isDrag = false;
						recordCollision1.x = 0;
						recordCollision1.y = 130;
						record1.xPos = 0;
						record1.yPos = 130;
					}
				}
				else
				{
					record1.isDrag = false;
				}

				if (record2.isDrag && (AABBIntersect(mouseBox, recordPlaceholder1) | AABBIntersect(mouseBox, recordPlaceholder2) | AABBIntersect(mouseBox, recordPlaceholder3) | AABBIntersect(mouseBox, recordPlaceholder4) | AABBIntersect(mouseBox, recordPlaceholder5)))
				{
					if (AABBIntersect(mouseBox, recordPlaceholder5) && !isTaken5)
					{
						record2.isDrag = false;
						isTaken5 = true;
						record2.xPos = recordPlaceholder5.x;
						record2.yPos = recordPlaceholder5.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder4) && !isTaken4)
					{
						record2.isDrag = false;
						isTaken4 = true;
						record2.xPos = recordPlaceholder4.x;
						record2.yPos = recordPlaceholder4.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder3) && !isTaken3)
					{
						record2.isDrag = false;
						isTaken3 = true;
						record2.xPos = recordPlaceholder3.x;
						record2.yPos = recordPlaceholder3.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder2) && !isTaken2)
					{
						record2.isDrag = false;
						isTaken2 = true;
						record2.xPos = recordPlaceholder2.x;
						record2.yPos = recordPlaceholder2.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder1) && !isTaken1)
					{
						record2.isDrag = false;
						isTaken1 = true;
						record2.xPos = recordPlaceholder1.x;
						record2.yPos = recordPlaceholder1.y;
					}
					else
					{
						record2.isDrag = false;
						recordCollision2.x = 0;
						recordCollision2.y = 490;
						record2.xPos = 0;
						record2.yPos = 490;
					}
				}
				else
				{
					record2.isDrag = false;
				}
				if (record3.isDrag && (AABBIntersect(mouseBox, recordPlaceholder1) | AABBIntersect(mouseBox, recordPlaceholder2) | AABBIntersect(mouseBox, recordPlaceholder3) | AABBIntersect(mouseBox, recordPlaceholder4) | AABBIntersect(mouseBox, recordPlaceholder5)))
				{
					if (AABBIntersect(mouseBox, recordPlaceholder5) && !isTaken5)
					{
						record3.isDrag = false;
						isTaken5 = true;
						record3.xPos = recordPlaceholder5.x;
						record3.yPos = recordPlaceholder5.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder4) && !isTaken4)
					{
						record3.isDrag = false;
						isTaken4 = true;
						record3.xPos = recordPlaceholder4.x;
						record3.yPos = recordPlaceholder4.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder3) && !isTaken3)
					{
						record3.isDrag = false;
						isTaken3 = true;
						record3.xPos = recordPlaceholder3.x;
						record3.yPos = recordPlaceholder3.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder2) && !isTaken2)
					{
						record3.isDrag = false;
						isTaken2 = true;
						record3.xPos = recordPlaceholder2.x;
						record3.yPos = recordPlaceholder2.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder1) && !isTaken1)
					{
						record3.isDrag = false;
						isTaken1 = true;
						record3.xPos = recordPlaceholder1.x;
						record3.yPos = recordPlaceholder1.y;
					}
					else
					{
						record3.isDrag = false;
						record3.xPos = 0;
						record3.yPos = 250;
						recordCollision3.x = 0;
						recordCollision3.y = 250;
					}
				}
				else
				{
					record3.isDrag = false;
				}
				if (record4.isDrag && (AABBIntersect(mouseBox, recordPlaceholder1) | AABBIntersect(mouseBox, recordPlaceholder2) | AABBIntersect(mouseBox, recordPlaceholder3) | AABBIntersect(mouseBox, recordPlaceholder4) | AABBIntersect(mouseBox, recordPlaceholder5)))
				{
					if (AABBIntersect(mouseBox, recordPlaceholder5) && !isTaken5)
					{
						record4.isDrag = false;
						isTaken5 = true;
						record4.xPos = recordPlaceholder5.x;
						record4.yPos = recordPlaceholder5.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder4) && !isTaken4)
					{
						record4.isDrag = false;
						isTaken4 = true;
						record4.xPos = recordPlaceholder4.x;
						record4.yPos = recordPlaceholder4.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder3) && !isTaken3)
					{
						record4.isDrag = false;
						isTaken3 = true;
						record4.xPos = recordPlaceholder3.x;
						record4.yPos = recordPlaceholder3.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder2) && !isTaken2)
					{
						record4.isDrag = false;
						isTaken2 = true;
						record4.xPos = recordPlaceholder2.x;
						record4.yPos = recordPlaceholder2.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder1) && !isTaken1)
					{
						record4.isDrag = false;
						isTaken1 = true;
						record4.xPos = recordPlaceholder1.x;
						record4.yPos = recordPlaceholder1.y;
					}
					else
					{
						record4.isDrag = false;
						recordCollision4.x = 0;
						recordCollision4.y = 0;
						record4.xPos = 0;
						record4.yPos = 0;
					}
				}
				else
				{
					record4.isDrag = false;
				}
				if (record5.isDrag && (AABBIntersect(mouseBox, recordPlaceholder1) | AABBIntersect(mouseBox, recordPlaceholder2) | AABBIntersect(mouseBox, recordPlaceholder3) | AABBIntersect(mouseBox, recordPlaceholder4) | AABBIntersect(mouseBox, recordPlaceholder5)))
				{
					if (AABBIntersect(mouseBox, recordPlaceholder5) && !isTaken5)
					{
						record5.isDrag = false;
						isTaken5 = true;
						record5.xPos = recordPlaceholder5.x;
						record5.yPos = recordPlaceholder5.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder4) && !isTaken4)
					{
						record5.isDrag = false;
						isTaken4 = true;
						record5.xPos = recordPlaceholder4.x;
						record5.yPos = recordPlaceholder4.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder3) && !isTaken3)
					{
						record5.isDrag = false;
						isTaken3 = true;
						record5.xPos = recordPlaceholder3.x;
						record5.yPos = recordPlaceholder3.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder2) && !isTaken2)
					{
						record5.isDrag = false;
						isTaken2 = true;
						record5.xPos = recordPlaceholder2.x;
						record5.yPos = recordPlaceholder2.y;
					}
					else if (AABBIntersect(mouseBox, recordPlaceholder1) && !isTaken1)
					{
						record5.isDrag = false;
						isTaken1 = true;
						record5.xPos = recordPlaceholder1.x;
						record5.yPos = recordPlaceholder1.y;
					}
					else
					{
						record5.isDrag = false;

						recordCollision5.x = 0;
						recordCollision5.y = 370;
						record5.xPos = 0;
						record5.yPos = 370;
					}
				}
				else
				{
					record5.isDrag = false;
				}


				if (AABBIntersect(mouseBox, checkButtonBox))
				{
					checkRecordPosition();
				}
				break;
			case SDL_MOUSEMOTION:
				if (record1.isDrag)
				{
					record1.xPos += event.motion.xrel;
					record1.yPos += event.motion.yrel;
					recordCollision1.x += event.motion.xrel;
					recordCollision1.y += event.motion.yrel;
				}
				if (record2.isDrag)
				{
					record2.xPos += event.motion.xrel;
					record2.yPos += event.motion.yrel;
					recordCollision2.x += event.motion.xrel;
					recordCollision2.y += event.motion.yrel;
				}
				if (record3.isDrag)
				{
					record3.xPos += event.motion.xrel;
					record3.yPos += event.motion.yrel;
					recordCollision3.x += event.motion.xrel;
					recordCollision3.y += event.motion.yrel;
				}
				if (record4.isDrag)
				{
					record4.xPos += event.motion.xrel;
					record4.yPos += event.motion.yrel;
					recordCollision4.x += event.motion.xrel;
					recordCollision4.y += event.motion.yrel;
				}
				if (record5.isDrag)
				{
					record5.xPos += event.motion.xrel;
					record5.yPos += event.motion.yrel;
					recordCollision5.x += event.motion.xrel;
					recordCollision5.y += event.motion.yrel;
				}
				break;
			case SDL_MOUSEBUTTONDOWN:
				if (AABBIntersect(mouseBox, recordCollision1))
				{
					if (AABBIntersect(recordCollision1, recordPlaceholder1))
					{
						isTaken1 = false;
					}

					if (AABBIntersect(recordCollision1, recordPlaceholder2))
					{
						isTaken2 = false;
					}

					if (AABBIntersect(recordCollision1, recordPlaceholder3))
					{
						isTaken3 = false;
					}

					if (AABBIntersect(recordCollision1, recordPlaceholder4))
					{
						isTaken4 = false;
					}

					if (AABBIntersect(recordCollision1, recordPlaceholder5))
					{
						isTaken5 = false;
					}
					record1.isDrag = true;
					record2.isDrag = false;
					record3.isDrag = false;
					record4.isDrag = false;
					record5.isDrag = false;
				}
				if (AABBIntersect(mouseBox, recordCollision2))
				{
					if (AABBIntersect(recordCollision2, recordPlaceholder1))
					{
						isTaken1 = false;
					}

					if (AABBIntersect(recordCollision2, recordPlaceholder2))
					{
						isTaken2 = false;
					}

					if (AABBIntersect(recordCollision2, recordPlaceholder3))
					{
						isTaken3 = false;
					}

					if (AABBIntersect(recordCollision2, recordPlaceholder4))
					{
						isTaken4 = false;
					}

					if (AABBIntersect(recordCollision2, recordPlaceholder5))
					{
						isTaken5 = false;
					}
					record2.isDrag = true;
					record1.isDrag = false;
					record3.isDrag = false;
					record4.isDrag = false;
					record5.isDrag = false;
				}
				if (AABBIntersect(mouseBox, recordCollision3))
				{
					if (AABBIntersect(recordCollision3, recordPlaceholder1))
					{
						isTaken1 = false;
					}

					if (AABBIntersect(recordCollision3, recordPlaceholder2))
					{
						isTaken2 = false;
					}

					if (AABBIntersect(recordCollision3, recordPlaceholder3))
					{
						isTaken3 = false;
					}

					if (AABBIntersect(recordCollision3, recordPlaceholder4))
					{
						isTaken4 = false;
					}

					if (AABBIntersect(recordCollision3, recordPlaceholder5))
					{
						isTaken5 = false;
					}
					record3.isDrag = true;
					record2.isDrag = false;
					record1.isDrag = false;
					record4.isDrag = false;
					record5.isDrag = false;
				}
				if (AABBIntersect(mouseBox, recordCollision4))
				{
					if (AABBIntersect(recordCollision4, recordPlaceholder1))
					{
						isTaken1 = false;
					}

					if (AABBIntersect(recordCollision4, recordPlaceholder2))
					{
						isTaken2 = false;
					}

					if (AABBIntersect(recordCollision4, recordPlaceholder3))
					{
						isTaken3 = false;
					}

					if (AABBIntersect(recordCollision4, recordPlaceholder4))
					{
						isTaken4 = false;
					}

					if (AABBIntersect(recordCollision4, recordPlaceholder5))
					{
						isTaken5 = false;
					}
					record4.isDrag = true;
					record2.isDrag = false;
					record3.isDrag = false;
					record1.isDrag = false;
					record5.isDrag = false;
				}
				if (AABBIntersect(mouseBox, recordCollision5))
				{
					if (AABBIntersect(recordCollision5, recordPlaceholder1))
					{
						isTaken1 = false;
					}

					if (AABBIntersect(recordCollision5, recordPlaceholder2))
					{
						isTaken2 = false;
					}

					if (AABBIntersect(recordCollision5, recordPlaceholder3))
					{
						isTaken3 = false;
					}

					if (AABBIntersect(recordCollision5, recordPlaceholder4))
					{
						isTaken4 = false;
					}

					if (AABBIntersect(recordCollision5, recordPlaceholder5))
					{
						isTaken5 = false;
					}
					record5.isDrag = true;
					record2.isDrag = false;
					record3.isDrag = false;
					record4.isDrag = false;
					record1.isDrag = false;
				}
				break;
			case SDL_QUIT:
				shouldExit = 1;
				break;
			}
		}
		switch (gameState) {
		case HOME:
			glDrawSprite(home_screen, 0, 0, backgroundSize[0], backgroundSize[1]);
			
			if (kbState[SDL_SCANCODE_UP])
			{
				menuPlaceholder.yPos -= 105;
				if (menuPlaceholder.yPos < 250)
				{
					menuPlaceholder.yPos = 565;
				}
			}
			else if (kbState[SDL_SCANCODE_DOWN])
			{
				menuPlaceholder.yPos += 105;
				if (menuPlaceholder.yPos > 565)
				{
					menuPlaceholder.yPos = 250;
				}
			}
			else if (kbState[SDL_SCANCODE_RETURN])
			{
				if (menuPlaceholder.yPos == 250)
				{
					gameState = PLAYING;
					//play
				}
				else if (menuPlaceholder.yPos == 355)
				{
					gameState = INSTRUCTIONS;
					//How to Play Screen
				}
				else if (menuPlaceholder.yPos == 460)
				{
					gameState = ENDCREDITS;
				}
				else if (menuPlaceholder.yPos == 565)
				{
					//Quit
					shouldExit = 1;
				}
			}
			glDrawSprite(menuPlaceholder.filename, menuPlaceholder.xPos, menuPlaceholder.yPos, univTileSize[0], univTileSize[1]);
			SDL_Delay(100);
			break;

		case PLAYING:
			if (player.recordCollectCount != currentSong)
			{
				isSongChange = true;
				currentSong = player.recordCollectCount;
				songChange(currentSong);
			}
			glClearColor(0, 0, 0, 1);
			glClear(GL_COLOR_BUFFER_BIT);

			player.xPosWLast = player.xPosW;
			player.yPosWLast = player.yPosW;

			if (kbState[SDL_SCANCODE_RIGHT])
			{
				if (isGrounded)
				{
					

					if (!woman.isLure)
					{
						player.direction = 1;
						player.isStill = false;
						player.isWalking = true;
						player.xVel = deltaTime * 150;
						rightColl = false;

						if (kbState[SDL_SCANCODE_SPACE])
						{
							player.direction = 4;
							player.xVel = deltaTime * 200;
							jumpButtonPressed = true;
							player.isStill = false;
							player.isWalking = false;
						}
						if (kbState[SDL_SCANCODE_F])
						{
							player.isStill = false;
							player.isWalking = false;
							player.isPunch = true;
							if (player.isFiring)
							{
								//bullet[player.bulletCount].filename = glTexImageTGAFile("assets/red_projectile.tga", &bullet[player.bulletCount].bulletSize[0], &bullet[player.bulletCount].bulletSize[1]);
								bullet[player.bulletCount].xPosW = player.xPosW + player.bodyBox.w;
								bullet[player.bulletCount].yPosW = player.yPosW + (player.bodyBox.h / 2);
								bullet[player.bulletCount].isVisible = true;
								player.bulletCount++;
								player.isFiring = false;
							}
						}
					}
					if (kbState[SDL_SCANCODE_D])
					{
						player.isPunch = true;
					}
					else
					{
						player.isPunch = false;
					}
				}

			}
			else if (kbState[SDL_SCANCODE_LEFT])
			{
				if (isGrounded)
				{
					if (!woman.isLure)
					{
						player.direction = 0;
						player.xVel = -deltaTime * 160;
						player.isStill = false;
						player.isWalking = true;

						if (kbState[SDL_SCANCODE_SPACE])
						{

							player.direction = 5;
							player.xVel = -deltaTime * 200;
							jumpButtonPressed = true;
							player.isStill = false;
							player.isWalking = false;
						}
						if (kbState[SDL_SCANCODE_F])
						{
							player.isStill = false;
							player.isWalking = false;
							player.isPunch = true;
							if (player.isFiring)
							{
								//bullet[player.bulletCount].filename = glTexImageTGAFile("red_projectile.tga", &bullet[player.bulletCount].bulletSize[0], &bullet[player.bulletCount].bulletSize[1]);
								bullet[player.bulletCount].xPosW = player.xPosW + player.bodyBox.w;
								bullet[player.bulletCount].yPosW = player.yPosW + (player.bodyBox.h / 2);
								bullet[player.bulletCount].isVisible = true;
								player.bulletCount++;
								player.isFiring = false;
							}
						}
					}
					if (kbState[SDL_SCANCODE_D])
					{
						player.isPunch = true;
					}
					else
					{
						player.isPunch = false;
					}
				}
				
			}
			else if (kbState[SDL_SCANCODE_SPACE])
			{
				if (isGrounded)
				{
					player.direction = 2;
					jumpButtonPressed = true;
					player.isStill = false;
					player.isWalking = false;
				}
			}
			else if (kbState[SDL_SCANCODE_D])
			{
				player.isPunch = true;
				player.isStill = false;
				player.isWalking = false;
			}
			else if (kbState[SDL_SCANCODE_F])
			{
				if (!woman.isLure)
				{
					player.isPunch = true;
					player.isStill = false;
					player.isWalking = false;
					if (player.isFiring)
					{
						//bullet[player.bulletCount].filename = glTexImageTGAFile("red_projectile.tga", &bullet[player.bulletCount].bulletSize[0], &bullet[player.bulletCount].bulletSize[1]);
						bullet[player.bulletCount].xPosW = player.xPosW + player.bodyBox.w;
						bullet[player.bulletCount].yPosW = player.yPosW + (player.bodyBox.h / 2);
						bullet[player.bulletCount].isVisible = true;
						player.bulletCount++;
						player.isFiring = false;
					}
				}
			}
			else if (kbState[SDL_SCANCODE_P])
			{
				gameState = PAUSE;
				SDL_Delay(125);
			}
			else
			{
				if (!woman.isLure)
				{
					player.xVel = 0;
				}
				player.isWalking = false;
				player.isStill = true;
				player.isPunch = false;
			}
			animTick(&player.anim, 0.033);
			update(deltaTime);

			animEnemyTick(&ghost.anim, 0.033);
			animEnemyTick(&woman.anim, 0.033);
			animEnemyTick(&helicopter.anim, 0.033);
			for (int i = 0; i < 20; i++)
			{
				animEnemyTick(&fireTile[i].anim, 0.033);
			}
			if ((int)(player.xPosW) > camera.right) {
				camera.xPos += camera.xScroll; //allowed to advance right
				camera.left += camera.xScroll;
				camera.right += camera.xScroll;
			}
			if (player.yPosW < (float)camera.top + camera.yPos) {
				camera.yPos -= camera.yScroll;

			}
			if (player.yPosW + player.jumpSize[1] >(float)camera.bottom + camera.yPos && camera.yPos < 0) {
				camera.yPos += camera.yScroll;
			}
			player.xPosC = (float)player.xPosW - camera.xPos;
			player.yPosC = (float)player.yPosW - camera.yPos;

			if (ghost.xPosW <= 0 && ghost.direction == 0)
			{
				ghost.direction = 1;
			}
			else if (ghost.xPosW >= 700 && ghost.direction == 1)
			{
				ghost.direction = 0;
			}
			ghost.xPosC = ghost.xPosW - camera.xPos;
			ghost.yPosC = ghost.yPosW - camera.yPos;

			if (woman.xPosW <= 1080 && woman.direction == 0)
			{
				woman.direction = 1;
			}
			else if (woman.xPosW >= 1600 && woman.direction == 1)
			{
				woman.direction = 0;
			}
			woman.xPosC = woman.xPosW - camera.xPos;
			woman.yPosC = woman.yPosW - camera.yPos;

			if (helicopter.xPosW >= 2400 && helicopter.direction)
			{
				helicopter.direction = 0;
			}
			else if (helicopter.xPosW <= 1600 && !helicopter.direction)
			{
				helicopter.direction = 1;
			}
			helicopter.xPosC = helicopter.xPosW - camera.xPos;
			helicopter.yPosC = helicopter.yPosW - camera.yPos;

			//background music
			if (deltaTime < 1000 / 30)
			{
				SDL_Delay((1000 / 30) - deltaTime);
			}
			drawLevel();
			drawAddons();
			result = FMOD_System_Update(soundSystem);
			if (player.health > 0)
			{
				switch (player.anim.curFrame)
				{
				case 0: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.stillSize[0] * 2, player.stillSize[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 1: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.stillSize[0] * 2, player.stillSize[1] * 2); if (player.health == 0) { gameState = DIED; } break;
				case 2: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.runSize[0] * 2, player.runSize[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 3: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.runSize[0] * 2, player.runSize[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 4: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.runSize[0] * 2, player.runSize[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 5: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.runSize[0] * 2, player.runSize[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 6: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.jumpSize[0] * 2, player.jumpSize[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 7: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, player.punchSize[0] * 2, player.punchSize[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 11: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, deathSize1[0] * 2, deathSize1[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 12: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, deathSize1[0] * 2, deathSize1[1] * 2); if (player.health == 0) { gameState = DIED; }break;
				case 13: animDraw(&player.anim, (int)player.xPosC, (int)player.yPosC, deathSize2[0] * 2, deathSize2[0] * 2); if (player.health == 0) { gameState = DIED; } break;
				}
			}
			else
			{
				gameState = DIED;
			}

			if (ghost.isVisible)
			{
				switch (ghost.anim.curFrame)
				{
				case 0: animEnemyDraw(&ghost.anim, (int)ghost.xPosC, (int)ghost.yPosC, ghost.enemySize[0] * 2, ghost.enemySize[1] * 2); break;
				case 1: animEnemyDraw(&ghost.anim, (int)ghost.xPosC, (int)ghost.yPosC, ghost.enemySize[0] * 2, ghost.enemySize[1] * 2); break;
				case 2: animEnemyDraw(&ghost.anim, (int)ghost.xPosC, (int)ghost.yPosC, ghost.enemyLungeSize[0] * 2, ghost.enemyLungeSize[1] * 2); break;
				case 3: animEnemyDraw(&ghost.anim, (int)ghost.xPosC, (int)ghost.yPosC, ghost.ghostIdle0[0] * 2, ghost.ghostIdle0[1] * 2); break;
				case 4: animEnemyDraw(&ghost.anim, (int)ghost.xPosC, (int)ghost.yPosC, ghost.ghostIdle1[0] * 2, ghost.ghostIdle1[1] * 2); break;
				case 5: animEnemyDraw(&ghost.anim, (int)ghost.xPosC, (int)ghost.yPosC, ghost.ghostIdle2[0] * 2, ghost.ghostIdle2[1] * 2); break;
				case 6: animEnemyDraw(&ghost.anim, (int)ghost.xPosC, (int)ghost.yPosC, ghost.ghostIdle3[0] * 2, ghost.ghostIdle3[1] * 2); break;
				}
			}

			if (woman.isVisible)
			{
				switch (woman.anim.curFrame)
				{
				case 0: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				case 1: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				case 2: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				case 3: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				case 4: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				case 5: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				case 6: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				case 7: animEnemyDraw(&woman.anim, (int)woman.xPosC, (int)woman.yPosC, woman.bodyBox.w, woman.bodyBox.h); break;
				}
			}

			if (helicopter.isVisible)
			{
				switch (helicopter.anim.curFrame)
				{
				case 0: animEnemyDraw(&helicopter.anim, (int)helicopter.xPosC, (int)helicopter.yPosC, helicopter.stillSize[0], helicopter.stillSize[1]); break;
				case 1: animEnemyDraw(&helicopter.anim, (int)helicopter.xPosC, (int)helicopter.yPosC, helicopter.moveSize[0], helicopter.moveSize[1]); break;
				case 2: animEnemyDraw(&helicopter.anim, (int)helicopter.xPosC, (int)helicopter.yPosC, helicopter.moveSize[0], helicopter.moveSize[1]); break;
				case 3: animEnemyDraw(&helicopter.anim, (int)helicopter.xPosC, (int)helicopter.yPosC, helicopter.moveSize[0], helicopter.moveSize[1]); break;
				}
			}

			animEnemyDraw(&fireTile[0].anim, (int)fireTile[0].x, (int)fireTile[0].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[1].anim, (int)fireTile[1].x, (int)fireTile[1].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[2].anim, (int)fireTile[2].x, (int)fireTile[2].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[3].anim, (int)fireTile[3].x, (int)fireTile[3].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[4].anim, (int)fireTile[4].x, (int)fireTile[4].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[5].anim, (int)fireTile[5].x, (int)fireTile[5].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[6].anim, (int)fireTile[6].x, (int)fireTile[6].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[7].anim, (int)fireTile[7].x, (int)fireTile[7].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[8].anim, (int)fireTile[8].x, (int)fireTile[8].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[9].anim, (int)fireTile[9].x, (int)fireTile[9].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[10].anim, (int)fireTile[10].x, (int)fireTile[10].y, fireSize[0] * 2, fireSize[1] * 2);
			animEnemyDraw(&fireTile[11].anim, (int)fireTile[11].x, (int)fireTile[11].y, fireSize[0] * 2, fireSize[1] * 2);

			for (int i = 0; i < player.bulletCount; i++)
			{
				if (bullet[i].isVisible)
				{
					glDrawSprite(bullet[i].filename, bullet[i].xPosW - camera.xPos, bullet[i].yPosW - camera.yPos, bullet[i].bulletSize[0], bullet[i].bulletSize[1]);
				}
			}

			for (int i = 0; i < helicopter.bulletCount; i++)
			{
				if (bomb[i].isVisible)
				{
					glDrawSprite(bomb[i].filename, bomb[i].xPosW - camera.xPos, bomb[i].yPosW - camera.yPos, bomb[i].bulletSize[0], bomb[i].bulletSize[1]);
				}
			}
			if (!player.anim.isPlaying)
			{
				animReset(&player.anim);
				animReset(&ghost.anim);
				animReset(&woman.anim);
				animReset(&fireTile[0].anim);
			}
			SDL_GetRelativeMouseState(&mouseDeltaX, &mouseDeltaY);

			
			FMOD_System_Update(soundSystem);
			break;
		case WIN:
			glDrawSprite(winScreen, 0, 0, backgroundSize[0], backgroundSize[1]);
			if (kbState[SDL_SCANCODE_RETURN])
			{
				gameState = ENDCREDITS;
			}
			SDL_Delay(100);
			break;
		case DIED:
			glDrawSprite(deathScreen, 0, 0, backgroundSize[0], backgroundSize[1]);
			if (kbState[SDL_SCANCODE_RETURN])
			{
				gameState = ENDCREDITS;
			}
			SDL_Delay(100);
			break;
		case INSTRUCTIONS:
			glDrawSprite(how_to_play_screen, 0, 0, backgroundSize[0], backgroundSize[1]);
			if (kbState[SDL_SCANCODE_SPACE])
			{
				gameState = PLAYING;
			}
			break;
		case PAUSE:
			glDrawSprite(pauseScreen, 0, 0, backgroundSize[0], backgroundSize[1]);
			if (kbState[SDL_SCANCODE_RETURN])
			{
				gameState = PLAYING;
			}

			break;
		case ENDCREDITS:
			glDrawSprite(endOfCredits, 0, 0, backgroundSize[0], backgroundSize[1]);
			if (kbState[SDL_SCANCODE_SPACE])
			{
				result = FMOD_Sound_Release(recordMusic1);
				result = FMOD_Sound_Release(recordMusic2);
				result = FMOD_Sound_Release(recordMusic3);
				result = FMOD_Sound_Release(recordMusic4);
				result = FMOD_Sound_Release(recordMusic5);
				result = FMOD_System_Release(soundSystem);
				reset();
				gameState = HOME;
			}
			break;
		}
		
		if (kbState[SDL_SCANCODE_ESCAPE]) {
			result = FMOD_Sound_Release(recordMusic1);
			result = FMOD_Sound_Release(recordMusic2);
			result = FMOD_Sound_Release(recordMusic3);
			result = FMOD_Sound_Release(recordMusic4);
			result = FMOD_Sound_Release(recordMusic5);
			result = FMOD_System_Release(soundSystem);
			shouldExit = 1;
		}
		
		// Present the most recent frame.
		SDL_GL_SwapWindow(window);

	}
	SDL_Quit();

	return 0;
}
void ghostAnimState(AnimData* data)
{
	if (ghost.isIdle)
	{
		switch (data->curFrame)
		{
		case 3: data->curFrame = 4; break;
		case 4: data->curFrame = 5; break;
		case 5: data->curFrame = 6; break;
		case 6:
			if (ghost.direction == 0)
			{
				data->curFrame = 0;
			}
			else
			{
				data->curFrame = 1;
			}
			break;
		case 0: data->curFrame = 3; break;
		case 1: data->curFrame = 3; break;
		default:
			if (ghost.direction == 0)
			{
				data->curFrame = 0;
			}
			else
			{
				data->curFrame = 1;
			}
			break;
		}
	}
	else
	{
		if (ghost.direction == 0)
		{
			data->curFrame = 0;
		}
		else
		{
			if (ghost.isChasing)
			{
				data->curFrame = 2;
			}
			else
			{
				data->curFrame = 1;
			}
		}
	}
}
void animWomanState(AnimData* data)
{
	if (woman.isWalking)
	{
		if (woman.direction == 0)
		{
			switch (data->curFrame)
			{
				case 6: data->curFrame = 0; break;
				case 2: data->curFrame = 0; break;
				case 3: data->curFrame = 0; break;
				case 4: data->curFrame = 0; break;
				case 5: data->curFrame = 0; break;
				case 0: data->curFrame = 1; break;
				case 1: data->curFrame = 7; break;
				case 7: data->curFrame = 0; break;
				default: data->curFrame = 0; break;
			}
		}
		else
		{
			switch (data->curFrame)
			{
				case 0: data->curFrame = 2; break;
				case 1: data->curFrame = 2; break; 
				case 6: data->curFrame = 2; break;
				case 7: data->curFrame = 2; break;
				case 4: data->curFrame = 2; break;
				case 5: data->curFrame = 2; break;
				case 2: data->curFrame = 3; break;
				case 3: data->curFrame = 2; break;
			}
		}
	}
	else if (woman.isLure)
	{
		data->curFrame = 4;
	}
	else if (woman.isKiss)
	{
		data->curFrame = 5;
	}
	else if(woman.isIdle)
	{
		switch (data->curFrame)
		{
		case 0: data->curFrame = 6; break;
		case 1: data->curFrame = 6; break;
		case 2: data->curFrame = 6; break;
		case 3: data->curFrame = 6; break;
		case 4: data->curFrame = 6; break;
		case 5: data->curFrame = 6; break;
		case 6: data->curFrame = 7; break;
		case 7: data->curFrame = 6; break;
		}
	}
	else
	{
		data->curFrame = 7;
	}
}

void animHelicopterState(AnimData* data)
{
	switch (data->curFrame)
	{
	case 0: data->curFrame = 1; break;
	case 1: data->curFrame = 2; break;
	case 2: data->curFrame = 3; break;
	case 3: data->curFrame = 0; break;
	default: data->curFrame = 0; break;
	}
}

void animFireState(AnimData* data)
{
	switch (data->curFrame)
	{
	case 0: data->curFrame = 1; break;
	case 1: data->curFrame = 2; break;
	case 2: data->curFrame = 0; break;
	default: data->curFrame = 0; break;
	}
}
void animTick(AnimData* data, float dt) {
	if (!data->isPlaying) {
		return;
	}

	int numFrames = data->def->numFrames;
	data->timeToNextFrame -= dt;
	if (data->timeToNextFrame < 0) {
		
		if (isGrounded)
		{
			if (!player.isInvincible)
			{
				if (player.isStill)
				{
					data->curFrame = 0;
				}
				else if (player.isWalking)
				{
					switch (data->curFrame)
					{
						case 2: data->curFrame = 3; break;
						case 3: data->curFrame = 2; break;
						default: data->curFrame = 2; break;
					}
				}
				else if (player.isPunch)
				{
					switch (data->curFrame)
					{
					case 0: data->curFrame = 7; break;
					case 2: data->curFrame = 7; break;
					case 3: data->curFrame = 7; break;
					case 4: data->curFrame = 7; break;
					case 5: data->curFrame = 7; break;
					case 7: data->curFrame = 8; break;
					case 8: data->curFrame = 9; break;
					case 9: data->curFrame = 10; break;
					case 10: data->curFrame = 7; break;
					}
				}
			}
			else if (player.health == 0)
			{
				switch (data->curFrame)
				{
				case 0: data->curFrame = 11; break;
				case 1: data->curFrame = 11; break;
				case 2: data->curFrame = 11; break;
				case 3: data->curFrame = 11; break;
				case 4: data->curFrame = 11; break;
				case 5: data->curFrame = 11; break;
				case 7: data->curFrame = 11; break;
				case 8: data->curFrame = 11; break;
				case 9: data->curFrame = 11; break;
				case 10: data->curFrame = 11; break;
				case 11: data->curFrame = 12; break;
				case 12: data->curFrame = 13; break;
				case 13: data->curFrame = 0; break;
				default: data->curFrame = 11; break;
				}
			}
			else
			{
				if (player.isStill)
				{
					switch (data->curFrame)
					{
					case 0: data->curFrame = 1; break;
					case 1: data->curFrame = 0; break;
					default: data->curFrame = 0; break;
					}
				}
				else if (player.isWalking)
				{
					switch (data->curFrame)
					{
						case 2: data->curFrame = 3; break;
						case 3: data->curFrame = 4; break;
						case 4: data->curFrame = 5; break;
						case 5: data->curFrame = 2; break;
						default: data->curFrame = 2; break;
					}
				}
			}
			
		}
		else
		{
			data->curFrame = 6;
		}
		
		
		if (data->curFrame >= numFrames) { //stops anim

			data->curFrame = numFrames - 1;
			//data->curFrame = 0;
			data->timeToNextFrame = 0;
			data->isPlaying = false;
		}
		else {
			AnimFrameDef* curFrame
				= &data->def->frames[data->curFrame];
			data->timeToNextFrame
				+= curFrame->frameTime;
		}
	}
}

void animEnemyTick(AnimData* data, float dt) {
	if (!data->isPlaying) {
		return;
	}

	int numFrames = data->def->numFrames;
	data->timeToNextFrame -= dt;
	if (data->timeToNextFrame < 0) {
		//data->curFrame = 0;
		if (strcmp(data->def->name, "Ghost") == 0)
		{
			ghostAnimState(&ghost.anim);
		}
		if (strcmp(data->def->name, "Molly") == 0)
		{
			animWomanState(&woman.anim);
		}
		if (strcmp(data->def->name, "Chopper") == 0)
		{
			animHelicopterState(&helicopter.anim);
		}
		if (strcmp(data->def->name, "fire") == 0)
		{
			animFireState(&fireTile[0].anim);
			animFireState(&fireTile[1].anim);
			animFireState(&fireTile[2].anim);
			animFireState(&fireTile[3].anim);
			animFireState(&fireTile[4].anim);
			animFireState(&fireTile[5].anim);
			animFireState(&fireTile[6].anim);
			animFireState(&fireTile[7].anim);
			animFireState(&fireTile[8].anim);
			animFireState(&fireTile[9].anim);
			animFireState(&fireTile[10].anim);
			animFireState(&fireTile[11].anim);
		}
		//++data->curFrame;
		if (data->curFrame > numFrames) { //stops anim

			data->curFrame = numFrames - 1;
			//data->curFrame = 0;
			data->timeToNextFrame = 0;
			data->isPlaying = false;
		}
		else {
			AnimFrameDef* curFrame
				= &data->def->frames[data->curFrame];
			data->timeToNextFrame
				+= curFrame->frameTime;
		}
	}
}

void animSet(AnimData* anim, AnimDef* toPlay) {
	anim->def = toPlay;
	anim->curFrame = 0;
	anim->timeToNextFrame
		= toPlay->frames[0].frameTime;
	anim->isPlaying = true;
}

void animReset(AnimData* anim) {
	animSet(anim, anim->def);
}

void animDraw(AnimData* anim, int x, int y, int w, int h) {
	AnimDef* def = anim->def;
	int curFrameNum = def->frames[anim->curFrame].frameNum;
		GLuint frameToDraw = sprite[curFrameNum];
		glDrawSprite(frameToDraw, x, y, w, h);
}

void animEnemyDraw(AnimData* anim, int x, int y, int w, int h) {

	AnimDef* def = anim->def;
	int curFrameNum = def->frames[anim->curFrame].frameNum;
	GLuint frameToDraw;
	if (strcmp(def->name, "Ghost") == 0)
	{
		frameToDraw = enemysprite[curFrameNum];
	}
	if (strcmp(def->name, "Molly") == 0)
	{
		frameToDraw = womanSprite[curFrameNum];
	}
	if (strcmp(def->name, "Chopper") == 0)
	{
		frameToDraw = helicopterSprite[curFrameNum];
	}
	if (strcmp(def->name, "fire") == 0)
	{
		frameToDraw = fireSprite[curFrameNum];
	}
	glDrawSprite(frameToDraw, x, y, w, h);
}