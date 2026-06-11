#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student
{
public:
    int rollNo;
    string name;
    float marks;

    void addStudent()
    {
        ofstream file("students.txt", ios::app);

        cout << "\nEnter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Marks: ";
        cin >> marks;

        file << rollNo << "|" << name << "|" << marks << endl;

        file.close();

        cout << "\nStudent Added Successfully!\n";
    }

    void displayStudents()
    {
        ifstream file("students.txt");

        string line;

        cout << "\n----- Student Records -----\n";

        while (getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }

    void searchStudent()
    {
        ifstream file("students.txt");

        int searchRoll;
        bool found = false;
        string line;

        cout << "\nEnter Roll Number to Search: ";
        cin >> searchRoll;

        while (getline(file, line))
        {
            int pos1 = line.find("|");
            int roll = stoi(line.substr(0, pos1));

            if (roll == searchRoll)
            {
                cout << "\nStudent Found:\n";
                cout << line << endl;
                found = true;
                break;
            }
        }

        if (!found)
        {
            cout << "\nStudent Not Found!\n";
        }

        file.close();
    }

    void updateStudent()
    {
        ifstream file("students.txt");
        ofstream temp("temp.txt");

        int updateRoll;
        bool found = false;

        cout << "\nEnter Roll Number to Update: ";
        cin >> updateRoll;

        string line;

        while (getline(file, line))
        {
            int pos1 = line.find("|");
            int roll = stoi(line.substr(0, pos1));

            if (roll == updateRoll)
            {
                found = true;

                string newName;
                float newMarks;

                cin.ignore();

                cout << "Enter New Name: ";
                getline(cin, newName);

                cout << "Enter New Marks: ";
                cin >> newMarks;

                temp << updateRoll << "|"
                     << newName << "|"
                     << newMarks << endl;
            }
            else
            {
                temp << line << endl;
            }
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (found)
            cout << "\nRecord Updated Successfully!\n";
        else
            cout << "\nStudent Not Found!\n";
    }

    void deleteStudent()
    {
        ifstream file("students.txt");
        ofstream temp("temp.txt");

        int deleteRoll;
        bool found = false;

        cout << "\nEnter Roll Number to Delete: ";
        cin >> deleteRoll;

        string line;

        while (getline(file, line))
        {
            int pos1 = line.find("|");
            int roll = stoi(line.substr(0, pos1));

            if (roll == deleteRoll)
            {
                found = true;
                continue;
            }

            temp << line << endl;
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (found)
            cout << "\nRecord Deleted Successfully!\n";
        else
            cout << "\nStudent Not Found!\n";
    }
};

int main()
{
    Student s;

    int choice;

    do
    {
        cout << "\n";
        cout << "================================\n";
        cout << " STUDENT MANAGEMENT SYSTEM\n";
        cout << "================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            s.addStudent();
            break;

        case 2:
            s.displayStudents();
            break;

        case 3:
            s.searchStudent();
            break;

        case 4:
            s.updateStudent();
            break;

        case 5:
            s.deleteStudent();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}