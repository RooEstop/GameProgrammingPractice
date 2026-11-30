// EchoUdpServer.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "ws2_32")
#include <ws2tcpip.h> //inet_ntop

int main()
{
	//가장 단순한 UDP기반 echo 클라이언트 프로그램.
	WSADATA wsaData;
	WSAStartup(0x202, &wsaData);

	SOCKET listenSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (listenSocket == INVALID_SOCKET)
	{
		printf("소켓 생성 에러: %d\n", WSAGetLastError());
		return 0;
	}

	struct sockaddr_in echoServerAddr;
	memset(&echoServerAddr, 0, sizeof(echoServerAddr));
	echoServerAddr.sin_family = AF_INET;
	echoServerAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	echoServerAddr.sin_port = htons(8699);

	if (bind(listenSocket, (struct sockaddr*)&echoServerAddr, sizeof(echoServerAddr)) != 0)
	{
		printf("바인드 에러: %d\n", WSAGetLastError());
		return 0;
	}
	printf("서버가 준비되었습니다.\n");

	char echoBuffer[255];

	while (1)
	{
		struct sockaddr_in echoClientAddr;
		int clientAddrLen = sizeof(echoClientAddr);

		// 클라이언트로부터 메시지가 도착하기를 기다린다.
		int receiveSize = recvfrom(listenSocket, echoBuffer, 255, 0, (struct sockaddr*)&echoClientAddr, &clientAddrLen);
		if (receiveSize < 0)
			continue;

		char client_ip[20] = { 0 };
		if (inet_ntop(AF_INET, &echoClientAddr.sin_addr, client_ip, sizeof(client_ip)) == NULL) { return false; }
		printf("클라이언트 (ip=%s, port=%d) 로부터, %d 바이트를 받았음: [%s]\n", client_ip, ntohs(echoClientAddr.sin_port), receiveSize, echoBuffer);

		// 받은 메시지를 클라이언트로 되돌려 보낸다.
		if (sendto(listenSocket, echoBuffer, receiveSize, 0, (struct sockaddr*)&echoClientAddr, sizeof(echoClientAddr)) != receiveSize)
		{
			//에러
			__debugbreak();
			break;
		}
	}

	shutdown(listenSocket, SD_BOTH);

	closesocket(listenSocket);

	WSACleanup();
}
