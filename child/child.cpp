// child.cpp
using namespace std;
#include <iostream>
#include <locale>
#include <conio.h>
#include <windows.h>

int main(int argc, char* argv[])
{
    setlocale(0, "RUS");
    if (argc != 2) {
        cout << "Использование: child.exe <thread_handle>" << endl;
        cout << "Нажмите любую клавишу для выхода...\n";
        _getch();
        return 1;
    }

    HANDLE hThread = (HANDLE)(ULONG_PTR)_atoi64(argv[1]);

    cout << "Дочерний процесс запущен." << endl;

    while (true) {
        cout << "\n";
        cout << "1 - остановка таймера\n";
        cout << "2 - возобновление таймера\n";
        cout << "3 - выход из счетчика\n";

        char ch = _getch();
        if (ch == '1') {
            DWORD suspendCount = SuspendThread(hThread);
            cout << "Остановлен.\n";
        }
        else if (ch == '2') {
            DWORD suspendCount = ResumeThread(hThread);
            cout << "Возобновлен.\n";
        }
        else if (ch == '3') {
            cout << "Выход.\n";
            TerminateThread(hThread, 0);
            WaitForSingleObject(hThread, INFINITE);
            CloseHandle(hThread);         
            break;
        }
    }
}