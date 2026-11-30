// EchoTcpServer.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "ws2_32")
#include <ws2tcpip.h> //inet_ntop

int main()
{
	//가장 단순한 TCP기반 echo 서버 프로그램.
	WSADATA wsaData;
	::WSAStartup(0x202, &wsaData);

	SOCKET socketClient = INVALID_SOCKET;
	SOCKET socketListen = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (socketListen == INVALID_SOCKET) {
		printf("소켓 생성 에러: %d\n", ::WSAGetLastError());
		return 0;
	}

	struct sockaddr_in serverAddr;
	::memset(&serverAddr, 0, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = ::htonl(INADDR_ANY);
	serverAddr.sin_port = ::htons(8600);

	if (::bind(socketListen, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
		printf("바인드 에러: %d\n", ::WSAGetLastError());
		return 0;
	}

	if (::listen(socketListen, SOMAXCONN) == SOCKET_ERROR) {
		printf("리슨 에러: %d\n", ::WSAGetLastError());
		return 0;
	}
	printf("서버가 준비되었습니다.\n");

	while (1) {
		// 접속 처리, 클라이언트는 하나만 받는다.
		if (socketClient == INVALID_SOCKET) {
			fd_set fds;
			FD_ZERO(&fds);
			FD_SET(socketListen, &fds);
			struct timeval tv = { 0, 100 }; //0.1초.
			::select(0, &fds, 0, 0, &tv);
			if (FD_ISSET(socketListen, &fds)) {
				struct sockaddr_in fromAddr;
				int size = sizeof(fromAddr);

				socketClient = ::accept(socketListen, (struct sockaddr*)&fromAddr, &size);

				char client_ip[20] = { 0 };
				if (inet_ntop(AF_INET, &fromAddr.sin_addr, client_ip, sizeof(client_ip)) == NULL) { return false; }
				printf("클라이언트 수락: ip=%s, port=%d\n", client_ip, ntohs(fromAddr.sin_port));
			}
		}
		else {
			// 접속이 이루어진 후에는 Echo 통신을 한다.
			char recvBuffer[127];
			int recvBytes = ::recv(socketClient, recvBuffer, 127, 0);
			printf("%d 바이트를 받았음: %s\n", recvBytes, recvBuffer);

			::send(socketClient, recvBuffer, recvBytes, 0);

			// 통신이 끝난 후에는 클라이언트의 접속을 해제한다.
			::shutdown(socketClient, SD_BOTH);
			::closesocket(socketClient);
			socketClient = INVALID_SOCKET;
		}
	}

	::WSACleanup();
}
