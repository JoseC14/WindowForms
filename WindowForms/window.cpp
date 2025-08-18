
#include <Windows.h>
#include <iostream>
#include <thread>
#include "server.h"
#define START_SERVER 1
#define STOP_SERVER 2
#define MESSAGE_SENT 3


LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);
void addMenu(HWND hWnd);
void addControls(HWND hWnd);
void serverStarted(HWND hWnd);
HMENU hMenu;
HWND hMainWindow, hEdit, hButtonSent;
using namespace std;


int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
	WNDCLASSW wc = {  };

	wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hInstance = hInstance;
	wc.lpszClassName = L"MinhaClasse";

	wc.lpfnWndProc = WindowProcedure;

	if (!RegisterClassW(&wc)) {
		cout << "Could not register class" << endl;
		return 1;
	
	}

	hMainWindow = CreateWindowW(L"MinhaClasse", L"My Window", WS_CAPTION | WS_VISIBLE | WS_SYSMENU | WS_MINIMIZEBOX, 100, 100, 500, 500, NULL,NULL,hInstance, NULL);
	MSG msg = { };


	while (GetMessage(&msg, NULL, NULL, NULL)) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	
	return 0;
}

LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp) {
	switch (msg) {
	case WM_COMMAND:
		switch (wp) {
		case START_SERVER:
			thread tServer(startServer);
			tServer.detach();
			serverStarted(hWnd);
			break;
		}
		break;
	case WM_CREATE:
		addMenu(hWnd);
		addControls(hWnd);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	default:
		return DefWindowProcW(hWnd, msg, wp, lp);
		
	}
}

void addMenu(HWND hWnd) {
	hMenu = CreateMenu();
	AppendMenu(hMenu, MF_STRING, START_SERVER, L"Start Server");
	SetMenu(hWnd,hMenu);
}

void serverStarted(HWND hWnd) {
	RemoveMenu(hMenu, 0, MF_BYPOSITION);
	AppendMenu(hMenu, MF_STRING, STOP_SERVER, L"Stop Server");
	SetMenu(hWnd, hMenu);
}


void addControls(HWND hWnd) {
	hButtonSent = CreateWindowW(L"BUTTON", L"Send", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 325, 402, 70, 30, hWnd, NULL, NULL, NULL);
	hEdit = CreateWindowW(L"Edit", L"", WS_VISIBLE | WS_CHILD | ES_MULTILINE | WS_BORDER| ES_AUTOVSCROLL, 10, 402, 300, 30, hWnd, NULL, NULL, NULL);
}

