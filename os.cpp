// Phantom OS — мини-ОС в консоли (симулятор), C++17
#include <chrono>
#include <ctime>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <thread>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const string CYAN = "\033[96m", PURPLE = "\033[95m", GRAY = "\033[90m", RESET = "\033[0m";

void pause_ms(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }
void clearScreen() { cout << "\033[2J\033[H" << flush; }

void splash() {
    const string logo[] = {
        R"( ___ _  _   _   _  _ _____ ___  __  __ )",
        R"(| _ \ || | /_\ | \| |_   _/ _ \|  \/  |)",
        R"(|  _/ __ |/ _ \| .` | | || (_) | |\/| |)",
        R"(|_| |_||_/_/ \_\_|\_| |_| \___/|_|  |_|)",
        R"(                 O  S                   )"
    };
    clearScreen();
    for (const auto& line : logo) {
        cout << PURPLE << line << RESET << endl;
        pause_ms(180);
    }
    cout << "\n";
    for (int i = 0; i <= 30; ++i) {
        cout << "\r" << CYAN << "[" << string(i, '#') << string(30 - i, '.') << "] "
             << i * 100 / 30 << "%" << RESET << flush;
        pause_ms(70);
    }
    pause_ms(500);
    clearScreen();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(out, &mode);
    SetConsoleMode(out, mode | 0x0004); // цвета ANSI
#endif
    map<string, string> files;
    splash();
    cout << "Phantom OS 1.0. Напишите help\n";

    string line;
    while (true) {
        cout << CYAN << "phantom> " << RESET;
        if (!getline(cin, line)) break;
        istringstream in(line);
        string cmd, name;
        in >> cmd;

        if (cmd.empty()) continue;
        else if (cmd == "help")
            cout << "help, about, time, ls, touch ИМЯ, write ИМЯ ТЕКСТ,\n"
                    "cat ИМЯ, rm ИМЯ, calc 2 + 3, clear, reboot, exit\n";
        else if (cmd == "about") cout << "Phantom OS 1.0 (симулятор)\n";
        else if (cmd == "time") {
            time_t now = time(nullptr);
            cout << ctime(&now);
        }
        else if (cmd == "ls") {
            if (files.empty()) cout << GRAY << "(пусто)\n" << RESET;
            for (const auto& f : files) cout << f.first << "\n";
        }
        else if (cmd == "touch" || cmd == "write" || cmd == "cat" || cmd == "rm") {
            if (!(in >> name)) cout << "Укажите имя файла\n";
            else if (cmd == "touch") files[name];
            else if (cmd == "write") {
                string text;
                getline(in >> ws, text);
                files[name] = text;
            }
            else if (!files.count(name)) cout << "Нет такого файла\n";
            else if (cmd == "cat") cout << files[name] << "\n";
            else files.erase(name);
        }
        else if (cmd == "calc") {
            double a, b;
            char op;
            if (!(in >> a >> op >> b)) cout << "Пример: calc 2 + 3\n";
            else if (op == '+') cout << a + b << "\n";
            else if (op == '-') cout << a - b << "\n";
            else if (op == '*') cout << a * b << "\n";
            else if (op == '/' && b != 0) cout << a / b << "\n";
            else cout << "Ошибка\n";
        }
        else if (cmd == "clear") clearScreen();
        else if (cmd == "reboot") splash();
        else if (cmd == "exit") break;
        else cout << "Неизвестная команда: " << cmd << "\n";
    }
    cout << "Phantom OS выключается...\n";
}
