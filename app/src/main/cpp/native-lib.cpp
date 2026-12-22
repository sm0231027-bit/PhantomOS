#include <jni.h>
#include <ctime>
#include <map>
#include <sstream>
#include <string>

static std::map<std::string, std::string> files;

static std::string execute(const std::string& line) {
    std::istringstream in(line);
    std::ostringstream out;
    std::string cmd, name;
    in >> cmd;

    if (cmd.empty()) return "";

    if (cmd == "help") {
        out << "help, about, time, ls, touch ИМЯ, write ИМЯ ТЕКСТ,\n"
               "cat ИМЯ, rm ИМЯ, calc 2 + 3, clear, reboot, exit\n";
    } else if (cmd == "about") {
        out << "Phantom OS 1.0 (симулятор)\n";
    } else if (cmd == "time") {
        std::time_t now = std::time(nullptr);
        out << std::ctime(&now);
    } else if (cmd == "ls") {
        if (files.empty()) out << "(пусто)\n";
        for (const auto& f : files) out << f.first << "\n";
    } else if (cmd == "touch" || cmd == "write" || cmd == "cat" || cmd == "rm") {
        if (!(in >> name)) out << "Укажите имя файла\n";
        else if (cmd == "touch") files[name];
        else if (cmd == "write") {
            std::string text;
            std::getline(in >> std::ws, text);
            files[name] = text;
        }
        else if (!files.count(name)) out << "Нет такого файла\n";
        else if (cmd == "cat") out << files[name] << "\n";
        else files.erase(name);
    } else if (cmd == "calc") {
        double a, b;
        char op;
        if (!(in >> a >> op >> b)) out << "Пример: calc 2 + 3\n";
        else if (op == '+') out << a + b << "\n";
        else if (op == '-') out << a - b << "\n";
        else if (op == '*') out << a * b << "\n";
        else if (op == '/' && b != 0) out << a / b << "\n";
        else out << "Ошибка\n";
    } else {
        out << "Неизвестная команда: " << cmd << "\n";
    }
    return out.str();
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_phantomos_MainActivity_runCommand(JNIEnv* env, jobject, jstring line) {
    const char* chars = env->GetStringUTFChars(line, nullptr);
    std::string input(chars);
    env->ReleaseStringUTFChars(line, chars);
    return env->NewStringUTF(execute(input).c_str());
}
Остался CMakeLists.txt.
