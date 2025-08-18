#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>

#define DEFAULT_PORT "27015"
#define DEFAULT_BUFLEN 512

#pragma comment(lib, "Ws2_32.lib")

using namespace std;

void showErrorServer(const wchar_t* msg) {
	MessageBox(NULL,msg, NULL, MB_ICONERROR | MB_OK);
}

void startServer() {
	WSAData wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

	if (iResult != 0) {
		showErrorServer(L"WSAStartup failed");
		WSACleanup();

	}


	struct addrinfo* result = NULL;
	struct addrinfo* ptr = NULL;
	struct addrinfo hints;

	ZeroMemory(&hints, sizeof(hints));

	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);

	if (iResult != 0) {
		showErrorServer(L"WSAStartup failed");
		WSACleanup();

	}

	SOCKET ListenSocket = INVALID_SOCKET;

	// Create a SOCKET for the server to listen for client connections

	ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

	if (ListenSocket == INVALID_SOCKET) {
		showErrorServer(L"Error at socket");
		freeaddrinfo(result);
		WSACleanup();
		return;
	}

	iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);

	if (iResult == SOCKET_ERROR) {
		showErrorServer(L"Error binding");
		freeaddrinfo(result);
		closesocket(ListenSocket);
		WSACleanup();
		return;
	}

	freeaddrinfo(result);

	if (listen(ListenSocket, SOMAXCONN) == SOCKET_ERROR) {
		showErrorServer(L"Listen failed with error");
		closesocket(ListenSocket);
		WSACleanup();
		return;
	}

	SOCKET ClientSocket;
	ClientSocket = INVALID_SOCKET;

	ClientSocket = accept(ListenSocket, NULL, NULL);
	if (ClientSocket == INVALID_SOCKET) {
		showErrorServer(L"Error at Client socket");
		closesocket(ListenSocket);
		WSACleanup();
		return;
	}

	closesocket(ListenSocket);

	char recvbuf[DEFAULT_BUFLEN];
	int  iSendResult;
	int recvbuflen = DEFAULT_BUFLEN;


	do {
		iResult = recv(ClientSocket, recvbuf, recvbuflen, 0);
		if (iResult > 0) {
			printf("Bytes received: %d\n", iResult);

			iSendResult = send(ClientSocket, recvbuf, iResult, 0);
			if (iSendResult = send(ClientSocket, recvbuf, iResult, 0));
			if (iSendResult == SOCKET_ERROR) {
				printf("send failed: %d\n", WSAGetLastError());
				closesocket(ClientSocket);
				WSACleanup();
				return;
				
			}
			printf("Bytes sent: %d \n", iSendResult);

		}
		else if (iResult == 0) {
			printf("Connection closing...\n");
		}
		else {
			printf("recv failed: %d \n", WSAGetLastError());
			closesocket(ClientSocket);
			WSACleanup();
			return;
			
		}
	} while (iResult > 0);

	iResult = shutdown(ClientSocket, SD_SEND);
	if (iResult == SOCKET_ERROR) {
		printf("Shutdown failed: %d \n", WSAGetLastError());
		closesocket(ClientSocket);
		WSACleanup();
		return;
	}

	printf("Shutting down...");
}

