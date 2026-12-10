# Примеры решения задач к лабораторной работе по теме &laquo;Файлы и структуры&raquo;

## Задание №1

### Условие

В текстовом файле `people.txt` хранятся данные о нескольких студентах. В первой строке файла указывается количество студентов, и затем идут сами сведения. Информация о каждом студенте размещается в отдельной строке, и сведения о нём перечисляются через пробел. Информация о студенте включает следующие элементы:

* фамилия (последовательность букв без пробелов);
* имя (последовательность букв без пробелов);
* рост (целое число);
* вес (дробное число);
* дата рождения (в формате `YYYY-MM-DD`).

Ниже показан пример файла `people.txt`:

```txt
5
Tkachenko Irina 175 52.3 2007-03-19
Sokolov Ivan 179 75.4 2008-08-25
Lee Alina 172 50.8 2007-03-19
Polkovsky Oleg 182 77.9 1987-02-01
Tkachenko Diana 169 48.3 2007-03-19
```

*Отсортируйте студентов по дате рождения (начиная с тех, кто родился раньше), а если даты рождения совпадают, то по фамилии; если же у них и фамилия одинаковая, то по имени. Отсортированный перечень студентов сохраните в текстовом файле `sorted_people.txt`.*

После того как вы отсортируете студентов в нужном порядке, распечайте их на экране (желательно в табличном виде, чтобы всё было красиво) и затем выгрузите в выходной файл.

### Решение

```cpp
#include <ctime>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Для удобства соберём данные по каждому студенту в объект типа Student
struct Student {
    char last_name[21];
    char first_name[13];
    int height;
    double weight;
    time_t birth_date;
};

// С помощью этой функции будем красиво распечатывать сведения о каком-либо студенте.
// Выводить данные можно и на консоль (out = cout), и в текстовый файл (out = fout).
void print_student(ostream& out, const Student& student)
{
    out << setw(20) << left << student.last_name << " ";
    out << setw(12) << left << student.first_name << " ";
    out << setw(5) << student.height << " ";
    out << setw(8) << setprecision(2) << fixed << student.weight << " ";

    tm* birth_tm = localtime(&student.birth_date);
    out << put_time(birth_tm, "%d %B %Y") << endl;
}

// Функция, которая сравнивает двух студентов, `a` и `b`:
// она возвращает `true`, если a < b, и `false` - в противном случае.
bool compare_students(const Student& a, const Student& b)
{
    if (a.birth_date != b.birth_date)
        return a.birth_date < b.birth_date;
    
    if (strcmp(a.last_name, b.last_name) != 0)
        return strcmp(a.last_name, b.last_name) < 0;

    return strcmp(a.first_name, b.first_name) < 0;
}

int main(int argc, char* argv[])
{
    ifstream fin("people.txt");

    int n;
    fin >> n;

    Student* students = new Student[n];

    for (int i = 0; i < n; i++) {
        fin >> students[i].last_name >> students[i].first_name;
        fin >> students[i].height >> students[i].weight;

        tm birth_tm = {0};
        fin >> get_time(&birth_tm, "%Y-%m-%d");
        students[i].birth_date = mktime(&birth_tm);
    }

    fin.close();

    cout << "Students before sorting:" << endl;
    for (int i = 0; i < n; i++) {
        print_student(cout, students[i]);
    }

    sort(students, students + n, compare_students);
    cout << endl;

    cout << "Students after sorting:" << endl;
    for (int i = 0; i < n; i++) {
        print_student(cout, students[i]);
    }

    ofstream fout("sorted_people.txt");

    fout << n << endl;

    for (int i = 0; i < n; i++) {
        print_student(fout, students[i]);
    }
    
    fout.close();

    delete[] students;

    return 0;
}
```

## Задание №2

### Условие

Преобразуйте данные из файла `sorted_people.txt` в двоичный формат и сохраните результат
в файле `sorted_people.dat`.

### Решение

```cpp
#include <ctime>
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

// Для удобства соберём данные по каждому студенту в объект типа Student
struct Student {
    char last_name[21];
    char first_name[13];
    int height;
    double weight;
    time_t birth_date;
};

int main(int argc, char* argv[])
{
    ifstream fin("sorted_people.txt");
    ofstream fout("sorted_people.dat", ios::binary);

    int n;
    fin >> n;
    fout.write((char *)&n, sizeof(n));

    for (int i = 0; i < n; i++) {
        Student student = {0};
        fin >> student.last_name >> student.first_name;
        fin >> student.height >> student.weight;

        tm birth_tm = {0};
        fin >> get_time(&birth_tm, "%d %B %Y");
        student.birth_date = mktime(&birth_tm);

        fout.write((char *)&student, sizeof(student));
    }

    fin.close();
    fout.close();

    return 0;
}
```

## Задание 3

### Условие

Прочитайте данные о студентах, хранящиеся в файле `sorted_people.dat`,
и распечатайте на экране сведения о самом высоком студенте и самом лёгком.
Если таких студентов окажется несколько, то возьмите любого среди них.

### Решение

#### Первый способ: без запоминания всех студентов в массив

```cpp
#include <ctime>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Для удобства соберём данные по каждому студенту в объект типа Student
struct Student
{
    char last_name[21];
    char first_name[13];
    int height;
    double weight;
    time_t birth_date;
};

// С помощью этой функции будем красиво распечатывать сведения о каком-либо студенте.
// Выводить данные можно и на консоль (out = cout), и в текстовый файл (out = fout).
void print_student(ostream &out, const Student &student)
{
    out << setw(20) << left << student.last_name << " ";
    out << setw(12) << left << student.first_name << " ";
    out << setw(5) << student.height << " ";
    out << setw(8) << setprecision(2) << fixed << student.weight << " ";

    tm *birth_tm = localtime(&student.birth_date);
    out << put_time(birth_tm, "%d %B %Y") << endl;
}

int main(int argc, char *argv[])
{
    ifstream fin("sorted_people.dat", ios::binary);

    int n;
    fin.read((char *)&n, sizeof(n));

    Student tallest_student = {0};  // самый высокий студент
    Student lightest_student = {0};  // самый лёгкий студент

    for (int i = 0; i < n; i++)
    {
        Student student;
        fin.read((char *)&student, sizeof(student));

        if (tallest_student.height == 0 || student.height > tallest_student.height)
            tallest_student = student;

        if (lightest_student.weight == 0 || student.weight < lightest_student.weight)
            lightest_student = student;
    }

    fin.close();

    cout << "The tallest student:" << endl;
    print_student(cout, tallest_student);

    cout << endl;

    cout << "The lightest student:" << endl;
    print_student(cout, lightest_student);

    return 0;
}
```

#### Второй способ: с запоминанием всех студентов в массив

```cpp
#include <ctime>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Для удобства соберём данные по каждому студенту в объект типа Student
struct Student
{
    char last_name[21];
    char first_name[13];
    int height;
    double weight;
    time_t birth_date;
};

// С помощью этой функции будем красиво распечатывать сведения о каком-либо студенте.
// Выводить данные можно и на консоль (out = cout), и в текстовый файл (out = fout).
void print_student(ostream &out, const Student &student)
{
    out << setw(20) << left << student.last_name << " ";
    out << setw(12) << left << student.first_name << " ";
    out << setw(5) << student.height << " ";
    out << setw(8) << setprecision(2) << fixed << student.weight << " ";

    tm *birth_tm = localtime(&student.birth_date);
    out << put_time(birth_tm, "%d %B %Y") << endl;
}

// Возвращает `true`, если студент `a` ниже по росту, чем студент `b`,
// и `false` в противном случае.
bool shorter(const Student &a, const Student &b)
{
    return a.height < b.height;
}

// Возвращает `true`, если студент `a` легче студента `b`,
// и `false` в противном случае.
bool lighter(const Student &a, const Student &b)
{
    return a.weight < b.weight;
}

int main(int argc, char *argv[])
{
    ifstream fin("sorted_people.dat", ios::binary);

    int n;
    fin.read((char *)&n, sizeof(n));

    Student *students = new Student[n]{0};

    for (int i = 0; i < n; i++) {
        fin.read((char *)&students[i], sizeof(Student));
    }

    fin.close();

    Student *x = max_element(students, students + n, shorter);
    Student *y = min_element(students, students + n, lighter);

    cout << "The tallest student:" << endl;
    print_student(cout, *x);
 
    cout << endl;

    cout << "The lightest student:" << endl;
    print_student(cout, *y);

    delete[] students;

    return 0;
}
```
