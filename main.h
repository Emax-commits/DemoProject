#pragma once
//This means that in a case where by this header file is not included in the main file, it should be included not more than once.

#define GAME_NAME "Gamify"

#define GAME_RES_WIDTH 384

#define GAME_RES_HEIGHT 216

#define GAME_BPP		32

#define GAME_DRAWING_AREA_MEMORY_SIZE  (GAME_RES_WIDTH * GAME_RES_HEIGHT * (GAME_BPP / 8))

LRESULT CALLBACK WindowProc(_In_ HWND hwnd, _In_ UINT umsg, _In_ WPARAM wparam, _In_ LPARAM lparam);

DWORD CreateDemoFunc(void);

typedef struct {
	BITMAPINFO BitMapInfo;


	void* Memory;

}GAMEBITMAP;

//Creating a function that will restrict creation of multiple window of a program.

BOOL IsWindowRunning(void);


void ProcessPlayerInput(void);

void RenderGraphicsFrames(void);