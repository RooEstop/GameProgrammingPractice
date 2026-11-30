// PacketTester.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>

#include <stdio.h>
#include <tchar.h>

#include "Packet.h"

int main()
{
	//  Protocol ID test
	{
		Packet packet1(1111);
		Packet packet2;

		packet2.setTypeID(2222);

		printf("< Protocol ID test >\n");
		printf("packet1 = %d,     packet2 = %d\n\n", packet1.getTypeID(), packet2.getTypeID());
	}

	//  Data I/O test
	{
		Packet inPacket(1234);
		Packet outPacket;

		{
			int inInt = 10000;
			long inLong = 20000;
			bool inBool = true;
			DWORD inDword = 30000;

			inPacket << inInt << inLong << inBool << inDword;
		}

		outPacket = inPacket;

		printf("< Data In/Output test >\n");

		{
			int outProtocolID = 0;
			int outInt = -1;
			long outLong = -1;
			bool outBool = false;
			DWORD outDword = 0;

			outProtocolID = outPacket.getTypeID();
			printf("Protocol ID : %d\n", outProtocolID);

			outPacket >> outInt >> outLong >> outBool >> outDword;
			printf("Int : %d    Long : %d\nBool : %d    DWORD : %d\n\n", outInt, outLong, outBool, outDword);
		}
	}

	//  Packet buffer test
	{
		Packet inPacket(3333);
		UCHAR inBuffer[PACKETBUFFERSIZE];
		int inBufferSize;

		inPacket << (int)123 << (long)456 << (DWORD)789 << _T("Packet class test");

		inBufferSize = inPacket.getPacketLength();
		::memcpy(inBuffer, inPacket.getPacketBuffer(), inBufferSize);

		printf("< Packet buffer test >\n");

		Packet outPacket;
		int out1, out2, out3;
		TCHAR str[127];

		outPacket.copyToBuffer(inBuffer, inBufferSize);

		outPacket >> out1 >> out2 >> out3 >> str;
		printf("%d - %d -%d - %s\n\n", out1, out2, out3, str);
	}
}
