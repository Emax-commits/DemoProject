
#include <stdio.h>

//Disable all compiler warning 
#pragma warning(push, 3)
#include <Windows.h>
#pragma warning(pop)


#include "main.h"

HWND gGameWindow;

BOOL gWindowRunning;

GAMEBITMAP gDrawingSurface;

//When you are compiling for an x86 program the Winmain has to be a standard call (__stdcall)
//compiler prolog - This is an automatic generated code that is executed before and after any function
//Type of window call
//__stdcall 2. __cdecl  3. fastcall(this sticks the input parameter of a function to the CPU register. It is mostly used in x64 programs).

int _stdcall WinMain(HINSTANCE Instance,  HINSTANCE PreviousInstance,PSTR Commandline, INT CmdShow)
{
	
		
	UNREFERENCED_PARAMETER(Instance);
	
	UNREFERENCED_PARAMETER(PreviousInstance);

	UNREFERENCED_PARAMETER(Commandline);

	UNREFERENCED_PARAMETER(CmdShow);

	if (IsWindowRunning() == TRUE) {

		MessageBoxA(NULL, "An Instance of this program is already running", "Error!!", MB_ICONEXCLAMATION | MB_OK);

		goto Exit;
	}


	if (CreateDemoFunc()    != ERROR_SUCCESS)
	{
		MessageBoxA(NULL, "Error creating Window", "Failed!!", MB_ICONEXCLAMATION | MB_OK);

		goto Exit;
	}
		//the game resolution -means the number of pixel per square inch
		//

	gDrawingSurface.BitMapInfo.bmiHeader.biSize = sizeof(gDrawingSurface.BitMapInfo.bmiHeader);


	//check NES resolution
	gDrawingSurface.BitMapInfo.bmiHeader.biWidth = GAME_RES_WIDTH;

	gDrawingSurface.BitMapInfo.bmiHeader.biHeight = GAME_RES_HEIGHT;

	gDrawingSurface.BitMapInfo.bmiHeader.biBitCount = GAME_BPP;

	gDrawingSurface.BitMapInfo.bmiHeader.biCompression = BI_RGB;

	gDrawingSurface.BitMapInfo.bmiHeader.biPlanes = 1;

	gDrawingSurface.Memory = VirtualAlloc(NULL, GAME_DRAWING_AREA_MEMORY_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

	if (gDrawingSurface.Memory == NULL) {

		MessageBoxA(NULL, "Memory allocation failed", "Error!!", MB_ICONEXCLAMATION | MB_OK);

		goto Exit;
	}



	MSG message = { 0 };

	///
	///
	/// Create a loop, to access the messages sent by the OS
	/// 
	/// 

	/*while (GetMessageA(&message, NULL, 0, 0) > 0) 
	{	
		TranslateMessage(&message);
		DispatchMessageA(&message);

		}*/ 

	gWindowRunning = TRUE;

	while (gWindowRunning)	//This is the main Game loop
	{
		while (PeekMessageA(&message, gGameWindow, 0, 0, PM_REMOVE))
		{
			DispatchMessageA(&message);
		}

		ProcessPlayerInput();

		RenderGraphicsFrames();

		Sleep(1);
	}
Exit:

	return 0;
}
	///
	///
	/// A callback function for processing the message sent.

LRESULT CALLBACK WindowProc(_In_ HWND hwnd, _In_ UINT umsg, _In_ WPARAM wparam, _In_ LPARAM lparam)
{
	LRESULT Result = 0;

	char buf[12] = { 0 };

	_itoa_s(umsg,buf, _countof(buf), 10);

	OutputDebugStringA(&buf); //This will print out all the numerical representation of all the messages being received by the message loop / pump

	OutputDebugStringA(" \n");



	//let all message sent to the WindowProc be handle as default
	switch (umsg) {

	
		case WM_CLOSE:
			//note if your window proc process this message it should return "0" 
		{
			gWindowRunning = FALSE;

			PostQuitMessage(0);
			break;
		}
			//case WM_CREATE:
			//	//windowMessage_create - to initialise window.
			//	return 0;
			//case WM_PAINT:
			//	//windowMessage_paint - to paint window client area.
			//	return 0;
			//case WM_SIZE:
			//	//windowMessage_size - to set the size and position of the window.
			//	return 0;
			//case WM_DESTROY:
			//	//windowMessage_destroy - to clear up window specific object data.
			//	return 0;

				///
				///For processing other messages.
				/// 
		default:
		{

			Result = DefWindowProcA(hwnd, umsg, wparam, lparam);

			}
				
	}

Exit:

	return Result;

}

DWORD CreateDemoFunc(void) {

	DWORD Result = ERROR_SUCCESS;

	///
			///CREATING A (WINDOW CLASS) DATA STRUCTURE THAT EXPLAIN THE BEHAVIOUR OR ATTRIBUTE OF THE WINDOW. IT IS CALLED THE WINDOWCLASS.
			/// 
			/// WINDOW CLASS
			/// 

	WNDCLASSEXA Wndclass = { 0 };


	Wndclass.cbSize = sizeof(WNDCLASSEXA);

	Wndclass.style = 0;

	Wndclass.lpfnWndProc = WindowProc;

	Wndclass.cbClsExtra = 0;

	Wndclass.cbWndExtra = 0;

	//TO get the the handle to the current executable file.

	Wndclass.hInstance = GetModuleHandleA(NULL);

	Wndclass.hIcon = LoadIconA(NULL, IDI_APPLICATION);

	Wndclass.hIconSm = LoadIconA(NULL, IDI_APPLICATION);

	Wndclass.hCursor = LoadCursorA(NULL, IDC_ARROW);

	Wndclass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	 
	Wndclass.lpszMenuName = NULL;
	
	Wndclass.lpszClassName = GAME_NAME"_WindowClass";

	
 

	///
	///WINDOW CLASS REGISTRATION
	/// 
	/// 
	if (RegisterClassExA(&Wndclass) == 0) {
		
		Result = GetLastError();

		MessageBoxA(NULL, "WNDCLASS Registration failed!", "Error", MB_ICONEXCLAMATION | MB_OK);

		goto Exit;
		   
	}

	//
	//CREATING THE WINDOW!!!!
	//
	//

	//WS - means window style 
	gGameWindow = CreateWindowExA( WS_EX_CLIENTEDGE, Wndclass.lpszClassName, "My First Window Project", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 640, 480, NULL, NULL, GetModuleHandleA(NULL), NULL);

	//CREATION ERROR HANDLER

	if (gGameWindow == NULL)
	{
		Result = GetLastError();

		MessageBoxA(NULL, "Window creation failed!!", "Error", MB_ICONEXCLAMATION | MB_OK);

		goto Exit;

	}


	/// TO DISPLAY THE WINDOW

	//ShowWindow(Windowhandle, TRUE);



Exit:


return(Result);


}

BOOL IsWindowRunning(void)
//creating a function that will restrict you from creating multiple window
{
	//MutEx - means Mutual Exclusion. using c shell analogy
	//Mutex -  is a piece of memory used to get access to resources.
	//A Mutex is used to serialize the access to a file process (INSTANCE OF A WINDOW)
	HANDLE Mutex = NULL;
	

	Mutex = CreateMutexA(NULL, FALSE, GAME_NAME"_Game");

	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		return(TRUE);
	}
	else
	{
		return(FALSE);
	}


}



void ProcessPlayerInput(void)
{
	
	short EscapeKeyIsDown = GetAsyncKeyState(VK_ESCAPE);

	if (EscapeKeyIsDown)
	{
		SendMessageA(gGameWindow, WM_CLOSE, 0, 0);
	}
}


void RenderGraphicsFrames(void) {

}