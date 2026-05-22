#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Student {
    string fio;
    char gender;
    int group;
    int numberInGroup;

    int exams[3];
    int credits[5];
};

const int MAX = 100;

Student students[MAX];
int countStudents = 0;

void loadFromFile() {
    ifstream file("students.txt");
    if (!file) return;

    countStudents = 0;
    while (countStudents < MAX) {
        Student s;
        if (!getline(file, s.fio)) break;
        if (s.fio.empty()) break;

        file >> s.gender >> s.group >> s.numberInGroup;
        for (int i = 0; i < 3; i++) file >> s.exams[i];
        for (int i = 0; i < 5; i++) file >> s.credits[i];
        file.ignore(1000, '\n');

        students[countStudents++] = s;
    }

    file.close();
}

void saveToFile() {
    ofstream file("students.txt");

    for (int i = 0; i < countStudents; i++) {
        Student s = students[i];

        file << s.fio << endl;
        file << s.gender << " " << s.group << " " << s.numberInGroup << endl;

        for (int j = 0; j < 3; j++) file << s.exams[j] << " ";
        file << endl;

        for (int j = 0; j < 5; j++) file << s.credits[j] << " ";
        file << endl;
    }

    file.close();
}

void printStudent(const Student& s) {
    cout << "\nФИО: " << s.fio << endl;
    cout << "Пол: " << s.gender << endl;
    cout << "Группа: " << s.group << endl;
    cout << "Номер в группе: " << s.numberInGroup << endl;

    cout << "Экзамены: ";
    for (int i = 0; i < 3; i++) cout << s.exams[i] << " ";

    cout << "\nЗачеты: ";
    for (int i = 0; i < 5; i++) cout << s.credits[i] << " ";

    cout << "\n-----------------\n";
}

int getNextNumberInGroup(int group) {
    int maxNumber = 0;
    for (int i = 0; i < countStudents; i++) {
        if (students[i].group == group && students[i].numberInGroup > maxNumber)
            maxNumber = students[i].numberInGroup;
    }
    return maxNumber + 1;
}

int inputMark() {
    int x;

    while (true) {
        cin >> x;

        if (x >= 2 && x <= 5) return x;

        cout << "Введите оценку 2-5: ";
    }
}

Student createStudent() {
    Student s;

    cin.ignore();

    while (true) {
        cout << "ФИО: ";
        getline(cin, s.fio);
        if (s.fio != "") break;
        cout << "ФИО не может быть пустым.\n";
    }

    while (true) {
        cout << "Пол (M/F): ";
        cin >> s.gender;
        if (s.gender == 'M' || s.gender == 'F') break;
        cout << "Можно вводить только M или F.\n";
    }

    while (true) {
        cout << "Группа: ";
        cin >> s.group;
        if (s.group > 0) break;
        cout << "Номер группы должен быть положительным.\n";
    }

    s.numberInGroup = getNextNumberInGroup(s.group);
    cout << "Номер в группе: " << s.numberInGroup << "\n";

    cout << "3 экзамена:\n";
    for (int i = 0; i < 3; i++)
        s.exams[i] = inputMark();

    cout << "5 зачетов:\n";
    for (int i = 0; i < 5; i++)
        s.credits[i] = inputMark();

    return s;
}

void addStudent() {
    if (countStudents >= MAX) {
        cout << "Массив заполнен\n";
        return;
    }

    students[countStudents] = createStudent();
    countStudents++;

    saveToFile();
}

void printAll() {
    for (int i = 0; i < countStudents; i++) {
        printStudent(students[i]);
    }
}

void editStudent() {
    int groupNumber, numberInGroup;
    cout << "Введите номер группы студента: ";
    cin >> groupNumber;
    cout << "Введите номер в группе: ";
    cin >> numberInGroup;

    for (int i = 0; i < countStudents; i++) {
        if (students[i].group == groupNumber && students[i].numberInGroup == numberInGroup) {
            cout << "Редактируем студента:\n";
            printStudent(students[i]);

            cin.ignore();

            cout << "Новое ФИО: ";
            getline(cin, students[i].fio);

            cout << "Пол (M/F): ";
            cin >> students[i].gender;

            cout << "Группа: ";
            cin >> students[i].group;

            cout << "3 экзамена:\n";
            for (int j = 0; j < 3; j++)
                students[i].exams[j] = inputMark();

            cout << "5 зачетов:\n";
            for (int j = 0; j < 5; j++)
                students[i].credits[j] = inputMark();

            saveToFile();
            cout << "Изменения сохранены!\n";
            return;
        }
    }

    cout << "Студент не найден!\n";
}

void printByGroup() {
    int g;
    cout << "Введите номер группы: ";
    cin >> g;

    bool found = false;
    for (int i = 0; i < countStudents; i++) {
        if (students[i].group == g) {
            printStudent(students[i]);
            found = true;
        }
    }

    if (!found) cout << "Студентов в этой группе нет.\n";
}

double average(const Student& s) {
    int sum = 0;
    for (int i = 0; i < 3; i++) sum += s.exams[i];
    for (int i = 0; i < 5; i++) sum += s.credits[i];
    return sum / 8.0;
}

void printTopStudents() {
    if (countStudents == 0) {
        cout << "Нет студентов\n";
        return;
    }

    Student temp[MAX];
    int n = countStudents;
    for (int i = 0; i < n; i++)
        temp[i] = students[i];

    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (average(temp[j]) < average(temp[j+1])) {
                Student t = temp[j];
                temp[j] = temp[j+1];
                temp[j+1] = t;
            }
        }
    }

    int topCount = n < 5 ? n : 5;
    cout << "\nТОП " << topCount << " студентов по среднему баллу:\n";

    for (int i = 0; i < topCount; i++) {
        cout << "Средний балл: " << average(temp[i]) << endl;
        printStudent(temp[i]);
        cout << flush;
    }
}

void countByGender() {
    int male = 0, female = 0;
    for (int i = 0; i < countStudents; i++) {
        if (students[i].gender == 'M') male++;
        else if (students[i].gender == 'F') female++;
    }
    cout << "Мужчин: " << male << "\nЖенщин: " << female << endl;
}

bool hasScholarship(const Student& s) {
    for (int i = 0; i < 3; i++) if (s.exams[i] <= 3) return false;
    for (int i = 0; i < 5; i++) if (s.credits[i] <= 3) return false;
    return true;
}

void printByGrades() {
    cout << "\nСтуденты без стипендии:\n";
    for (int i = 0; i < countStudents; i++)
        if (!hasScholarship(students[i]))
            printStudent(students[i]);

    cout << "\nУчатся только на 4 и 5:\n";
    for (int i = 0; i < countStudents; i++) {
        bool ok = true;
        for (int j = 0; j < 3; j++) if (students[i].exams[j] < 4) ok = false;
        for (int j = 0; j < 5; j++) if (students[i].credits[j] < 4) ok = false;
        if (ok) printStudent(students[i]);
    }

    cout << "\nУчатся только на 5:\n";
    for (int i = 0; i < countStudents; i++) {
        bool ok = true;
        for (int j = 0; j < 3; j++) if (students[i].exams[j] != 5) ok = false;
        for (int j = 0; j < 5; j++) if (students[i].credits[j] != 5) ok = false;
        if (ok) printStudent(students[i]);
    }
}

void printByNumberInGroup() {
    int k;
    cout << "Введите номер в группе: ";
    cin >> k;

    bool found = false;
    for (int i = 0; i < countStudents; i++) {
        if (students[i].numberInGroup == k) {
            printStudent(students[i]);
            found = true;
        }
    }

    if (!found) {
        cout << "Студентов с таким номером в группе нет.\n";
    }
}



//идз
struct Order {
    string customerName; 
    string workName;   
    int quantity;      
    int pages;       
    string coverType;   
    double cost;  
    bool urgent;
};

void printLargeOrders(Order orders[], int n) {
    cout << "Заказы с тиражом > 1000:\n";
    for (int i = 0; i < n; i++) {
        if (orders[i].quantity > 1000) {
            cout << orders[i].customerName << ", " 
                 << orders[i].workName << ", тираж: " << orders[i].quantity 
                 << ", стоимость: " << orders[i].cost << "\n";
        }
    }
}

void printTotalCost(Order orders[], int n) {
    double total = 0;
    for (int i = 0; i < n; i++) {
        total += orders[i].cost;
    }
    cout << "Сумма всех заказов: " << total << "\n";
}

void printUrgentOrders(Order orders[], int n) {
    cout << "Срочные заказы:\n";
    for (int i = 0; i < n; i++) {
        if (orders[i].urgent) {
            cout << orders[i].customerName << ", " 
                 << orders[i].workName << ", тираж: " << orders[i].quantity 
                 << ", стоимость: " << orders[i].cost << "\n";
        }
    }
}

void runLaba1() {
    loadFromFile();

    const int n = 4;
    Order orders[n] = {
        {"Иванов Иван", "Брошюра", 500, 20, "Мягкая", 1500.0, false},
        {"Петров Петр", "Книга", 1200, 200, "Твёрдая", 8000.0, true},
        {"Сидоров Сидр", "Журнал", 2000, 40, "Мягкая", 3000.0, false},
        {"Кузнецов Алексей", "Каталог", 800, 50, "Твёрдая", 4500.0, true}
    };

    printLargeOrders(orders, n);
    cout << "\n";
    printTotalCost(orders, n);
    cout << "\n";
    printUrgentOrders(orders, n);
    cout << "\n";
    int choice;

    while (true) {
        cout << "1. Добавить студента\n";
        cout << "2. Показать всех студентов\n";
        cout << "3. Редактировать студента\n";
        cout << "4. Показать студентов по группе\n";
        cout << "5. ТОП студентов\n";
        cout << "6. Кол-во студентов по полу\n";
        cout << "7. Фильтр по успеваемости\n";
        cout << "8. Показать студентов по номеру в группе\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                printAll();
                break;
            case 3:
                editStudent();
                break;
            case 4:
                printByGroup();
                break;
            case 5:
                printTopStudents();
                break;
            case 6:
                countByGender();
                break;
            case 7:
                printByGrades();
                break;
            case 8:
                printByNumberInGroup();
                break;
            case 0:
                cout << "Выход из программы...\n";
                return;
        }
    }
}
