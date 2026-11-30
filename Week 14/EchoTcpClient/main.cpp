// EchoTcpClient.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "ws2_32")
#include <ws2tcpip.h> //inet_pton

int main()
{
	//가장 단순한 TCP기반 echo 클라이언트 프로그램.
	WSADATA wsaData;
	SOCKET socketConnect;
	struct sockaddr_in serverAddr;

	::WSAStartup(0x202, &wsaData);

	socketConnect = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (socketConnect == INVALID_SOCKET) {
		printf("소켓 생성 에러: %d\n", ::WSAGetLastError());
		return 0;
	}

	// 접속할 서버의 정보를 설정한다.
	::memset(&serverAddr, 0, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET;
	inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr.s_addr);
	serverAddr.sin_port = ::htons(8700);

	if (::connect(socketConnect, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
		printf("서버와 연결할 수 없음 - 서버를 먼저 실행하세요: %d\n", ::WSAGetLastError());
		return 0;
	}

	// 서버와 통신을 한다.
	{
		char sendBuffer[127] = "[클라이언트가 보낸 메시지]";
		int sentBytes = ::send(socketConnect, sendBuffer, (int)strlen(sendBuffer) + 1, 0);
		printf("%d 바이트를 보냈음: %s\n", sentBytes, sendBuffer);

		char recvBuffer[127];
		int recvBytes = ::recv(socketConnect, recvBuffer, 127, 0);
		printf("%d 바이트를 받았음: %s\n", recvBytes, recvBuffer);
	}

	::shutdown(socketConnect, SD_BOTH);
	::closesocket(socketConnect);
	::WSACleanup();
}
