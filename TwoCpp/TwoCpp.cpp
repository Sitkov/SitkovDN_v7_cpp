#include <windows.h>
#include <iostream>

using namespace std;

HANDLE hSemaphore;

int main()
{
    setlocale(LC_ALL, "rus");
    // создание именованного семафора
    hSemaphore = CreateSemaphore(NULL, 2, 2, L"Semaphore");
    
    cout << "Ожидает..." << endl;
    // ждет пока не освободиться место
    WaitForSingleObject(hSemaphore, INFINITE);
    cout << "Дочерний процесс начал работу!" << endl;
    int sum = 0;
    // имитация работы
    for (int i = 0; i < 100000000; i++) {
        sum += i;
    }
    cout << "Дочерний закончил работу..." << endl;

    // освобождение памяти
    ReleaseSemaphore(hSemaphore, 1, NULL);
    CloseHandle(hSemaphore);
}