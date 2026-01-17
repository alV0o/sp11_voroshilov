// pr11_voroshilov.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <random>
#include <string.h>
#include <cstdlib>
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

DWORD WINAPI Logger() {
    while (true) {
        LogRecord lr;
        lr.threadId = GetCurrentThreadId();
        lr.priority = GetThreadPriority(GetCurrentThread());

        std::string messages[] = { MESSAGES };
        srand(time(NULL));
        int index = rand() % 10;
        if (index >= 5) {
            index = index / 2;
        }
        strcpy_s(lr.message, messages[index].c_str());

        lr.tick = GetTickCount();

        lb.records[lb.index] = lr;
        lb.index++;
                
        std::random_device rd;   // non-deterministic generator
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(10, 100);

        Sleep(dist(gen));   
    }

    return 0;
}

DWORD WINAPI Looker() {
    while (true) {
        int count = 5;
        if (_countof(lb.records) < 5) {
            count = _countof(lb.records);
        }

        for (int i = 0; i < count; i++) {
            std::cout << lb.records[_countof(lb.records) - 1 - i].message << lb.records[_countof(lb.records) - 1 - i].threadId << std::endl;
        }
        Sleep(1000);
    }
    return 0;
}

int main()
{
    setlocale(0,"rus");

    lb.index = 0;

    HANDLE hThreads[4];
    DWORD IDThreads[4];     

    hThreads[0] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Logger, NULL, NULL, &IDThreads[0]);
    hThreads[1] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Logger, NULL, NULL, &IDThreads[1]);
    hThreads[2] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Logger, NULL, NULL, &IDThreads[2]);
    hThreads[3] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Looker, NULL, NULL, &IDThreads[3]);

    if (hThreads[0] == NULL || hThreads[1] == NULL || hThreads[2] == NULL)
        return GetLastError();

    SetThreadPriority(hThreads[0], THREAD_PRIORITY_LOWEST);
    SetThreadPriority(hThreads[1], THREAD_PRIORITY_BELOW_NORMAL);
    SetThreadPriority(hThreads[2], THREAD_PRIORITY_HIGHEST);
    SetThreadPriority(hThreads[3], THREAD_PRIORITY_LOWEST);

    WaitForSingleObject(hThreads[0], INFINITE);
    WaitForSingleObject(hThreads[1], INFINITE);
    WaitForSingleObject(hThreads[2], INFINITE);
    WaitForSingleObject(hThreads[3], INFINITE);
}
