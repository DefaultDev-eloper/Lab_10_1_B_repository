#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

enum Spec { KN, INF, ME, FI, TN };

string specStr[] = { "Комп'ютерні науки", "Інформатика", "Математика та економіка",
                     "Фізика та інформатика", "Трудове навчання" };

struct Student
{
    string   prizv;
    unsigned kurs;
    Spec     spec;
    int      fizyka;
    int      matematyka;
    union
    {
        int programuvannya;
        int chyselniMetody;
        int pedagogika;
    };
};

void Create(Student* s, const int N);
void Print(Student* s, const int N);
void Averages(Student* s, const int N, double& fiz, double& mat,
    double& prog, double& chys, double& ped);
int FizEqual45(Student* s, const int N);
int ReadMark(const string name);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть N: "; cin >> N;
    Student* s = new Student[N];

    Create(s, N);
    Print(s, N);

    double fiz, mat, prog, chys, ped;
    Averages(s, N, fiz, mat, prog, chys, ped);
    cout << fixed << setprecision(2);
    cout << "Середній бал з фізики: " << fiz << endl;
    cout << "Середній бал з математики: " << mat << endl;
    cout << "Середній бал з програмування: " << prog << endl;
    cout << "Середній бал з чисельних методів: " << chys << endl;
    cout << "Середній бал з педагогіки: " << ped << endl << endl;

    cout << "Кількість студентів, які отримали з фізики 5 або 4: "
        << FizEqual45(s, N) << endl;

    delete[] s;
    return 0;
}

int ReadMark(const string name)
{
    int mark;
    do {
        cout << "   Оцінка з " << name << " (1-5): ";
        cin >> mark;
    } while (mark < 1 || mark > 5);
    return mark;
}

void Create(Student* s, const int N)
{
    int spec;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.get();
        cin.sync();

        cout << "   Прізвище: "; getline(cin, s[i].prizv);
        cout << "   Курс: "; cin >> s[i].kurs;
        do {
            cout << "   Спеціальність (0 - Комп'ютерні науки, 1 - Інформатика, "
                "2 - Математика та економіка, 3 - Фізика та інформатика, "
                "4 - Трудове навчання): ";
            cin >> spec;
        } while (spec < 0 || spec > 4);
        s[i].spec = (Spec)spec;

        s[i].fizyka = ReadMark("фізики");
        s[i].matematyka = ReadMark("математики");

        switch (s[i].spec)
        {
        case KN:
            s[i].programuvannya = ReadMark("програмування");
            break;
        case INF:
            s[i].chyselniMetody = ReadMark("чисельних методів");
            break;
        case ME:
        case FI:
        case TN:
            s[i].pedagogika = ReadMark("педагогіки");
            break;
        }
        cout << endl;
    }
}

void Print(Student* s, const int N)
{
    cout << string(126, '=') << endl;
    cout << "| " << setw(3) << right << "№"
        << " | " << setw(13) << left << "Прізвище"
        << " | " << setw(5) << right << "Курс"
        << " | " << setw(23) << left << "Спеціальність"
        << " | " << setw(6) << right << "Фізика"
        << " | " << setw(10) << right << "Математика"
        << " | " << setw(13) << right << "Програмування"
        << " | " << setw(15) << right << "Чисельні методи"
        << " | " << setw(10) << right << "Педагогіка"
        << " |" << endl;
    cout << string(126, '-') << endl;
    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(3) << right << i + 1
            << " | " << setw(13) << left << s[i].prizv
            << " | " << setw(5) << right << s[i].kurs
            << " | " << setw(23) << left << specStr[s[i].spec]
            << " | " << setw(6) << right << s[i].fizyka
            << " | " << setw(10) << right << s[i].matematyka;

        cout << " | " << setw(13) << right;
        if (s[i].spec == KN)
            cout << s[i].programuvannya;
        else
            cout << "";

        cout << " | " << setw(15) << right;
        if (s[i].spec == INF)
            cout << s[i].chyselniMetody;
        else
            cout << "";

        cout << " | " << setw(10) << right;
        if (s[i].spec == ME || s[i].spec == FI || s[i].spec == TN)
            cout << s[i].pedagogika;
        else
            cout << "";

        cout << " |" << endl;
    }
    cout << string(126, '=') << endl;
    cout << endl;
}

void Averages(Student* s, const int N, double& fiz, double& mat,
    double& prog, double& chys, double& ped)
{
    fiz = mat = prog = chys = ped = 0;
    int nProg = 0, nChys = 0, nPed = 0;

    for (int i = 0; i < N; i++)
    {
        fiz += s[i].fizyka;
        mat += s[i].matematyka;
        switch (s[i].spec)
        {
        case KN:
            prog += s[i].programuvannya;
            nProg++;
            break;
        case INF:
            chys += s[i].chyselniMetody;
            nChys++;
            break;
        case ME:
        case FI:
        case TN:
            ped += s[i].pedagogika;
            nPed++;
            break;
        }
    }
    if (N > 0)
    {
        fiz /= N;
        mat /= N;
    }
    if (nProg > 0)
        prog /= nProg;
    if (nChys > 0)
        chys /= nChys;
    if (nPed > 0)
        ped /= nPed;
}
int FizEqual45(Student* s, const int N)
{
    int count = 0;
    for (int i = 0; i < N; i++)
        if (s[i].fizyka == 4 || s[i].fizyka == 5)
            count++;
    return count;
}