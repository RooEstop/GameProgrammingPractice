#include <windows.h>
#include <stdio.h>
#include <string>

#define ThreadCount 4

using namespace std;

// 스레드에서 실행할 함수
DWORD WINAPI ThreadFunc(LPVOID lpParam) {
    string threadNum = *(string*)lpParam;
    printf("스레드 %s 실행 중...\n", threadNum.c_str());
    Sleep(1000); // 1초 동안 작업
    printf("스레드 %s 종료!\n", threadNum.c_str());
    return 0;
}

int main() {
    HANDLE hThreads[ThreadCount]; // 스레드 핸들을 저장할 배열
    DWORD threadIDs[ThreadCount]; // 스레드 ID 저장
    std::string params[ThreadCount] = { "1st", "2nd", "3rd", "4th"};

    // 세 개의 스레드 생성
    for (int i = 0; i < ThreadCount; i++) {
        hThreads[i] = CreateThread(
            NULL,          // 기본 보안 속성
            0,             // 기본 스택 크기
            ThreadFunc,    // 실행할 함수
            &params[i],    // 함수에 전달할 인수
            0,             // 즉시 실행
            &threadIDs[i]  // 스레드 ID 반환
        );

        if (hThreads[i] == NULL) {
            printf("스레드 %s 생성 실패!\n", params[i].c_str());
            return 1;
        }
    }

    // 세 스레드가 모두 끝날 때까지 대기
    WaitForMultipleObjects(
        ThreadCount,         // 기다릴 핸들의 개수
        hThreads,  // 핸들 배열
        TRUE,      // 모든 핸들이 신호 상태가 될 때까지 대기
        INFINITE   // 무한 대기
    );

    // 핸들 닫기
    for (int i = 0; i < ThreadCount; i++) {
        CloseHandle(hThreads[i]);
    }

    printf("메인 스레드 종료!\n");
    return 0;
}

