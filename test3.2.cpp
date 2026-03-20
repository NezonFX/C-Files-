#include <iostream>
#include <fstream>
using namespace std;

struct Student
{
    char name[40];
    int age;
    char pol;
    int course;
    double marks;
};

int createFile(char *students, int n)
{
    ofstream outfile(students, ios::binary);
    if (!outfile)
    {
        cout << "error 1" << endl;
        return 1;
    }
    Student student;
    for (int i = 1; i <= n; i++)
    {
        cout << "Студент №: " << i << endl;
        cout << "Введите ФИО студента: ";
        cin.ignore();
        cin.getline(student.name, 40);
        cout << "Введите возраст студента: ";
        cin >> student.age;
        cout << "Введите пол студента(M/F) ";
        cin >> student.pol;
        cout << "Введите курс студента: ";
        cin >> student.course;
        cout << "Введите средний балл студента: ";
        cin >> student.marks;
        outfile.write(reinterpret_cast<char *>(&student), sizeof(Student));
    }
    outfile.close();
    return 0;
}

int readFile(char *students)
{
    ifstream infile(students, ios::binary);
    if (!infile)
    {
        cout << "error 2" << endl;
        return 2;
    }
    Student student;
    infile.read(reinterpret_cast<char *>(&student), sizeof(Student));
    int count = 0;
    while (!infile.eof())
    {
        count++;
        cout << count << ". ";
        cout << student.name << " ";
        cout << student.age << " ";
        cout << "Пол: " << student.pol << " ";
        cout << "Курс: " << student.course << " ";
        cout << "Средний балл " << student.marks << " ";
        infile.read(reinterpret_cast<char *>(&student), sizeof(Student));
        cout << endl;
    }
    infile.close();
    return 0;
}

int findBest(char *students, char *bests, int targetCourse)
{
    ofstream outfile(bests, ios::binary);
    if (!outfile)
    {
        cout << "error 3" << endl;
        return 3;
    }
    ifstream infile(students, ios::binary);
    if (!infile)
    {
        cout << "error 4" << endl;
        return 4;
    }
    Student student;
    infile.read(reinterpret_cast<char *>(&student), sizeof(Student));
    while (!infile.eof())
    {
        if (student.course == targetCourse && student.marks >= 8)
        {
            outfile.write(reinterpret_cast<char *>(&student), sizeof(Student));
        }
        infile.read(reinterpret_cast<char *>(&student), sizeof(Student));
    }
    return 0;
}

int main()
{
    int n, course;
    cout << "Введите количество студентов: ";
    cin >> n;
    char students[100] = "students.bin";
    createFile(students, n);
    readFile(students);
    char bests[100] = "Best.bin";
    cout << "Введите курс, на котором хотите искать: ";
    cin >> course;
    findBest(students, bests, course);
    cout << "Студенты-отличники: " << endl;
    readFile(bests);
    return 0;
}