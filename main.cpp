// Лабораторна робота № 10.1, рівень B, варіант 9. Послідовний пошук в масиві структур
#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>   // SetConsoleCP, SetConsoleOutputCP
using namespace std;

// Спеціальності
enum Spec { KN, INF, ME, FI, TN };

// Кількість оцінок «відмінно» (5) з кожного предмету
struct FiveCounts
{
    int physics;      // фізика
    int math;         // математика
    int programming;  // програмування (лише КН)
    int numMethods;   // чисельні методи (лише ІНФ)
    int pedagogy;     // педагогіка (ME, FI, TN)
};

struct Student
{
    string prizv;
    int    kurs;
    Spec   spec;
    int    physics;
    int    math;
    union                  // третя оцінка залежить від спеціальності
    {
        int programming;   // КН
        int numMethods;    // ІНФ
        int pedagogy;      // ME, FI, TN
    };
};

void Create(Student* s, const int N);
void Print(const Student* s, const int N);
FiveCounts CountFives(const Student* s, const int N);
int CountPhysicsAndMathFive(const Student* s, const int N);
int Len(const string& s);
string Pad(const string& s, const int width);
string SpecName(const Spec spec);

int main()
{                              // кирилиця: консоль у UTF-8
    SetConsoleCP(65001);       // введення в UTF-8
    SetConsoleOutputCP(65001); // виведення в UTF-8

    int N;
    cout << "Введіть кількість студентів N: "; cin >> N;

    Student* s = new Student[N];

    Create(s, N);
    Print(s, N);

    FiveCounts c = CountFives(s, N);
    cout << "Кількість оцінок «відмінно» з кожного предмету:" << endl;
    cout << "  фізика         : " << c.physics << endl;
    cout << "  математика     : " << c.math << endl;
    cout << "  програмування  : " << c.programming << endl;
    cout << "  чисельні методи: " << c.numMethods << endl;
    cout << "  педагогіка     : " << c.pedagogy << endl << endl;

    cout << "Кількість студентів, які отримали з фізики і математики «5»: "
        << CountPhysicsAndMathFive(s, N) << endl;

    delete[] s;
    return 0;
}

// Формування масиву студентів (введення з клавіатури)
void Create(Student* s, const int N)
{
    int spec, grade;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        cout << "     прізвище: ";
        cin >> ws;                       // пропускаємо залишки рядка після попереднього введення
        getline(cin, s[i].prizv);
        cout << "     курс: ";           cin >> s[i].kurs;
        cout << "     спеціальність (0 - Комп'ютерні науки, 1 - Інформатика,\n"
            << "        2 - Математика та економіка, 3 - Фізика та інформатика,\n"
            << "        4 - Трудове навчання): ";
        cin >> spec;
        s[i].spec = (Spec)spec;
        cout << "     оцінка з фізики: ";     cin >> s[i].physics;
        cout << "     оцінка з математики: "; cin >> s[i].math;
        switch (s[i].spec)
        {
        case KN:
            cout << "     оцінка з програмування: ";     cin >> grade;
            s[i].programming = grade;
            break;
        case INF:
            cout << "     оцінка з чисельних методів: "; cin >> grade;
            s[i].numMethods = grade;
            break;
        default:
            cout << "     оцінка з педагогіки: ";        cin >> grade;
            s[i].pedagogy = grade;
            break;
        }
        cout << endl;
    }
}

// Кількість символів (а не байтів) у рядку UTF-8
int Len(const string& s)
{
    int n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80)   // пропускаємо байти-продовження
            n++;
    return n;
}

// Рядок, доповнений пробілами праворуч до width символів
string Pad(const string& s, const int width)
{
    int d = width - Len(s);
    return d > 0 ? s + string(d, ' ') : s;
}

// Виведення масиву у вигляді таблиці (9 клітинок у рядку)
void Print(const Student* s, const int N)
{
    const string line(106, '=');
    cout << "Список студентів" << endl;   // заголовок таблиці
    cout << line << endl;
    cout << "| " << Pad("№", 3)
        << " | " << Pad("Прізвище", 13)
        << " | " << Pad("Курс", 4)
        << " | " << Pad("Спеціальність", 23)
        << " | " << Pad("Фізика", 6)
        << " | " << Pad("Матем.", 6)
        << " | " << Pad("Програм.", 8)
        << " | " << Pad("Числ.м.", 7)
        << " | " << Pad("Педагог.", 8) << " |" << endl;
    cout << line << endl;
    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(3) << right << i + 1
            << " | " << Pad(s[i].prizv, 13)
            << " | " << setw(4) << right << s[i].kurs
            << " | " << Pad(SpecName(s[i].spec), 23)
            << " | " << setw(6) << right << s[i].physics
            << " | " << setw(6) << right << s[i].math << " | ";
        // заповнена лише одна з трьох клітинок — залежно від спеціальності
        switch (s[i].spec)
        {
        case KN:
            cout << setw(8) << right << s[i].programming << " | "
                << setw(7) << "" << " | " << setw(8) << "" << " |" << endl;
            break;
        case INF:
            cout << setw(8) << "" << " | "
                << setw(7) << right << s[i].numMethods << " | "
                << setw(8) << "" << " |" << endl;
            break;
        default:
            cout << setw(8) << "" << " | " << setw(7) << "" << " | "
                << setw(8) << right << s[i].pedagogy << " |" << endl;
            break;
        }
    }
    cout << line << endl << endl;
}

// Назва спеціальності за значенням переліку
string SpecName(const Spec spec)
{
    switch (spec)
    {
    case KN:  return "Комп'ютерні науки";
    case INF: return "Інформатика";
    case ME:  return "Математика та економіка";
    case FI:  return "Фізика та інформатика";
    case TN:  return "Трудове навчання";
    }
    return "";
}

// Завдання 1: кількість оцінок «відмінно» з кожного предмету
FiveCounts CountFives(const Student* s, const int N)
{
    FiveCounts c = { 0, 0, 0, 0, 0 };
    for (int i = 0; i < N; i++)
    {
        if (s[i].physics == 5) c.physics++;
        if (s[i].math == 5)    c.math++;
        switch (s[i].spec)
        {
        case KN:  if (s[i].programming == 5) c.programming++; break;
        case INF: if (s[i].numMethods == 5)  c.numMethods++;  break;
        default:  if (s[i].pedagogy == 5)    c.pedagogy++;    break;
        }
    }
    return c;
}

// Завдання 2: кількість студентів, які отримали і з фізики, і з математики «5»
int CountPhysicsAndMathFive(const Student* s, const int N)
{
    int k = 0;
    for (int i = 0; i < N; i++)
        if (s[i].physics == 5 && s[i].math == 5)
            k++;
    return k;
}