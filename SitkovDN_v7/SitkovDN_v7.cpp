#include <windows.h>
#include <iostream>

using namespace std;

HANDLE hSemaphore;
HANDLE hProcess[4];

int main()
{
    setlocale(LC_ALL, "rus");

    // создание именованного семафора
    hSemaphore = CreateSemaphore(NULL, 2, 2, L"Semaphore");

    // Создание четырех дочерних процессов
    for (int i = 0; i < 4; i++) {
        PROCESS_INFORMATION pi;
        STARTUPINFO si = { sizeof(si) };
        
        if (!CreateProcess(L"..\\x64\\Debug\\TwoCpp.exe", NULL,NULL,NULL,FALSE,NULL,NULL,NULL,&si, &pi)) {
            cout << GetLastError() << endl; // если процесс не созда = вывод ошибки
        }

        hProcess[i] = pi.hProcess;
        CloseHandle(pi.hProcess); // закрытие во избежании утечек памяти
        cout << "[PROCESS " << i + 1 << "] " << "started!" << endl;
    }

    
    // ожидание всех дочерних процессов
    WaitForMultipleObjects(4, hProcess, TRUE, INFINITE);

    // освобождение памяти, hProcess освобождены автоматически
    CloseHandle(hSemaphore);

    Sleep(1000);
    cout << "" << endl;
    cout << "Программа завершена, память освобождена!" << endl;

    return 0;
}