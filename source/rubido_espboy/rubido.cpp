#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sound.h"
#include "cboardparts.h"
#include "cmainmenu.h"
#include "cpeg.h"
#include "cselector.h"
#include "commonvars.h"
#include "framebuffer.h"
#include "lib/ESPboyInit.h"

#include "images/veryeasy1_RGB565_LE.h"
#include "images/veryhard1_RGB565_LE.h"
#include "images/hard1_RGB565_LE.h"
#include "images/easy1_RGB565_LE.h"
#include "images/credits_RGB565_LE.h"
#include "images/infoeasy_RGB565_LE.h"
#include "images/infohard_RGB565_LE.h"
#include "images/infoveryeasy_RGB565_LE.h"
#include "images/infoveryhard_RGB565_LE.h"
#include "images/background_RGB565_LE.h"

// Load the settings, if there isn't a settings file, set some initial values
void LoadSettings()
{
	// SDFile* SettingsFile;
	// SettingsFile = pd->file->open("settings.dat", kFileReadData);
	// if (SettingsFile)
	// {
	// 	pd->file->read(SettingsFile, &BestPegsLeft[VeryEasy], sizeof(int));
	// 	pd->file->read(SettingsFile, &BestPegsLeft[Easy], sizeof(int));
	// 	pd->file->read(SettingsFile, &BestPegsLeft[Hard], sizeof(int));
	// 	pd->file->read(SettingsFile, &BestPegsLeft[VeryHard], sizeof(int));
	// 	int tmp;
	// 	pd->file->read(SettingsFile, &tmp, sizeof(int));
	// 	setSoundOn(tmp);
	// 	pd->file->read(SettingsFile, &tmp, sizeof(int));
	// 	setMusicOn(tmp);
	// 	pd->file->close(SettingsFile);
	// }
	// else
	// {
		BestPegsLeft[VeryEasy] = 0;
		BestPegsLeft[Easy] = 0;
		BestPegsLeft[Hard] = 0;
		BestPegsLeft[VeryHard] = 0;
		setSoundOn(true);
	//}
}

// Save the settings
void SaveSettings()
{
	// SDFile* SettingsFile;
	// SettingsFile = pd->file->open("settings.dat", kFileWrite);
	// if (SettingsFile)
	// {
	// 	pd->file->write(SettingsFile, &BestPegsLeft[VeryEasy], sizeof(int));
	// 	pd->file->write(SettingsFile, &BestPegsLeft[Easy], sizeof(int));
	// 	pd->file->write(SettingsFile, &BestPegsLeft[Hard], sizeof(int));
	// 	pd->file->write(SettingsFile, &BestPegsLeft[VeryHard], sizeof(int));
	// 	int tmp = isSoundOn();
	// 	pd->file->write(SettingsFile, &tmp, sizeof(int));
	// 	tmp = isMusicOn();
	// 	pd->file->write(SettingsFile, &tmp, sizeof(int));
	// 	pd->file->close(SettingsFile);
	// }
}

void resetGlobals()
{
	PrintFormShown = false;
	Difficulty = VeryEasy;
	Moves = 0;
	GameState = GSTitleScreenInit;
}

void setupGame()
{
	resetGlobals();
	initSound();
	LoadSettings();
	BoardParts = CBoardParts_Create();
	Menu = CMainMenu_Create();
	GameSelector = CSelector_Create(4,4);
}

void terminateGame()
{
	CBoardParts_Destroy(BoardParts);
	CMainMenu_Destroy(Menu);
	CSelector_Destroy(GameSelector);
	SaveSettings();
}

// procedure that calculates how many moves are possible in the current board state
// we can simply do this by checking all parts and see if they can move to all directions
// the canmoveto method in CPegs is does all the checking
int MovesLeft()
{
    CPeg *BoardPart ;
    int TmpMoves=0,Y,X;
    for (Y=0;Y<NrOfRows;Y++)
        for (X=0;X<NrOfCols;X++)
        {
            BoardPart = CBoardParts_GetPart(BoardParts, X,Y);
            // if there is a boardpart on that X,Y Coordinate
            // check all direction if we can move to that if so increases the movesleft
            if (BoardPart)
            {
                if (CPeg_CanMoveTo(BoardPart,X+2,Y,false))
                    TmpMoves++;
                if (CPeg_CanMoveTo(BoardPart,X-2,Y,false))
                    TmpMoves++;
                if (CPeg_CanMoveTo(BoardPart,X,Y-2,false))
                    TmpMoves++;
                if (CPeg_CanMoveTo(BoardPart,X,Y+2,false))
                    TmpMoves++;
                if (CPeg_CanMoveTo(BoardPart,X+2,Y-2,false))
                    TmpMoves++;
                if (CPeg_CanMoveTo(BoardPart,X+2,Y+2,false))
                    TmpMoves++;
                if (CPeg_CanMoveTo(BoardPart,X-2,Y+2,false))
                    TmpMoves++;
                if (CPeg_CanMoveTo(BoardPart,X-2,Y-2,false))
                    TmpMoves++;
            }
        }
    return TmpMoves;
}

// Procedure that counts how many pegs are left on the board (animphase must be lower then 2 io a red or blue peg)
int PegsLeft()
{
    CPeg *BoardPart ;
    int Pegs=0,Y,X;
    for (Y=0;Y<NrOfRows;Y++)
        for (X=0;X<NrOfCols;X++)
        {
            BoardPart = CBoardParts_GetPart(BoardParts,X,Y);
            if (BoardPart)
                if ((CPeg_GetType(BoardPart) == IDPeg) && (CPeg_GetAnimPhase(BoardPart) < 2))
                    Pegs++;
        }
    return Pegs;
}

// procedure that draws the board, boardparts info and a boxed message over the playfield
// and waits till the A button is pressed

void PrintForm(const char *msg)
{
	const int x = 4;
	const int y = 30;
	const int w = 120;
	const int h = 62;
	PrintFormShown = true;
	bufferFillRect(fb,x,y,w,h,COLOR_BACKGROUND);
	bufferDrawRect(fb,x,y,w,h,COLOR_FOREGROUND);
	bufferDrawRect(fb,x+1,y+1,w-1,h-1,COLOR_FOREGROUND);
	bufferPrint(fb,x+4,y+4,msg,COLOR_FOREGROUND,COLOR_FOREGROUND,1,font);
}

// this will ceate the initial board state, io a cross of pegs, with the middle on being empty (=animphase 6)
void InitBoard()
{
	CBoardParts_RemoveAll(BoardParts);
    int X,Y;
    for (Y=0;Y < NrOfRows;Y++)
        for (X=0;X < NrOfCols;X++)
        {
            if ((Y < 3) && (X > 2) && (X < 6))
                CBoardParts_Add(BoardParts,CPeg_Create(X,Y));
             if ((Y > 2) && (Y <6))
                CBoardParts_Add(BoardParts,CPeg_Create(X,Y));
            if ((Y > 5) && (X > 2) && (X <6))
                CBoardParts_Add(BoardParts,CPeg_Create(X,Y));
        }
     CPeg_SetAnimPhase(CBoardParts_GetPart(BoardParts,4,4), 6);

}

// Checks if we won the game
bool IsWinningGame()
{
    if (PegsLeft() == 1) //must be 1 peg left
    {
        if ((Difficulty == VeryHard) || (Difficulty == Easy))
        {
            if(CPeg_GetAnimPhase(CBoardParts_GetPart(BoardParts,4,4)) < 2) // must be in the middle with veryhard or easy
                return true;
            else
                return false;
        }
        else
            return true;
    }
    else
        return false;
}

void GameInit()
{
	CSelector_SetPosition(GameSelector, 4, 4);
	InitBoard();
    Moves = 0;
	SelectMusic(musStart, 0);
	PrintFormShown = false;
}

// The main Game Loop
void Game()
{
	if (GameState == GSGameInit)
	{
		GameInit();
		GameState -= GSInitDiff;
	}
	bufferDrawImage(fb,0,0,background_data, background_width, background_height, false, true, false);
	char Msg[100];

	// Write some info to the screen
	sprintf(Msg, "Mvs L\n%d", MovesLeft());
	bufferPrint(fb, 2,87, Msg, 0,0,1,font);
	
	sprintf(Msg, "Mvs\n%d", Moves);
	bufferPrint(fb,2,105, Msg, 0,0,1,font);

	sprintf(Msg, "Pegs\n%d", PegsLeft());
	bufferPrint(fb, 86,87, Msg, 0, 0,1,font);

	// Only show best pegs if it isn't 0
	if (BestPegsLeft[Difficulty] != 0)
	{
		sprintf(Msg, "Best\n%d", BestPegsLeft[Difficulty]);
		bufferPrint(fb,86,105, Msg, 0, 0,1,font);
	}
	CBoardParts_Draw(BoardParts);
	CSelector_Draw(GameSelector);

	//need to repeat showing it until it's no longer shown
	if (PrintFormShown)
	{
		// if it's the winning game play the winning sound and show the form with the winning message
		if (IsWinningGame())
		{
			PrintForm("Congrats you have\nsolved the puzzle!\nTry a new\ndifficulty!\n\n(A) to continue");
		}
		else // show the loser messager, play loser sound
		{
			PrintForm("You could not\nsolve the puzzle!\nDo not give up,\ntry it again!\n\n(A) to continue");
		}
	}

	if((currButtons & PAD_LEFT) && !(prevButtons & PAD_LEFT))
		if (!PrintFormShown)
			CSelector_SetPosition(GameSelector, CSelector_GetPosition(GameSelector).X - 1, CSelector_GetPosition(GameSelector).Y);

	if((currButtons & PAD_RIGHT) && !(prevButtons & PAD_RIGHT))
		if (!PrintFormShown)
			CSelector_SetPosition(GameSelector, CSelector_GetPosition(GameSelector).X + 1, CSelector_GetPosition(GameSelector).Y);

	if((currButtons & PAD_UP) && !(prevButtons & PAD_UP))
		if (!PrintFormShown)
			CSelector_SetPosition(GameSelector, CSelector_GetPosition(GameSelector).X, CSelector_GetPosition(GameSelector).Y - 1);

	if((currButtons & PAD_DOWN) && !(prevButtons & PAD_DOWN))
		if (!PrintFormShown)
			CSelector_SetPosition(GameSelector, CSelector_GetPosition(GameSelector).X, CSelector_GetPosition(GameSelector).Y + 1);

	
	if((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC))
	{
		GameState = GSTitleScreenInit;
		PrintFormShown = false;
		playMenuBackSound();
	}

	if((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT))
	{
		if (PrintFormShown)
		{
			GameState = GSTitleScreenInit;
			PrintFormShown = false;
			playMenuAcknowlege();
		}
		else
		{
			if (GameSelector->HasSelection) // if we have a selection
			{
				// see if the selected boardpart can move to the current position
				if (CPeg_CanMoveTo(CBoardParts_GetPart(BoardParts, CSelector_GetSelection(GameSelector).X, CSelector_GetSelection(GameSelector).Y), CSelector_GetPosition(GameSelector).X, CSelector_GetPosition(GameSelector).Y, true))
				{
					playGameAction();
					//if so play a sound, increase the moves, set the selected part to empty and the current part to red
					Moves++;
					CPeg_SetAnimPhase(CBoardParts_GetPart(BoardParts, CSelector_GetSelection(GameSelector).X, CSelector_GetSelection(GameSelector).Y), 6);
					CPeg_SetAnimPhase(CBoardParts_GetPart(BoardParts, CSelector_GetPosition(GameSelector).X, CSelector_GetPosition(GameSelector).Y), 0);
					// if no moves are left see if the best pegs left value for the current difficulty is
					// greater if so set te new value
					if (MovesLeft() == 0)
					{
						if (BestPegsLeft[Difficulty] != 0)
						{
							if (PegsLeft() < BestPegsLeft[Difficulty])
								BestPegsLeft[Difficulty] = PegsLeft();
						}
						else
							BestPegsLeft[Difficulty] = PegsLeft();
						SaveSettings();
						// if it's the winning game play the winning sound and show the form with the winning message
						if (IsWinningGame())
						{
							SelectMusic(musWinner, 0);
							PrintFormShown = true;
						}
						else // show the loser messager, play loser sound
						{
							SelectMusic(musLoser, 0);
							PrintFormShown = true;
						}
					}

				}
				else // if we can't move to the spot, play the wrong move sound, and reset the selection to a red peg (instead of blue / selected)
				{
					CPeg_SetAnimPhase(CBoardParts_GetPart(BoardParts, CSelector_GetSelection(GameSelector).X, CSelector_GetSelection(GameSelector).Y), 0);
					playErrorSound();
				}
				CSelector_DeSelect(GameSelector); // deselect the selection
			}
			else // we didn't have a selection, set the new selection
			{
				if (CPeg_GetAnimPhase(CBoardParts_GetPart(BoardParts, CSelector_GetPosition(GameSelector).X, CSelector_GetPosition(GameSelector).Y)) == 0)
				{
					playGameAction();
					CPeg_SetAnimPhase(CBoardParts_GetPart(BoardParts, CSelector_GetPosition(GameSelector).X, CSelector_GetPosition(GameSelector).Y), 1);
					CSelector_Select(GameSelector);
				}

			}
		}
	}
}

void TitleScreenInit()
{

}

// main title screen loop
void TitleScreen()
{
	if(GameState == GSTitleScreenInit)
	{
		TitleScreenInit();
		GameState -= GSInitDiff;
	}

	if((currButtons & PAD_DOWN) && !(prevButtons & PAD_DOWN))
	{
		CMainMenu_NextItem(Menu);
	}
	if((currButtons & PAD_UP) && !(prevButtons & PAD_UP))
	{
		CMainMenu_PreviousItem(Menu);
	}
	if((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT))
	{
		playMenuAcknowlege();
		switch (CMainMenu_GetSelection(Menu))
		{
			case 1:
				GameState = GSDifficultySelectInit;
				break;
			case 2:
				GameState = GSCreditsInit;
				break;
		}
	}
	CMainMenu_Draw(Menu);
}

void DifficultySelectInit()
{
}

// Main difficulty select loop
void DifficultySelect()
{
	if(GameState == GSDifficultySelectInit)
	{
		DifficultySelectInit();
		GameState -= GSInitDiff;
	}


	if((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC))
	{
		GameState = GSTitleScreenInit;
		playMenuBackSound();
	}
	
	if((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT))
	{
		playMenuAcknowlege();
		GameState = GSGameInit;
	}
	
	if((currButtons & PAD_LEFT) && !(prevButtons & PAD_LEFT))
	{
		playMenuSelectSound();
		if (Difficulty == VeryHard)
		{
			Difficulty = Hard;
		}
		else
			if (Difficulty == Hard)
			{
				Difficulty = Easy;
			}
			else
				if (Difficulty == Easy)
				{
					Difficulty = VeryEasy;
				}
				else
					if (Difficulty == VeryEasy)
						Difficulty = VeryHard;
	}
	
	if((currButtons & PAD_RIGHT) && !(prevButtons & PAD_RIGHT))
	{
		playMenuSelectSound();
		if (Difficulty == VeryEasy)
		{
			Difficulty = Easy;
		}
		else
			if (Difficulty == Easy)
			{
				Difficulty = Hard;
			}
			else
				if (Difficulty == Hard)
				{
					Difficulty = VeryHard;
				}
				else
					if (Difficulty == VeryHard)
						Difficulty = VeryEasy;
	}
	
	// decide what we draw to the buffer based on the difficuly
	switch(Difficulty)
	{
		case VeryEasy:
			bufferDrawImage(fb, 0, 0, infoveryeasy_data, infoveryeasy_width, infoveryeasy_height, false, true, false);
			bufferDrawImageTransparent(fb, WINDOW_WIDTH / 2 - veryeasy1_width / 2, 19, veryeasy1_data, veryeasy1_width, veryeasy1_height, false, true, false,COLOR_TRANSPARENT);
			break;
		case Easy:
			bufferDrawImage(fb, 0, 0, infoeasy_data, infoeasy_width, infoeasy_height, false, true, false);
			bufferDrawImageTransparent(fb, WINDOW_WIDTH / 2 - easy1_width / 2, 19, easy1_data, easy1_width, easy1_height, false, true, false,COLOR_TRANSPARENT);
		break;
		case Hard:
			bufferDrawImage(fb, 0, 0, infohard_data, infohard_width, infohard_height, false, true, false);
			bufferDrawImageTransparent(fb, WINDOW_WIDTH / 2 - hard1_width / 2, 19, hard1_data, hard1_width, hard1_height, false, true, false,COLOR_TRANSPARENT);
			break;
		case VeryHard:
			bufferDrawImage(fb, 0, 0, infoveryhard_data, infoveryhard_width, infoveryhard_height, false, true, false);
			bufferDrawImageTransparent(fb, WINDOW_WIDTH / 2 - veryhard1_width / 2, 19, veryhard1_data, veryhard1_width, veryhard1_height, false, true, false,COLOR_TRANSPARENT);
			break;

	}
}

void CreditsInit()
{
}

//Main Credits loop, will just show an image and wait for a button to be pressed
void Credits()
{
	if (GameState == GSCreditsInit)
	{
		CreditsInit();
		GameState -= GSInitDiff;
	}

	if(((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT)) ||
		((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC)))
		{
			playMenuAcknowlege();
			GameState = GSTitleScreenInit;
		}
	bufferDrawImage(fb,0,0,credits_data, credits_width, credits_height, false, true, false);
}

void mainLoop(void)
{
    switch(GameState)
    {
		case GSGameInit:
        case GSGame :
            Game();
            break;
		case GSTitleScreenInit:
        case GSTitleScreen:
            TitleScreen();
            break;
		case GSDifficultySelectInit:
        case GSDifficultySelect:
            DifficultySelect();
            break;
		case GSCreditsInit:
        case GSCredits:
            Credits();
            break;
		default:
			break;
    }
}
