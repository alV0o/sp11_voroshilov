
#include <iostream>
#include <Windows.h>
#include <random>
#define MAX_LOGS 1000
#define MAX_TEXT 128
#define MESSAGES "Первое соо", "Второе соо", "Третье соо", "Четвертое соо", "Пятое соо"

struct LogRecord {
    DWORD threadId;
    int priority;
    DWORD tick;
    char message[MAX_TEXT];
};

struct LogBuffer {
    LogRecord records[MAX_LOGS];
    LONG index;
};

LogBuffer lb;
CRITICAL_SECTION cs;

DWORD WINAPI Logger() {
    while (true) {
        EnterCriticalSection(&cs);
        LogRecord lr;
        lr.threadId = GetCurrentThreadId();
        lr.priority = GetThreadPriority(GetCurrentThread());

        std::random_device rd;   // non-deterministic generator
        std::mt19937 gen(rd());
        std::string messages[] = { MESSAGES };

        int index = gen() % 10;
        if (index >= 5) {
            index = index / 2;
        }
        strcpy_s(lr.message, messages[index].c_str());

        lr.tick = GetTickCount();

        if (lb.index >= 1000)
            return 0;

        lb.records[lb.index] = lr;
        lb.index++;

        LeaveCriticalSection(&cs);

        std::uniform_int_distribution<> dist(10, 100);

        Sleep(dist(gen));
    }

    return 0;
}

DWORD WINAPI Looker() {
    while (true) {
        if (lb.index >= 4) {

            for (int i = lb.index - 1; i >= lb.index - 5; i--) {
                std::cout << lb.records[i].message << "      " << lb.records[i].threadId << "       " << lb.records[i].priority << "         " << lb.records[i].tick << std::endl;
            }
        }
        Sleep(100);
        system("cls");
        if (lb.index >= 1000)
            return 0;
    }
    return 0;
}

int main()
{
    setlocale(0, "rus");

    lb.index = 0;

    InitializeCriticalSection(&cs);

    HANDLE hThreads[4];
    DWORD IDThreads[4];

    hThreads[0] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Logger, NULL, NULL, &IDThreads[0]);
    hThreads[1] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Logger, NULL, NULL, &IDThreads[1]);
    hThreads[2] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Logger, NULL, NULL, &IDThreads[2]);
    hThreads[3] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Looker, NULL, NULL, &IDThreads[3]);

    if (hThreads[0] == NULL || hThreads[1] == NULL || hThreads[2] == NULL || hThreads[3] == NULL)
        return GetLastError();

    SetThreadPriority(hThreads[0], THREAD_PRIORITY_HIGHEST);
    SetThreadPriority(hThreads[1], THREAD_PRIORITY_NORMAL);
    SetThreadPriority(hThreads[2], THREAD_PRIORITY_BELOW_NORMAL);
    SetThreadPriority(hThreads[3], THREAD_PRIORITY_LOWEST);

    WaitForSingleObject(hThreads[0], INFINITE);
    WaitForSingleObject(hThreads[1], INFINITE);
    WaitForSingleObject(hThreads[2], INFINITE);
    WaitForSingleObject(hThreads[3], INFINITE);

    DeleteCriticalSection(&cs);

    CloseHandle(hThreads[0]);
    CloseHandle(hThreads[1]);
    CloseHandle(hThreads[2]);
    CloseHandle(hThreads[3]);
}
