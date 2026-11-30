#include <iostream>


//===========================================================================
// ThreadManager.h
//===========================================================================
#include <windows.h>
#include <list>

class ThreadManager
{
public:
	static ThreadManager* getInstance();
	static void releaseInstance();

	void join();
	HANDLE spawn(LPTHREAD_START_ROUTINE startAddress, LPVOID parameter, DWORD* identifier);

private:
	ThreadManager();
	virtual ~ThreadManager();

	static ThreadManager* selfInstance;

	std::list<HANDLE> listThreadHandle;
	typedef std::list<HANDLE>::iterator ListPosition;
};
//===========================================================================


//===========================================================================
// ThreadManager.cpp
//===========================================================================
//#include "ThreadManager.h"

ThreadManager* ThreadManager::selfInstance = 0;

ThreadManager::ThreadManager()
{
}

ThreadManager::~ThreadManager()
{
	ListPosition pos;

	while (listThreadHandle.size() > 0)
		listThreadHandle.erase(listThreadHandle.begin());
}

ThreadManager* ThreadManager::getInstance()
{
	if (selfInstance == 0)
		selfInstance = new ThreadManager();

	return selfInstance;
}

void ThreadManager::releaseInstance()
{
	if (selfInstance != 0)
	{
		delete selfInstance;
		selfInstance = 0;
	}
}

void ThreadManager::join()
{
	ListPosition pos, posPrev;

	pos = listThreadHandle.begin();
	while (pos != listThreadHandle.end())
	{
		posPrev = pos++;

		WaitForSingleObject(*posPrev, INFINITE);

		listThreadHandle.erase(posPrev);
	}
}

HANDLE ThreadManager::spawn(LPTHREAD_START_ROUTINE startAddress, LPVOID parameter, DWORD* threadID)
{
	HANDLE threadHandle = CreateThread(0, 0, startAddress, parameter, 0, threadID);

	listThreadHandle.push_back(threadHandle);

	return threadHandle;
}
//===========================================================================


//===========================================================================
// Thread.h
//===========================================================================
#include <windows.h>

class Thread
{
public:
	Thread();
	virtual ~Thread();

	virtual void run() {}

	DWORD getThreadID();
	void begin();

protected:
	HANDLE handleThread;

private:
	static DWORD WINAPI handleRunner(LPVOID parameter);

	bool isStarted;
	DWORD threadID;
};
//===========================================================================


//===========================================================================
// Thread.cpp
//===========================================================================
//#include "Thread.h"
//#include "ThreadManager.h"

Thread::Thread()
	: isStarted(false), threadID(0)
{
}

Thread::~Thread()
{
}

DWORD Thread::getThreadID()
{
	return threadID;
}

void Thread::begin()
{
	if (isStarted == true)
		return;

	handleThread = ThreadManager::getInstance()->spawn(handleRunner, this, &threadID);

	isStarted = true;
}

DWORD WINAPI Thread::handleRunner(LPVOID parameter)
{
	Thread* thread = (Thread*)parameter;

	thread->run();

	return 0;
}
//===========================================================================


//===========================================================================
// Synchronized.h
//===========================================================================
#include <windows.h>

class Synchronized
{
public:
	Synchronized(CRITICAL_SECTION& cs);
	virtual ~Synchronized();

private:

	CRITICAL_SECTION* criticalSection;
};
//===========================================================================


//===========================================================================
// Synchronized.cpp
//===========================================================================
//#include "Synchronized.h"

Synchronized::Synchronized(CRITICAL_SECTION& cs)
	: criticalSection(&cs)
{
	EnterCriticalSection(criticalSection);
}

Synchronized::~Synchronized()
{
	LeaveCriticalSection(criticalSection);
}
//===========================================================================


//===========================================================================
// main.cpp
//===========================================================================
#include <windows.h>
#include <vector>
//#include "Thread.h"
//#include "Synchronized.h"

// 공유 자원 접근에 대한 동기화를 위한 CriticalSection 변수 선언
// 자원마다 하나씩의 변수를 선언해야 함
CRITICAL_SECTION cs;

// 공유 자원
std::vector<int> sharedData;

//---------------------------------------------------------------------------
// 사용자 스레드 선언

class ThreadInsert : public Thread
{
public:
	ThreadInsert() {}
	virtual ~ThreadInsert() {}
	virtual void run();
};

class ThreadDelete : public Thread
{
public:
	ThreadDelete() {}
	virtual ~ThreadDelete() {}
	virtual void run();
};

class ThreadOutput : public Thread
{
public:
	ThreadOutput() {}
	virtual ~ThreadOutput() {}
	virtual void run();
};

//---------------------------------------------------------------------------
// 사용자 스레드 구현

void ThreadInsert::run()
{
	for (int loop = 0; loop < 10; loop++)
	{
		Sleep(rand() % 100);

		{
			Synchronized sync(cs);

			for (int i = 0; i < 10; i++)
				sharedData.push_back(i);
			printf("inserted [%d]\n", loop);
		}
	}
}

void ThreadDelete::run()
{
	for (int loop = 0; loop < 20; loop++)
	{
		Sleep(rand() % 100);

		{
			Synchronized sync(cs);

			while (sharedData.size() > 0)
				sharedData.erase(sharedData.begin());
			printf("deleted [%d]\n", loop);
		}
	}
}

void ThreadOutput::run()
{
	for (int loop = 0; loop < 10; loop++)
	{
		Sleep(rand() % 100);

		{
			Synchronized sync(cs);

			printf("output [%d] %d { ", loop, (int)sharedData.size());
			std::vector<int>::iterator iter = sharedData.begin();
			while (iter < sharedData.end())
			{
				printf("%d ", *iter);
				iter++;
			}
			printf("}\n");
		}
	}
}

//---------------------------------------------------------------------------
int main()
{
	ThreadInsert insertThread;
	ThreadDelete deleteThread;
	ThreadOutput outputThread;

	InitializeCriticalSection(&cs);

	insertThread.begin();
	deleteThread.begin();
	outputThread.begin();

	// Wait until all threads have terminated.
	ThreadManager::getInstance()->join();
}

//===========================================================================
