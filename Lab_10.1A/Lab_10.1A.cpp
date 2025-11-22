#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

#pragma pack(push, 1)

enum Speciality { ITIS, RE, KN, KI, PZ };
string speciality_str[] = {
    "Інформатика",
    "Радіоелектроніка",
    "Комп'ютерні науки",
    "Комп'ютерна інженерія",
    "Програмне забезпечення"
};

struct Student {
    string surname;
    int course;
    Speciality speciality;
    int grade_physics;
    int grade_math;
    int grade_info;
};

#pragma pack(pop)

void Create(Student* S, int N);
void Print(const Student* S, int N);
void PrintExcellent(const Student* S, int N);
double PercentageAverageMore45(const Student* S, int N);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів: ";
    cin >> N;

    Student* S = new Student[N];

    Create(S, N);
    Print(S, N);

    cout << "\nСтуденти, які навчаються на \"відмінно\":\n";
    PrintExcellent(S, N);

    cout << fixed << setprecision(2);
    cout << "\nВідсоток студентів із середнім балом > 4.5: "
        << PercentageAverageMore45(S, N) << "%\n";

    delete[] S;
    return 0;
}

// --- CREATE ---
void Create(Student* S, int N) {
    for (int i = 0; i < N; i++) {
        int spec;
        cout << "Номер студента: " << i + 1 << endl;
        cin.get();
        cin.sync();

        cout << "Прізвище: ";
        getline(cin, S[i].surname);

        cout << "Курс: ";
        cin >> S[i].course;

        cout << "Спеціальність(0 - Інформатика, 1 - Радіоелектроніка, 2 - Комп'ютерні науки,";
        cout << "\n3 - Комп'ютерна інженерія, 4 - Програмне забезпечення): ";

        cin >> spec;
        S[i].speciality = (Speciality)spec;

        cout << "Оцінка з фізики  : ";
        cin >> S[i].grade_physics;

        cout << "Оцінка з математики: ";
        cin >> S[i].grade_math;

        cout << "Оцінка з інформатики: ";
        cin >> S[i].grade_info;

        cout << endl;
    }
}

// --- PRINT ---
void Print(const Student* S, int N) {
    cout << "\n+----+----------------+-------+--------------------------+---------+-------------+--------------+\n";
    cout << "| №  | Прізвище       | Курс  | Спеціальність            | Фізика  | Математика  |  Інформатика |\n";
    cout << "+----+----------------+-------+--------------------------+---------+-------------+--------------+\n";

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << left << i + 1 << " ";
        cout << "| " << setw(15) << left << S[i].surname;
        cout << "| " << setw(6) << left << S[i].course;
        cout << "| " << setw(25) << left << speciality_str[S[i].speciality];
        cout << "| " << setw(8) << left << S[i].grade_physics;
        cout << "| " << setw(12) << left << S[i].grade_math;
        cout << "| " << setw(13) << left << S[i].grade_info << "|\n";
    }

    cout << "+----+----------------+-------+--------------------------+---------+-------------+--------------+\n\n";
}

// --- PRINT EXCELLENT ---
void PrintExcellent(const Student* S, int N) {
    bool found = false;
    for (int i = 0; i < N; i++) {
        if (S[i].grade_physics == 5 &&
            S[i].grade_math == 5 &&
            S[i].grade_info == 5) {
            cout << S[i].surname << endl;
            found = true;
        }
    }
    if (!found) cout << "Немає студентів, які вчаться лише на 5.\n";
}

// --- PERCENTAGE ---
double PercentageAverageMore45(const Student* S, int N) {
    int count = 0;
    for (int i = 0; i < N; i++) {
        double avg = (S[i].grade_physics +
            S[i].grade_math +
            S[i].grade_info) / 3.0;
        if (avg > 4.5)
            count++;
    }
    return (count * 100.0) / N;
}


