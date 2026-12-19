#include <iostream>
#include <windows.h>
#include <fstream>
#include <filesystem>
#include <locale>

namespace fs = std::filesystem;
using namespace std;
string path = "./configs";
void timer() {
    int time = 0;
    cout << "\n\n";
    while (true) {
        Sleep(1000);
        time++;
        cout << "Вы играете: " << time << " Сек." << "        \r";
    }
}
void search(int whichone) {
    int next = 0;
    string line;
    fs::path secondFile;
    system("chcp 65001");
    system("cls");

    if (whichone <= 0) {
        cout << "Номер файла должен быть больше 0." << endl;
        return;
    }
    if (fs::exists(path) && fs::is_directory(path)) {
        for (const auto& entry : fs::directory_iterator(path)) {
            if (entry.is_regular_file()) {
                next++;
                if (next == whichone) {
                    secondFile = entry.path();
                    break;
                }
            }
        }
    }
    if (secondFile.empty()) {
        cout << "Файл под номером " << whichone << " не найден." << endl;
        return;
    }

    ifstream file(secondFile);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл: " << secondFile.filename().string() << endl;
        return;
    }
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) {
            system(line.c_str());
        }
    }
    Sleep(15000);
    timer();
}
int main() {
    system("chcp 65001 > nul");
    int vid;
    int vid2;

    // Вместо NIK введите ваш ник ->
    string name = "Astr1xx";
    //--------------------------------
    if (!fs::exists(path)) {
        fs::create_directories(path);
    }
    while (true) {
        system("cls");
        cout << "                  UserHelper 1.3\n"
             << "--------------------------------\n"
             << "    Добро пожаловать! " << name << "\n\n"
             << "1. Запустить конфиг.\n2. Добавить конфиг.\n3. Удалить конфиг.\n0. Выход.\n"
             << "--------------------------------" << endl;
        cin >> vid;
        switch (vid) {
            case 1: {
                // Запуск
                system("cls");
                cout << "--------------------------------\n        Выберите конфиг:\n";
                if (fs::exists(path) && fs::is_directory(path)) {
                    int i = 0;
                    for (const auto& entry : fs::directory_iterator(path)) {
                        i++;
                        cout << i << ". " << entry.path().stem().string() << endl;
                    }
                } else {
                    cout << "Папка не найдена." << endl;
                }
                cout <<"--------------------------------" << endl;
                cin >> vid2;
                    if (vid2 >= 1) {
                        search(vid2);
                    }
                break;
                }
            case 2: {
                // Добавление, запись в отдельный файл ( типо как сохранение )
                bool exitcase = false;
                system("cls");
                cout << "Для выхода введите 0.\n";
                string namecon;
                string setincon;
                cout << "--------------------------------\n";
                cout << "Введите название конфига: ";
                getline(cin >> ws, namecon);
                if (fs::exists( fs::path(path) / (namecon + ".txt"))) {
                    cout << "\nКонфиг " << namecon << " уже существует." << endl;
                    cout << "------------------------------\n";
                    system("pause");
                    break;
                }
                if (namecon == "0") {
                    break;
                }
                // cin.ignore();
                cout << "Введите команды.\nПример: taskkill /IM firefox.exe /F - закрытие;  start steam://rungameid/730 - открытие.\n";
                cout << "--------------------------------\n";
                ofstream file1("configs/" + namecon + ".txt", ios::app);
                file1 << "cls" << endl;
                while (true) {
                    getline(cin >> ws, setincon);
                    if (setincon == "0" || namecon == "0") {
                        exitcase = true;
                        break;
                    }
                    if (file1.is_open()) {
                        file1 << setincon << "\n";
                    }
                    else cout << "\nОшибка открытия файла или такой файл уже существует.";
                }
                if (exitcase) {
                    cout << "\nКонфиг успешно создан.\n";
                    cout << "--------------------------------\n";
                    file1.close();
                    system("pause");
                    break;
                }
            }

            case 3: {
                // Удаление файла.
                string delcon;

                system("cls");
                cout << "--------------------------------\n";
                if (fs::exists(path) && fs::is_directory(path)) {
                    int i = 0;
                    for (const auto& entry : fs::directory_iterator(path)) {
                        i++;
                        cout << i << ". " << entry.path().stem().string() << endl;
                    }
                }
                cout << "--------------------------------\n";
                cout << "Введите название конфига, который вы хотите удалить: ";
                getline(cin >> ws, delcon);
                if (!delcon.empty() && fs::exists("configs/" + delcon + ".txt")) {
                        fs::remove("configs/" + delcon + ".txt");
                        Sleep(1000);

                        cout << "Конфиг " << delcon << " успешно удален.\n";
                        cout << "--------------------------------\n";
                    }
                else {
                    cout << "Конфиг " << delcon << " Не найден.\n";
                    cout << "--------------------------------\n";
                }
                system("pause");
                break;
            }
            case 0:
                return 0;
        }
    }
}