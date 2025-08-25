#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include "server.h"
#define DEFAULT_PORT "27015"
#define DEFAULT_BUFLEN 512

#pragma comment(lib, "Ws2_32.lib")

using namespace std;

struct listenSocketData {
	int iResult;
	SOCKET listenSocket;
};

struct listenSocketData socketData;
void showErrorServer(const wchar_t* msg) {
	MessageBox(NULL,msg, NULL, MB_ICONERROR | MB_OK);
}


SOCKET setupServer() {
	WSAData wsaData;
	
	socketData.iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

	if (socketData.iResult != 0) {
		showErrorServer(L"WSAStartup failed");
		WSACleanup();
		return NULL;
	}


	struct addrinfo* result = NULL;
	struct addrinfo* ptr = NULL;
	struct addrinfo hints;

	ZeroMemory(&hints, sizeof(hints));

	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	socketData.iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);

	if (socketData.iResult != 0) {
		showErrorServer(L"WSAStartup failed");
		WSACleanup();
		return NULL;
	}

	socketData.listenSocket = INVALID_SOCKET;

	// Create a SOCKET for the server to listen for client connections

	socketData.listenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

	if (socketData.listenSocket == INVALID_SOCKET) {
		showErrorServer(L"Error at socket");
		freeaddrinfo(result);
		WSACleanup();
		return NULL;
	}

	socketData.iResult = bind(socketData.listenSocket, result->ai_addr, (int)result->ai_addrlen);

	if (socketData.iResult == SOCKET_ERROR) {
		showErrorServer(L"Error binding");
		freeaddrinfo(result);
		closesocket(socketData.listenSocket);
		WSACleanup();
		return NULL;
	}

	freeaddrinfo(result);

	if (listen(socketData.listenSocket, SOMAXCONN) == SOCKET_ERROR) {
		showErrorServer(L"Listen failed with error");
		closesocket(socketData.listenSocket);
		WSACleanup();
		return NULL;
	}

	return socketData.listenSocket;
}

void showMessageChat(HWND hChat, wchar_t* msg, int len) {
	wchar_t* msgSent = (wchar_t*) malloc((sizeof(wchar_t) * len) + 6);
	wchar_t* tempPtr = msgSent;
	int index = 0;
	while(index != len){
		*msgSent = *msg;
		msg++;
		msgSent++;
		index++;
	}

	*msgSent = L'\r';
	msgSent++;
	*msgSent = L'\n';
	msgSent++;
	*msgSent = L'\0';
	msgSent = tempPtr;
	SendMessage(hChat, EM_SETSEL, (WPARAM)GetWindowTextLengthW(hChat), (LPARAM)GetWindowTextLengthW(hChat));
	SendMessage(hChat, EM_REPLACESEL, 0, (LPARAM)msgSent);
}



void startServer(HWND hChat) {	
	setupServer();
	SOCKET ClientSocket;
	ClientSocket = INVALID_SOCKET;

	char recvbuf[DEFAULT_BUFLEN];
//	char* initialChar = recvbuf;
	int  iSendResult;
	int recvbuflen = DEFAULT_BUFLEN;

	fd_set currentSockets, readySockets;

	FD_ZERO(&currentSockets);
	FD_SET(socketData.listenSocket, &currentSockets);
	while(true) {

		readySockets = currentSockets;
		if (select(0, &readySockets, NULL, NULL, NULL) > 0) {
			ClientSocket = accept(socketData.listenSocket, NULL, NULL);
			if (ClientSocket == INVALID_SOCKET) {
				showErrorServer(L"Error at Client socket");
				closesocket(socketData.listenSocket);
				WSACleanup();
				return;
			}
			FD_SET(ClientSocket, &currentSockets);
			socketData.iResult = recv(ClientSocket, recvbuf, recvbuflen, 0);
			int len = socketData.iResult;
			recvbuf[len] = '\0';
			wchar_t wbuf[DEFAULT_BUFLEN];
			MultiByteToWideChar(CP_UTF8, 0, recvbuf, -1, wbuf, DEFAULT_BUFLEN);
			showMessageChat(hChat, wbuf, wcslen(wbuf));

			if (socketData.iResult > 0) {
				printf("Bytes received: %d\n", socketData.iResult);
			}
			else if (socketData.iResult == 0) {
				printf("Connection closing...\n");
			}
			else {
				printf("recv failed: %d \n", WSAGetLastError());
				closesocket(ClientSocket);
				WSACleanup();
				return;

			}		
			
		}
	}

	socketData.iResult = shutdown(ClientSocket, SD_SEND);
	if (socketData.iResult == SOCKET_ERROR) {
		printf("Shutdown failed: %d \n", WSAGetLastError());
		closesocket(ClientSocket);
		WSACleanup();
		return;
	}

	printf("Shutting down...");
}

