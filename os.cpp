// Phantom OS 2.0 — сенсорный рабочий стол для Termux / Linux, C++17
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
using namespace std;

struct Button { int x, y, w, h; string id; };
vector<Button> buttons;
int W = 40, H = 30, wall = 17;
termios saved;

string bg(int c) { return "\033[48;5;" + to_string(c) + "m"; }
string base() { return bg(wall) + "\033[38;5;231m"; }
void at(int x, int y, const string& s) { cout << "\033[" << y << ";" << x << "H" << s; }
int len(const string& s) { int n = 0; for (unsigned char c : s) n += (c & 0xC0) != 0x80; return n; }
void center(int y, const string& s) { at(max(1, (W - len(s)) / 2 + 1), y, s); }
string now(const char* f) { time_t t = time(nullptr); char b[32]; strftime(b, sizeof b, f, localtime(&t)); return b; }

void touchMode(bool on) {
    if (on) {
        termios raw = saved;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 1; raw.c_cc[VTIME] = 0;
        tcsetattr(0, TCSANOW, &raw);
        cout << "\033[?1000h\033[?1006h\033[?25l";
    } else {
        tcsetattr(0, TCSANOW, &saved);
        cout << "\033[?1000l\033[?1006l\033[?25h";
    }
    cout.flush();
}
void restore() { touchMode(false); cout << "\033[0m\033[2J\033[H"; cout.flush(); }

void screen(const string& title = "") {
    winsize ws{};
    if (ioctl(1, TIOCGWINSZ, &ws) == 0 && ws.ws_col) { W = ws.ws_col; H = ws.ws_row; }
    buttons.clear();
    cout << base() << "\033[2J";
    at(2, 1, now("%H:%M"));
    at(W - 10, 1, "Phantom 5G");
    if (!title.empty()) center(3, "\033[1m" + title + "\033[22m");
}

void tile(int x, int y, int w, int h, int color, const string& text, const string& id) {
    for (int r = 0; r < h; ++r) at(x, y + r, bg(color) + string(w, ' '));
    at(x + max(0, (w - len(text)) / 2), y + h / 2, "\033[1m" + text + "\033[22m");
    cout << base();
    buttons.push_back({x, y, w, h, id});
}

// ждёт нажатия на кнопку или клавиши
string waitTap() {
    cout.flush();
    char c;
    while (read(0, &c, 1) == 1) {
        if (c != '\033') return string(1, c);
        string seq;
        while (read(0, &c, 1) == 1) {
            seq += c;
            if (seq.size() > 1 && (isalpha((unsigned char)c) || c == '~')) break;
        }
        int b, x, y; char t;
        if (sscanf(seq.c_str(), "[<%d;%d;%d%c", &b, &x, &y, &t) == 4 && b == 0 && t == 'm')
            for (auto& k : buttons)
                if (x >= k.x && x < k.x + k.w && y >= k.y && y < k.y + k.h) return k.id;
    }
    exit(0);
}
void homeButton() { tile((W - 14) / 2 + 1, H - 2, 14, 2, 240, "Домой", "home"); }

string ask(int y, const string& prompt) {
    touchMode(false);
    at(2, y, prompt);
    cout.flush();
    string s;
    getline(cin, s);
    touchMode(true);
    return s;
}

void notes() {
    while (true) {
        screen("Заметки");
        ifstream in("phantom_notes.txt");
        vector<string> all;
        for (string s; getline(in, s);) all.push_back(s);
        int rows = max(1, H - 12), first = max(0, (int)all.size() - rows);
        for (int i = first; i < (int)all.size(); ++i) at(2, 5 + i - first, "• " + all[i]);
        tile(2, H - 6, 14, 3, 172, "+ Новая", "n");
        tile(18, H - 6, 14, 3, 160, "Очистить", "c");
        homeButton();
        string k = waitTap();
        if (k == "n") {
            screen("Новая заметка");
            string s = ask(5, "> ");
            if (!s.empty()) ofstream("phantom_notes.txt", ios::app) << s << "\n";
        } else if (k == "c") remove("phantom_notes.txt");
        else if (k == "home" || k == "q") return;
    }
}

void calculator() {
    const string keys = "789/456*123-C0=+";
    string entry, shown = "0";
    double acc = 0; char op = 0;
    while (true) {
        screen("Калькулятор");
        at(3, 5, bg(235) + string(31, ' '));
        at(max(3, 33 - len(shown)), 5, shown + base());
        for (int i = 0; i < 16; ++i)
            tile(3 + i % 4 * 8, 7 + i / 4 * 4, 7, 3, i % 4 == 3 ? 208 : 240, string(1, keys[i]), string(1, keys[i]));
        homeButton();
        string k = waitTap();
        if (k == "home" || k == "q") return;
        char c = k[0];
        if (isdigit((unsigned char)c) && entry.size() < 12) { entry += c; shown = entry; }
        else if (c == 'C' || c == 'c') { entry.clear(); shown = "0"; acc = 0; op = 0; }
        else if (string("+-*/=").find(c) != string::npos) {
            if (!entry.empty()) {
                double v = stod(entry);
                if (op == '+') acc += v;
                else if (op == '-') acc -= v;
                else if (op == '*') acc *= v;
                else if (op == '/') acc = v != 0 ? acc / v : 0;
                else acc = v;
                char b[32]; snprintf(b, sizeof b, "%.10g", acc); shown = b;
                entry.clear();
            }
            op = c == '=' ? 0 : c;
        }
    }
}

void game() {
    int secret = rand() % 100 + 1, tries = 0;
    string hint = "Угадайте число от 1 до 100";
    while (true) {
        screen("Игра");
        center(6, hint);
        string s = ask(8, "Число (пусто — выход): ");
        if (s.empty()) return;
        int n = atoi(s.c_str());
        ++tries;
        if (n == secret) {
            screen("Победа!");
            center(6, "Попыток: " + to_string(tries));
            homeButton();
            waitTap();
            return;
        }
        hint = n < secret ? "Больше!" : "Меньше!";
    }
}

void info(const string& title, const string& a, const string& b) {
    screen(title);
    center(H / 2 - 1, a);
    center(H / 2 + 1, b);
    homeButton();
    waitTap();
}

int main() {
    if (tcgetattr(0, &saved) != 0) { cerr << "Запустите в терминале\n"; return 1; }
    srand(time(nullptr));
    atexit(restore);
    screen();
    center(H / 2 - 1, "\033[1mP H A N T O M   O S\033[22m");
    for (int i = 1; i <= 20; ++i) {
        string bar;
        for (int j = 0; j < 20; ++j) bar += j < i ? "━" : " ";
        at((W - 20) / 2 + 1, H / 2 + 2, bar);
        cout.flush();
        usleep(80000);
    }
    touchMode(true);

    const string names[] = {"Заметки", "Счёт", "Игра", "Часы", "Обои", "О системе"};
    const string icons[] = {"≡", "+ −", "? ?", "◷", "▒▒", "i"};
    const int colors[] = {172, 240, 129, 25, 30, 61};
    while (true) {
        screen();
        center(3, "\033[1m" + now("%H : %M") + "\033[22m");
        center(4, now("%d.%m.%Y"));
        int left = max(1, (W - 34) / 2 + 1);
        for (int i = 0; i < 6; ++i) {
            int x = left + i % 3 * 12, y = 7 + i / 3 * 6;
            string id = to_string(i + 1);
            tile(x, y, 10, 4, colors[i], icons[i], id);
            at(x + max(0, (10 - len(names[i])) / 2), y + 4, names[i]);
            buttons.push_back({x, y + 4, 10, 1, id});
        }
        // док
        for (int r = 0; r < 4; ++r) at(left, H - 4 + r, bg(238) + string(34, ' '));
        tile(left + 2, H - 3, 9, 2, 172, "Заметки", "1");
        tile(left + 13, H - 3, 8, 2, 240, "Счёт", "2");
        tile(left + 23, H - 3, 9, 2, 160, "Выкл", "off");
        string k = waitTap();
        if (k == "1") notes();
        else if (k == "2") calculator();
        else if (k == "3") game();
        else if (k == "4") info("Часы", now("%H:%M:%S"), now("%d.%m.%Y"));
        else if (k == "5") wall = wall == 17 ? 53 : wall == 53 ? 22 : wall == 22 ? 16 : 17;
        else if (k == "6") info("О системе", "Phantom OS 2.0", "Симулятор рабочего стола");
        else if (k == "off" || k == "q") return 0;
    }
}
