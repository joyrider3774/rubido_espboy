#ifndef COMMONVARS_H
#define COMMONVARS_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include "framebuffer.h"
#include "cselector.h"
#include "cmainmenu.h"
#include "lib/ESPboyInit.h"

typedef struct CBoardParts CBoardParts;
typedef struct CPeg CPeg;
typedef struct SPoint SPoint;
typedef struct CSelector CSelector;



// The diffrent difficultys
#define VeryEasy 0
#define Easy 1
#define Hard 2
#define VeryHard 3

// The diffrent gameStates possible in the game
#define GSQuit 0
#define GSGame 1 
#define GSTitleScreen 2
#define GSDifficultySelect 3 
#define GSCredits 4

#define GSInitDiff 50

#define GSGameInit (GSGame + GSInitDiff)
#define GSTitleScreenInit (GSTitleScreen + GSInitDiff)
#define GSDifficultySelectInit (GSDifficultySelect + GSInitDiff)
#define GSCreditsInit (GSCredits + GSInitDiff)

// window size
#define WINDOW_WIDTH 128
#define WINDOW_HEIGHT 128

//game defines
#define NrOfRows 9
#define NrOfCols 9
#define TileWidth 13
#define TileHeight 13
#define IDPeg 1
#define XOffSet 4
#define YOffSet 5

#define FPS 30

#define COLOR_BACKGROUND rgb565(100,120,255)
#define COLOR_FOREGROUND rgb565(0,10,255)
#define COLOR_TRANSPARENT rgb565(0,11,255)


extern Framebuffer *fb;

//game
extern CSelector *GameSelector;
extern bool PrintFormShown;
extern int Moves;
extern int BestPegsLeft[4]; // array that holds the best amount of pegs left for each difficulty
extern int Difficulty;
extern CBoardParts* BoardParts; // boardparts instance that will hold all the boardparts

//titlescreen
extern CMainMenu* Menu;

//main
extern uint8_t prevButtons, currButtons;
extern unsigned int prevLogTime;
extern unsigned int FrameTime, Frames;
extern bool debugMode;
extern int GameState; // the game state
extern ESPboyInit myESPboy;
#endif