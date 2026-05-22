#include <iostream>
using namespace std;

void runLaba1();
void runLaba2();
void runLaba3();

int main() {
    int choice;

    while (true) {
        cout << "\n    КУРСОВАЯ   \n";
        cout << "1. Лабораторная 1\n";
        cout << "2. Лабораторная 2\n";
        cout << "3. Лабораторная 3\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
            case 1:
                runLaba1();
                break;
            case 2:
                runLaba2();
                break;
            case 3:
                runLaba3();
                break;
            case 0:
                cout << "Выход...\n";
                return 0;
            default:
                cout << "Неверный выбор\n";
        }
    }
}