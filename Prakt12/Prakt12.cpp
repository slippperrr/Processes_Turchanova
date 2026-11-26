#include <Windows.h>
#include <iostream>
#include <string>
using namespace std;

struct Process
{
    int id;         
    string name;  
    HANDLE h;       
    DWORD pid;      
};

Process proc[100];   // массив процессов
int procCount = 0;   // сколько уже запущено
int nextId = 1;      // следующий номер


string ChekInfo(HANDLE h)
{
    if (h == NULL) return "процесс убит";
    if (WaitForSingleObject(h, 0) == 0) return "завершён";
    return "работает";
}


void start_process(string path, string args, string title, DWORD flags)
{
    if (procCount >= 100)
    {
        cout << "Слишком много процессов\n";
        return;
    }

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(si);

    string cmd = args;   // копия 

    if (!CreateProcessA(path.c_str(), &cmd[0], NULL, NULL, FALSE, flags, NULL, NULL, &si, &pi))
    {
        cout << "Ошибка запуска. " << GetLastError() << "\n";
        return;
    }

    CloseHandle(pi.hThread);

    proc[procCount].id = nextId;
    proc[procCount].name = title;
    proc[procCount].h = pi.hProcess;
    proc[procCount].pid = pi.dwProcessId;

    cout << "Запущен ID=" << nextId << " (PID=" << pi.dwProcessId << "): " << title << "\n";

    nextId++;
    procCount++;
}


void start_taskmgr()
{
    start_process("C:\\Windows\\System32\\taskmgr.exe","taskmgr.exe", "taskmgr.exe", 0);
}


void start_ping()
{
    string mode, ip, n;

    cout << "1) ping <IP>\n";
    cout << "2) ping -n <N> <IP>\n";
    cout << "3) ping -t <IP>\n";
    cout << "Режим: ";
    getline(cin, mode);
    cout << "IP: ";
    getline(cin, ip);

    string args;

    if (mode == "1")
    {
        args = "ping.exe " + ip;
    }
    else if (mode == "2")
    {
        cout << "N: ";
        getline(cin, n);
        args = "ping.exe -n " + n + " " + ip;
    }
    else if (mode == "3")
    {
        args = "ping.exe -t " + ip;
    }
    else
    {
        cout << "Неверный режим\n";
        return;
    }

    start_process("C:\\Windows\\System32\\PING.EXE", args, args, CREATE_NEW_CONSOLE);
}

void start_v10()
{
    string a, b;

    cout << "Начало: ";
    getline(cin, a);
    cout << "Конец: ";
    getline(cin, b);

    string path = "C:\\Users\\dashi\\OneDrive\\Рабочий стол\\Сп\\Prakt12\\x64\\Debug\\v10.exe";
    string args = "\"" + path + "\" " + a + " " + b;

    start_process(path, args, "v10.exe " + a + " " + b, CREATE_NEW_CONSOLE);
}

//oтображение количества работающих процессов;
void show_list()
{
    if (procCount == 0)
    {
        cout << "Список пуст\n";
        return;
    }

    for (int i = 0; i < procCount; i++)
    {
        cout << "ID: " << proc[i].id
            << "  PID: " << proc[i].pid
            << "  Имя: " << proc[i].name
            << "  Состояние: " << ChekInfo(proc[i].h) << "\n";
    }
}


// 5. Сколько работает
void show_running()
{
    int running = 0;

    for (int i = 0; i < procCount; i++)
    {
        if (ChekInfo(proc[i].h) == "работает")
            running++;
    }

    cout << "Работающих процессов: " << running << "\n";
}


// 6. Убить процесс
void complete_process()
{
    int id;
    cout << "ID: ";
    cin >> id;
    cin.ignore();

    for (int i = 0; i < procCount; i++)
    {
        if (proc[i].id != id) continue;

        if (ChekInfo(proc[i].h) != "работает")
        {
            cout << "Уже завершён\n";
            return;
        }

        TerminateProcess(proc[i].h, 1);
        WaitForSingleObject(proc[i].h, INFINITE);
        CloseHandle(proc[i].h);
        proc[i].h = NULL;

        cout << "Процесс ID=" << id << " завершён\n";
        return;
    }

    cout << "Не найден\n";
}


// Перед выходом — закрыть все дескрипторы
void close_all()
{
    for (int i = 0; i < procCount; i++)
    {
        if (proc[i].h)
        {
            CloseHandle(proc[i].h);
            proc[i].h = NULL;
        }
    }
}

int main()
{
    setlocale(NULL, "Russian");

    string choice;

    while (true)
    {
        cout << "\n1. taskmgr.exe\n";
        cout << "2. ping.exe\n";
        cout << "3. v10.exe\n";
        cout << "4. Список\n";
        cout << "5. Сколько работает\n";
        cout << "6. Убить процесс\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        getline(cin, choice);

        if (choice == "1") start_taskmgr();
        else if (choice == "2") start_ping();
        else if (choice == "3") start_v10();
        else if (choice == "4") show_list();
        else if (choice == "5") show_running();
        else if (choice == "6") complete_process();
        else if (choice == "0") break;
        else cout << "Нет такого пункта\n";
    }
    close_all();
    cout << "Выход\n";
    return 0;
}