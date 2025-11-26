#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Specialnist { KN, INF, ME, FI, TN };
string specStr[] = { "KN", "INF", "ME", "FI", "TN" };

struct Student {
    string prizv;
    int kurs;
    Specialnist spec;
    int physic;
    int math;
    int informat;
};

// Прототипи
void Create(Student* p, const int N);
void Print(Student* p, const int N);
void Sort(Student* p, const int N);
int* IndexSort(Student* p, const int N);
void PrintIndexSorted(Student* p, int* I, const int N);
int BinSearch(Student* p, const int N, const string prizv, const Specialnist spec, const int kurs);

#ifndef UNIT_TEST
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів N: "; cin >> N;
    Student* p = new Student[N];

    int menuItem;
    do {
        cout << "\n\nМеню:\n";
        cout << " [1] - Введення даних\n";
        cout << " [2] - Вивід таблиці\n";
        cout << " [3] - Фізичне сортування (Курс^, Спец^, Прізв v)\n";
        cout << " [4] - Індексне впорядкування\n";
        cout << " [5] - Бінарний пошук\n";
        cout << " [0] - Вихід\n";
        cout << "Введіть значення: "; cin >> menuItem;

        switch (menuItem)
        {
        case 1:
            Create(p, N);
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            Sort(p, N);
            cout << "Масив відсортовано фізично!" << endl;
            break;
        case 4:
            PrintIndexSorted(p, IndexSort(p, N), N);
            break;
        case 5:
        {
            cout << "Введіть ключі для пошуку:" << endl;
            int ikurs, ispec;
            string iprizv;
            cout << " Курс: "; cin >> ikurs;
            cout << " Спеціальність (0-KN, 1-INF, 2-ME, 3-FI, 4-TN): "; cin >> ispec;
            cin.get(); cin.sync();
            cout << " Прізвище: "; getline(cin, iprizv);

            // Для бінарного пошуку масив має бути відсортований
            Sort(p, N);

            int idx = BinSearch(p, N, iprizv, (Specialnist)ispec, ikurs);

            if (idx != -1)
                cout << "Знайдено студента в позиції: " << idx + 1 << endl;
            else
                cout << "Студента не знайдено." << endl;
        }
        break;
        case 0:
            break;
        default:
            cout << "Помилка! Введіть інше значення." << endl;
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}
#endif

void Create(Student