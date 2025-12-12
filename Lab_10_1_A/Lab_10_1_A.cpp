#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

//------------------------------------------
// Speciality enumeration
//------------------------------------------
enum Speciality {
    ComputerScience,
    Mathematics,
    Physics,
    Engineering,
    Biology
};

string specialityToString(Speciality s) {
    switch (s) {
    case ComputerScience: return "CS";
    case Mathematics:     return "Math";
    case Physics:         return "Phys";
    case Engineering:     return "Eng";
    case Biology:         return "Bio";
    default:              return "N/A";
    }
}

//------------------------------------------
// Student structure
//------------------------------------------
struct Student {
    int number;
    string surname;
    int course;
    Speciality spec;
    int phys;
    int math;
    int info;
};

//------------------------------------------
// Input one student
//------------------------------------------
void inputStudent(Student& st, int num)
{
    st.number = num;

    cout << "Surname: ";
    cin >> st.surname;

    cout << "Course (1–4): ";
    cin >> st.course;

    int s;
    cout << "Speciality (0-CS, 1-Math, 2-Phys, 3-Eng, 4-Bio): ";
    cin >> s;
    st.spec = static_cast<Speciality>(s);

    cout << "Physics grade: ";
    cin >> st.phys;

    cout << "Mathematics grade: ";
    cin >> st.math;

    cout << "Informatics grade: ";
    cin >> st.info;

    cout << endl;
}

//------------------------------------------
// Input the array of students
//------------------------------------------
void inputArray(Student* arr, int n)
{
    for (int i = 0; i < n; i++) {
        cout << "=== Student #" << (i + 1) << " ===" << endl;
        inputStudent(arr[i], i + 1);
    }
}

//------------------------------------------
// Table header
//------------------------------------------
void printHeader()
{
    cout << "----------------------------------------------------------------------------\n";
    cout << "                              STUDENT INFORMATION                            \n";
    cout << "----------------------------------------------------------------------------\n";

    cout << left << setw(6) << "No"
        << setw(15) << "Surname"
        << setw(8) << "Course"
        << setw(12) << "Spec."
        << setw(10) << "Physics"
        << setw(12) << "Math"
        << setw(12) << "Info"
        << endl;

    cout << "----------------------------------------------------------------------------\n";
}

//------------------------------------------
// Print one student
//------------------------------------------
void printStudent(const Student& st)
{
    cout << left << setw(6) << st.number
        << setw(15) << st.surname
        << setw(8) << st.course
        << setw(12) << specialityToString(st.spec)
        << setw(10) << st.phys
        << setw(12) << st.math
        << setw(12) << st.info
        << endl;
}

//------------------------------------------
// Print the array
//------------------------------------------
void printArray(const Student* arr, int n)
{
    printHeader();
    for (int i = 0; i < n; i++) {
        printStudent(arr[i]);
    }
}

//------------------------------------------
// Grade averages
//------------------------------------------
double calcAveragePhysics(const Student* arr, int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i].phys;
    return sum / n;
}

double calcAverageMath(const Student* arr, int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i].math;
    return sum / n;
}

double calcAverageInformatics(const Student* arr, int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i].info;
    return sum / n;
}

//------------------------------------------
// Count students with grade 4 or 5 in Physics
//------------------------------------------
int countGoodPhysics(const Student* arr, int n)
{
    int count = 0;
    for (int i = 0; i < n; i++)
        if (arr[i].phys == 4 || arr[i].phys == 5)
            count++;
    return count;
}

//------------------------------------------
// main()
//------------------------------------------
int main()
{
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student* arr = new Student[n];

    inputArray(arr, n);
    printArray(arr, n);

    double avgPhys = calcAveragePhysics(arr, n);
    double avgMath = calcAverageMath(arr, n);
    double avgInfo = calcAverageInformatics(arr, n);
    int goodPhys = countGoodPhysics(arr, n);

    cout << "\nAVERAGE GRADES" << endl;
    cout << "Physics:       " << avgPhys << endl;
    cout << "Mathematics:   " << avgMath << endl;
    cout << "Informatics:   " << avgInfo << endl;

    cout << "\nNumber of students who got 4 or 5 in Physics: "
        << goodPhys << endl;

    delete[] arr;
    return 0;
}