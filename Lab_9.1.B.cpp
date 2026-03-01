// Lab_9.1.B.cpp
// Ганжа Дмитро
// Лабораторна робота #9.1.B
// Послідовний пошук в масиві структур.
// Варіант 11
#include <iostream>
#include <iomanip>
#include <string>
#ifndef UNIT_TESTING
#include <windows.h>
#endif
using namespace std;

enum Specialty { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYS_INF, HANDICRAFT };
string specialtyStr[] = { "КН", "ІНФ", "МЕ", "ФІ", "ТРУД" };

struct Student {
    string surname;
    int studentId;
    int course;
    Specialty specialty;
    int physics;
    int math;
    union {
        int programming;
        int numericalMethods;
        int pedagogy;
    };
};

void Create(Student* p, const int N);
void Print(Student* p, const int N);
void CalculateSatisfactory(Student* p, const int N, int& f, int& m, int& pr, int& nm, int& pd);
void FindHighAchievers(Student* p, const int N);

#ifndef UNIT_TESTING
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int N;
    cout << "Введіть кількість студентів: "; cin >> N;
    Student* p = new Student[N];
    Create(p, N);
    Print(p, N);
    int fiz = 0, mat = 0, prog = 0, num = 0, ped = 0;
    CalculateSatisfactory(p, N, fiz, mat, prog, num, ped);
    cout << "\nКількість оцінок 'задовільно' (3):" << endl;
    cout << "Фізика: " << fiz << endl;
    cout << "Математика: " << mat << endl;
    cout << "Програмування: " << prog << endl;
    cout << "Чисельні методи: " << num << endl;
    cout << "Педагогіка: " << ped << endl;
    FindHighAchievers(p, N);
    delete[] p;
    return 0;
}
#endif

void Create(Student* p, const int N) {
    for (int i = 0; i < N; i++) {
        cout << "\n--- Студент " << i + 1 << " ---" << endl;
        cout << "Прізвище: ";
        cin >> p[i].surname;
        cout << "Номер залікової книжки: ";
        cin >> p[i].studentId;
        cout << "Курс: ";
        cin >> p[i].course;
        cout << "Спеціальність (0-КН, 1-ІНФ, 2-МЕ, 3-ФІ, 4-ТРУД): ";
        int sp; cin >> sp;
        p[i].specialty = (Specialty)sp;
        cout << "Оцінка з фізики: ";
        cin >> p[i].physics;
        cout << "Оцінка з математики: ";
        cin >> p[i].math;
        if (p[i].specialty == COMPUTER_SCIENCE) {
            cout << "Оцінка з програмування: ";
            cin >> p[i].programming;
        }
        else if (p[i].specialty == INFORMATICS) {
            cout << "Оцінка з чисельних методів: ";
            cin >> p[i].numericalMethods;
        }
        else {
            cout << "Оцінка з педагогіки: ";
            cin >> p[i].pedagogy;
        }
    }
}

void Print(Student* p, const int N) {
    cout << "\n" << left
        << setw(15) << "Прізвище"
        << setw(10) << "Залік.кн"
        << setw(7) << "Курс"
        << setw(8) << "Спец."
        << setw(8) << "Фізика"
        << setw(8) << "Матем."
        << setw(12) << "Спец.предм."
        << endl;
    cout << string(68, '-') << endl;
    for (int i = 0; i < N; i++) {
        int specSubject = p[i].programming; 
        cout << left
            << setw(15) << p[i].surname
            << setw(10) << p[i].studentId
            << setw(7) << p[i].course
            << setw(8) << specialtyStr[p[i].specialty]
            << setw(8) << p[i].physics
            << setw(8) << p[i].math
            << setw(12) << specSubject
            << endl;
    }
}

void CalculateSatisfactory(Student* p, const int N, int& f, int& m, int& pr, int& nm, int& pd) {
    for (int i = 0; i < N; i++) {
        if (p[i].physics == 3) f++;
        if (p[i].math == 3) m++;
        if (p[i].specialty == COMPUTER_SCIENCE && p[i].programming == 3) pr++;
        if (p[i].specialty == INFORMATICS && p[i].numericalMethods == 3) nm++;
        if (p[i].specialty != COMPUTER_SCIENCE &&
            p[i].specialty != INFORMATICS && p[i].pedagogy == 3) pd++;
    }
}

void FindHighAchievers(Student* p, const int N) {
    cout << "\nСтуденти з високими оцінками з фізики та математики (4 або 5):" << endl;
    bool found = false;
    for (int i = 0; i < N; i++) {
        if ((p[i].physics == 4 || p[i].physics == 5) &&
            (p[i].math == 4 || p[i].math == 5)) {
            cout << p[i].surname
                << " (залік. " << p[i].studentId << ")"
                << " Фізика: " << p[i].physics
                << " Математика: " << p[i].math
                << endl;
            found = true;
        }
    }
    if (!found)
        cout << "Таких студентів не знайдено." << endl;
}