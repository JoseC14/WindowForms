
#include <Windows.h>
#include <iostream>
#include <thread>
#include <vector>
#include "server.h"
#define START_SERVER 1
#define STOP_SERVER 2
#define MESSAGE_SENT 3

#define SEND_MESSAGE 1

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);
void addMenu(HWND hWnd);
void addControls(HWND hWnd);
void serverStarted(HWND hWnd);
void sendMessage();
HMENU hMenu;
HWND hMainWindow, hEdit, hButtonSent, hChat;


using namespace std;

wchar_t lineBreak[2] = { '\r', '\n' };
wchar_t chatMsg[100];
vector<wchar_t*> chatText;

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
		{
			thread tServer(startServer, hChat);
			tServer.detach();
			serverStarted(hWnd);
			break;
		}
		case BN_CLICKED:
			sendMessage();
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
	hChat = CreateWindowW(L"Edit", L"", WS_VISIBLE | WS_CHILD | ES_MULTILINE | ES_WANTRETURN | ES_READONLY | WS_BORDER | ES_AUTOVSCROLL, 10, 10, 300, 350, hWnd, NULL, NULL, NULL);
	hButtonSent = CreateWindowW(L"BUTTON", L"Send", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 325, 402, 70, 30, hWnd, NULL, NULL, NULL);
	hEdit = CreateWindowW(L"Edit", L"", WS_VISIBLE | WS_CHILD |  WS_BORDER| ES_AUTOVSCROLL, 10, 402, 300, 30, hWnd, NULL, NULL, NULL);
}

void sendMessage() {

	GetWindowTextW(hEdit, chatMsg, GetWindowTextLengthW(hEdit) + 1);
	wcsncat_s(chatMsg, lineBreak, 2);
	SendMessage(hChat, EM_SETSEL, (WPARAM)GetWindowTextLengthW(hChat), (LPARAM)GetWindowTextLengthW(hChat));
	SendMessage(hChat, EM_REPLACESEL, 0, (LPARAM)chatMsg);
	SetWindowTextW(hEdit, L"");

}
