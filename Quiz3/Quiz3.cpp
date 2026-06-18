#include <iostream>
#include <fstream>
using namespace std;
// ================= INCLUDES =================
// --------------------------------------------
// ================= STRUCT =================
struct Student
{
    string firstName;
    string lastName;
    int id;
    double grade;
};

const int MAX = 5;
const int ASSIGNMENTS = 5;

// ================= FUNCTION PROTOTYPES =================
void loadStudents(Student students[], int& count);
void printTable(double grades[][ASSIGNMENTS], Student students[], int count);
void calculateAverage(double grades[][ASSIGNMENTS], Student students[], int count);

// ================= MAIN =================
int main()
{
    Student students[MAX];
    double grades[MAX][ASSIGNMENTS];

    int count = 0;

    loadStudents(students, count);

    // generate grades
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j <= ASSIGNMENTS; j++)       // ERROR 1
        {
            grades[i][j] = rand() % 41 + 60;
        }
    }

    calculateAverage(grades, students, count);

    printTable(grades, students, count);

    return 0;
}

// ================= LOAD =================
void loadStudents(Student students[], int& count)
{
    ifstream infile("students.txt");

    while (count < MAX &&
        infile >> students[count].firstName
        >> students[count].lastName
        >> students[count].id
        >> students.count.grade)          // ERROR 2
    {
        count++;
    }
}

// ================= PRINT =================
void printTable(double grades[][], Student students[], int count)  // ERROR 3
{
    cout << "ID ";

    for (int j = 0; j < ASSIGNMENTS; j++)
        cout << "A" << j << " ";                     

    cout << "AVG\n";

    for (int i = 0; i <= count; i++)                 // ERROR 4
    {
        cout << students[i].id << " ";

        for (int j = 0; j < ASSIGNMENTS; j++)
        {
            cout << grades[j][i] << " ";            
        }

        cout << students[i].grade << "\n  ";        
    }
}

// ================= CALCULATE =================
void calculateAverage(double grades[][ASSIGNMENTS], Student& students[], int count)    //ERROR 5
{
    for (int i = 0; i < count; i++)
    {
        double sum = 0;

        for (int j = 0; j < ASSIGNMENTS; j++)
        {
            sum += grades[i][j];
        }

        students.grade = sum / ASSIGNMENTS;          // ERROR 6
    }

    ofstream outfile("students.txt");

    for (int i = 0; i < count; i++)
    {
        outfile << students[i].firstName << " "
            << students[i].lastName << " "
            << students[i].id << " "
            << students[i].grade << " "
            << endl;
    }
}