#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Student
{
    int rollNo;
    string name;
    int age;
    string department;
    float marks;
};

vector<Student> students;

void loadRecords()
{
    students.clear();
    ifstream file("students.txt");

    Student s;

    while (file >> s.rollNo
                >> ws && getline(file, s.name)
                && file >> s.age
                >> s.department
                >> s.marks)
    {
        students.push_back(s);
    }

    file.close();
}

void saveRecords()
{
    ofstream file("students.txt");

    for (int i = 0; i < students.size(); i++)
    {
        file << students[i].rollNo << endl;
        file << students[i].name << endl;
        file << students[i].age << endl;
        file << students[i].department << endl;
        file << students[i].marks << endl;
    }

    file.close();
}

int findStudent(int roll)
{
    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].rollNo == roll)
            return i;
    }
    return -1;
}

void addStudent()
{
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    if (findStudent(s.rollNo) != -1)
    {
        cout << "Roll number already exists!\n";
        return;
    }

    cout << "Enter Name: ";
    getline(cin >> ws, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Department: ";
    cin >> s.department;

    cout << "Enter Marks: ";
    cin >> s.marks;

    students.push_back(s);
    saveRecords();

    cout << "\nStudent added successfully!\n";
}

void displayStudents()
{
    if (students.empty())
    {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n------ STUDENT RECORDS ------\n";

    for (int i = 0; i < students.size(); i++)
    {
        cout << "\nRoll Number : " << students[i].rollNo;
        cout << "\nName        : " << students[i].name;
        cout << "\nAge         : " << students[i].age;
        cout << "\nDepartment  : " << students[i].department;
        cout << "\nMarks       : " << students[i].marks;
        cout << "\n-----------------------------\n";
    }
}

void searchStudent()
{
    int roll;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    int index = findStudent(roll);

    if (index == -1)
    {
        cout << "\nStudent not found!\n";
    }
    else
    {
        cout << "\nStudent Found!\n";
        cout << "Roll Number : " << students[index].rollNo << endl;
        cout << "Name        : " << students[index].name << endl;
        cout << "Age         : " << students[index].age << endl;
        cout << "Department  : " << students[index].department << endl;
        cout << "Marks       : " << students[index].marks << endl;
    }
}

void updateStudent()
{
    int roll;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    int index = findStudent(roll);

    if (index == -1)
    {
        cout << "\nStudent not found!\n";
        return;
    }

    cout << "Enter New Name: ";
    getline(cin >> ws, students[index].name);

    cout << "Enter New Age: ";
    cin >> students[index].age;

    cout << "Enter New Department: ";
    cin >> students[index].department;

    cout << "Enter New Marks: ";
    cin >> students[index].marks;

    saveRecords();

    cout << "\nStudent record updated successfully!\n";
}

void deleteStudent()
{
    int roll;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    int index = findStudent(roll);

    if (index == -1)
    {
        cout << "\nStudent not found!\n";
        return;
    }

    students.erase(students.begin() + index);
    saveRecords();

    cout << "\nStudent record deleted successfully!\n";
}

int main()
{
    loadRecords();

    int choice;

    do
    {
        cout << "\n================================";
        cout << "\n   STUDENT RECORD MANAGEMENT";
        cout << "\n================================";
        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\n================================";

        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input!\n";
            continue;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}
