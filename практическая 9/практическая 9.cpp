// практическая 9.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

using namespace std;
#include <iostream>
#include <locale>
#include <conio.h>
#include <windows.h>

HANDLE hThread;

HANDLE g_hCounterThread = NULL;

DWORD WINAPI CounterThreadProc(LPVOID lpParam) {
    int count = 0;
    while (true) {
        cout << "Счётчик: " << ++count << endl;
        Sleep(1000);
    }
    return 0;
}

int main()
{
    setlocale(0, "RUS");
    STARTUPINFO si1;
    PROCESS_INFORMATION piApp1 = {};

    STARTUPINFO si2;
    PROCESS_INFORMATION piApp2 = {};

    STARTUPINFO si3;
    PROCESS_INFORMATION piApp3 = {};

    STARTUPINFO si4;
    PROCESS_INFORMATION piApp4 = {};

    HANDLE hInheritThread = NULL;

    wchar_t symHandle[32] = { 0 };

    int num = 0;
    while (true)
    {
        cout << "------------МЕНЮ------------" << endl;
        cout << "Выберите программу для запуска: " << endl;
        cout << "1 - Microsoft Word" << endl;
        cout << "2 - Microsoft Excel" << endl;
        cout << "3 - Paint" << endl;
        cout << "4 - Notepad (VS Code)" << endl;
        cout << "10 - Открыть счетчик" << endl;
        cout << "\n";
        cout << "Выберите программу для закрытия: " << endl;
        cout << "5 - Microsoft Word" << endl;
        cout << "6 - Microsoft Excel" << endl;
        cout << "7 - Paint" << endl;
        cout << "8 - Notepad (VS Code)" << endl;
        cout << "0 - Закрыть приложение" << endl;
        cin >> num;

        switch (num) {
            case 1: {
                if (piApp1.hProcess != NULL) {
                    cout << "Microsoft Word уже был запущен! Повторный запуск запрещён.\n";
                    break;
                }

                wchar_t lpszAppName[] = L"D:\\Office Pack 2016\\Office16\\WINWORD.EXE";

                ZeroMemory(&si1, sizeof(STARTUPINFO));
                si1.cb = sizeof(STARTUPINFO);

                if (!CreateProcess(
                    lpszAppName, 
                    NULL, 
                    NULL, 
                    NULL, 
                    FALSE,
                    CREATE_NEW_CONSOLE, 
                    NULL, 
                    NULL, 
                    &si1, 
                    &piApp1))
                {
                    cout << "Microsoft Word не запущен!\n";
                    _getch();
                    return 0;
                }

                cout << "Microsoft Word успешно запущен!\n";
                break;
            }
            case 2: {
                if (piApp2.hProcess != NULL) {
                    cout << "Microsoft Excel уже был запущен! Повторный запуск запрещён.\n";
                    break;
                }

                wchar_t lpszAppName[] = L"D:\\Office Pack 2016\\Office16\\EXCEL.EXE";

                ZeroMemory(&si2, sizeof(STARTUPINFO));
                si2.cb = sizeof(STARTUPINFO);

                if (!CreateProcess(lpszAppName, NULL, NULL, NULL, FALSE,
                    CREATE_NEW_CONSOLE, NULL, NULL, &si2, &piApp2))
                {
                    cout << "Microsoft Excel не запущен!\n";
                    _getch();
                    return 0;
                }

                cout << "Microsoft Excel успешно запущен!\n";

                break;
            }
            case 3: {
                if (piApp2.hProcess != NULL) {
                    cout << "Paint уже был запущен! Повторный запуск запрещён.\n";
                    break;
                }

                wchar_t lpszAppName[] = L"C:\\Program Files\\WindowsApps\\Microsoft.Paint_11.2509.441.0_x64__8wekyb3d8bbwe\\PaintApp\\mspaint.exe";

                ZeroMemory(&si3, sizeof(STARTUPINFO));
                si3.cb = sizeof(STARTUPINFO);

                if (!CreateProcess(lpszAppName, NULL, NULL, NULL, FALSE,
                    CREATE_NEW_CONSOLE, NULL, NULL, &si3, &piApp3))
                {
                    cout << "Paint не запущен!\n";
                    _getch();
                    return 0;
                }

                cout << "Paint успешно запущен!\n";

                break;
            }
            case 4: {
                if (piApp2.hProcess != NULL) {
                    cout << "Notepad уже был запущен! Повторный запуск запрещён.\n";
                    break;
                }

                wchar_t lpszAppName[] = L"C:\\Users\\Sofia\\AppData\\Local\\Programs\\Microsoft VS Code\\Code.exe";

                ZeroMemory(&si4, sizeof(STARTUPINFO));
                si4.cb = sizeof(STARTUPINFO);

                if (!CreateProcess(
                    lpszAppName, 
                    NULL, 
                    NULL, 
                    NULL, 
                    FALSE,
                    CREATE_NEW_CONSOLE, 
                    NULL, 
                    NULL, 
                    &si4, 
                    &piApp4))
                {
                    cout << "Notepad не запущен!\n";
                    _getch();
                    return 0;
                }

                cout << "Notepad успешно запущен!\n";
   
                break;
            }
            case 10: {
                STARTUPINFO si;
                PROCESS_INFORMATION pi = {};

                ZeroMemory(&si, sizeof(STARTUPINFO));
                si.cb = sizeof(STARTUPINFO);

                g_hCounterThread = CreateThread(NULL, 0, CounterThreadProc, NULL, 0, NULL);
                if (g_hCounterThread == NULL) {
                    cout << "Ошибка создания потока-счетчика: " << endl;
                    _getch();
                    break;
                }

                HANDLE hInheritableThread = NULL;
                if (!DuplicateHandle(
                    GetCurrentProcess(),    
                    g_hCounterThread,       
                    GetCurrentProcess(),     
                    &hInheritableThread,    
                    0,
                    TRUE,
                    THREAD_SUSPEND_RESUME | THREAD_TERMINATE    
                )) {
                    cout << "Ошибка дублирования дескриптора: " << GetLastError() << endl;
                    _getch();
                    break;
                }

                wchar_t cmd[MAX_PATH] = L"child.exe ";
                wchar_t symHandle[20];
                _itow_s((int)hInheritableThread, symHandle, 10);
                wcscat_s(cmd, symHandle);
                
                if (!SetHandleInformation(g_hCounterThread, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT)) {
                    cout << "Ошибка наследования дескриптора." << endl;
                }

                if (!CreateProcess(
                    NULL,              
                    cmd,               
                    NULL,
                    NULL,              
                    TRUE,             
                    CREATE_NEW_CONSOLE, 
                    NULL,             
                    NULL,               
                    &si,               
                    &pi                
                ))
                {
                    cout << "Не удалось запустить дочерний процесс!" << endl;
                    cout << "Нажмите любую клавишу для выхода в меню.\n";
                    CloseHandle(hInheritableThread);
                    TerminateThread(g_hCounterThread, 0);
                    CloseHandle(g_hCounterThread);
                    _getch();
                    break;
                }

                CloseHandle(hInheritableThread);
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                break;
            }
            case 5: {
                if (piApp1.hProcess != NULL) {
                    TerminateProcess(piApp1.hProcess, 0);
                    WaitForSingleObject(piApp1.hProcess, INFINITE);

                    CloseHandle(piApp1.hThread);
                    CloseHandle(piApp1.hProcess);

                    piApp1 = {};
                }
                else {
                    cout << "Word не был запущен.\n";
                }

                break;
            }
            case 6: {
                if (piApp2.hProcess != NULL) {
                    TerminateProcess(piApp2.hProcess, 0);
                    WaitForSingleObject(piApp2.hProcess, INFINITE);

                    CloseHandle(piApp2.hThread);
                    CloseHandle(piApp2.hProcess);

                    piApp2 = {};
                }
                else {
                    cout << "Excel не был запущен.\n";
                }

                break;
            }
            case 7: {
                if (piApp3.hProcess != NULL) {
                    TerminateProcess(piApp3.hProcess, 0);
                    WaitForSingleObject(piApp3.hProcess, INFINITE);

                    CloseHandle(piApp3.hThread);
                    CloseHandle(piApp3.hProcess);

                    piApp3 = {};
                }
                else {
                    cout << "Paint не был запущен.\n";
                }

                break;
            }
            case 8: {
                if (piApp4.hProcess != NULL) {
                    TerminateProcess(piApp4.hProcess, 0);
                    WaitForSingleObject(piApp4.hProcess, INFINITE);

                    CloseHandle(piApp4.hThread);
                    CloseHandle(piApp4.hProcess);

                    piApp4 = {};
                }
                else {
                    cout << "Notepad не был запущен.\n";
                }

                break;
            }
            case 0: {
                cout << "Выход из программы.\n";
                return 0;
            }
            default: {
                cout << "Неверный ввод! Попробуйте снова.\n";
                break;
            }
        }
    }
}