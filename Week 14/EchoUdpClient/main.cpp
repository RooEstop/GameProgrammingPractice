// EchoUdpClient.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "ws2_32")
#include <ws2tcpip.h> //inet_pton

int main()
{
	// 가장 단순한 UDP기반 echo 클라이언트 프로그램.
	WSADATA wsaData;
	WSAStartup(0x202, &wsaData);

	SOCKET socketValue = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (socketValue == INVALID_SOCKET)
	{
		printf("소켓 생성 에러: %d\n", WSAGetLastError());
		return 0;
	}

	struct sockaddr_in echoServerAddr;
	memset(&echoServerAddr, 0, sizeof(echoServerAddr));
	echoServerAddr.sin_family = AF_INET;
	inet_pton(AF_INET, "127.0.0.1", &echoServerAddr.sin_addr.s_addr);
	echoServerAddr.sin_port = htons(8699);

	char echoString[] = "Test client message...";
	char echoBuffer[255];
	int echoStringLen = (int)strlen(echoString) + 1;

	// 에코 서버에 메시지를 전송한다.
	if (sendto(socketValue, echoString, echoStringLen, 0, (struct sockaddr*)&echoServerAddr, sizeof(echoServerAddr)) != echoStringLen)
	{
		//에러
		__debugbreak();
		return 0;
	}

	// 에코 서버로부터 메시지가 도착하기를 기다린다.
	struct sockaddr_in fromAddr;
	int fromSize = sizeof(fromAddr);
	int recvStringLen;
	if ((recvStringLen = recvfrom(socketValue, echoBuffer, 255, 0, (struct sockaddr*)&fromAddr, &fromSize)) != echoStringLen)
	{
		//에러
		__debugbreak();
		return 0;
	}

	// 수신된 패킷을 보낸 서버가 에코 서버가 아닐 경우 에러 처리를 한다.
	if (echoServerAddr.sin_addr.s_addr != fromAddr.sin_addr.s_addr)
	{
		printf("받은 패킷이 모르는 곳으로부터 왔음!!");
		return 0;
	}

	// 에코 서버로부터 받은 메시지를 출력한다.
	echoBuffer[recvStringLen] = '\0';
	printf("%d 바이트를 받았음: [%s]\n", recvStringLen, echoBuffer);

	shutdown(socketValue, SD_BOTH);

	closesocket(socketValue);

	WSACleanup();
}
