// GradeBook.cpp
// Procedural Grade Book program
// Alexander Tarnoff

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// Global constants
const int MAX_STUDENTS = 100;
const int TEST_COUNT = 5; // change if dataset differs

// Function prototypes
int readStudentData(const string& filename, string names[], int scores[][TEST_COUNT], int maxStudents);
void computeAverages(const int scores[][TEST_COUNT], double averages[], int studentCount);
char letterGrade(double avg);
void printReport(const string names[], const int scores[][TEST_COUNT], const double averages[], int studentCount);

int main()
{
    string names[MAX_STUDENTS];
    int scores[MAX_STUDENTS][TEST_COUNT];
    double averages[MAX_STUDENTS];

    const string inputFile = "StudentGrades.txt";

    int studentCount = readStudentData(inputFile, names, scores, MAX_STUDENTS);
    if (studentCount <= 0)
    {
        cout << "No student data read. Exiting.\n";
        return 1;
    }

    computeAverages(scores, averages, studentCount);
    printReport(names, scores, averages, studentCount);

    return 0;
}

int readStudentData(const string& filename, string names[], int scores[][TEST_COUNT], int maxStudents)
{
    ifstream fin(filename);
    if (!fin)
    {
        cerr << "Error: could not open input file \"" << filename << "\".\n";
        cerr << "Make sure the file is in the program's working directory.\n";
        return 0;
    }

    int count = 0;
    while (count < maxStudents)
    {
        string name;
        if (!(fin >> name))
            break;

        bool ok = true;
        for (int t = 0; t < TEST_COUNT; ++t)
        {
            if (!(fin >> scores[count][t]))
            {
                ok = false;
                break;
            }
        }

        if (!ok)
        {
            cerr << "Warning: incomplete record for \"" << name << "\" - stopping read.\n";
            break;
        }

        names[count] = name;
        ++count;
    }

    fin.close();
    return count;
}

void computeAverages(const int scores[][TEST_COUNT], double averages[], int studentCount)
{
    for (int i = 0; i < studentCount; ++i)
    {
        int sum = 0;
        for (int t = 0; t < TEST_COUNT; ++t)
            sum += scores[i][t];
        averages[i] = static_cast<double>(sum) / TEST_COUNT;
    }
}

char letterGrade(double avg)
{
    if (avg >= 90.0) return 'A';
    if (avg >= 80.0) return 'B';
    if (avg >= 70.0) return 'C';
    if (avg >= 60.0) return 'D';
    return 'F';
}

void printReport(const string names[], const int scores[][TEST_COUNT], const double averages[], int studentCount)
{
    const int nameW = 15;
    const int scoreW = 6;
    const int avgW = 8;

    cout << left << setw(nameW) << "Student";
    for (int t = 1; t <= TEST_COUNT; ++t)
        cout << right << setw(scoreW) << "T" + to_string(t);
    cout << right << setw(avgW) << "Average" << setw(8) << "Grade" << '\n';

    cout << string(nameW + TEST_COUNT * scoreW + avgW + 8, '-') << '\n';

    cout << fixed << setprecision(2);

    for (int i = 0; i < studentCount; ++i)
    {
        cout << left << setw(nameW) << names[i];
        for (int t = 0; t < TEST_COUNT; ++t)
            cout << right << setw(scoreW) << scores[i][t];
        cout << right << setw(avgW) << averages[i] << setw(8) << letterGrade(averages[i]) << '\n';
    }
}

