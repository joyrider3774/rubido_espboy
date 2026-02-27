#include <stdlib.h>
#include <float.h>
#include <math.h>
#include <string.h>
#include "commonvars.h"
#include "sound.h"
#include "rubido.h"
#include "framebuffer.h"
#include "lib/ESPboyInit.h"
#include "lib/ESPboyInit.cpp"
#include "lib/ESPboyMCP.cpp"
#include "lib/ESPboyLED.cpp"

ESPboyInit myESPboy;
const uint16_t timePerFrame =  1000000 / FPS; 
static float frameRate = 0;
static uint32_t currentTime = 0, lastTime = 0, frameTime = 0;
static bool endFrame = true;

uint32_t getFreeRam() { 
  return ESP.getFreeHeap();
}

void printDebugCpuRamLoad()
{
    if(debugMode)
    {
        int currentFPS = (int)frameRate;
        char debuginfo[80];
        
        int fps_int = (int)frameRate;
        int fps_frac = (int)((frameRate - fps_int) * 100);
        sprintf(debuginfo, "F:%3d.%2d R:%3d ", fps_int, fps_frac, getFreeRam());
        //Serial.println(debuginfo); 
        bufferPrint(fb, 0, 0, debuginfo, myESPboy.tft.color565(255,255,255), myESPboy.tft.color565(0,0,0), 1, font);
    }
}



void setup()
{   
    myESPboy.begin("Rubido v1.0");
    fb = createFramebuffer(myESPboy.tft.width(), myESPboy.tft.height(), true, false);
    initMusic();
    initSound();
    setSoundOn(true);
    setMusicOn(true);
    setupGame();
    currentTime = micros();
    lastTime = 0;
}

void loop()
{
    currentTime = micros();
    frameTime  = currentTime - lastTime;  
    if((frameTime < timePerFrame) || !endFrame)
       return;     
    endFrame = false;
    frameRate = 1000000.0 / frameTime;
    lastTime = currentTime;
    musicTimer();
    prevButtons = currButtons;
    currButtons = myESPboy.getKeys();
    
    if((currButtons & PAD_UP) && (currButtons & PAD_DOWN) && !(prevButtons & PAD_DOWN))
        debugMode = !debugMode;
    
    mainLoop();

    printDebugCpuRamLoad();
    myESPboy.tft.pushImage(0,0,fb->width,fb->height,fb->buffer);
    endFrame = true;
}
