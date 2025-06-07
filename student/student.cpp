#include "../utils/utils.hpp"
#include "student.hpp"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <queue>
#include <string>
#include <ctime>

using namespace std;

void Student::add () {
    file.open("student.txt", ios::out | ios::app);
    externalF1.open("faculty.txt", ios::in);
    externalF2.open("program.txt", ios::in);

    int id;
    string name;
    int age;
    string faculty;
    string program;

    int choice;
    string extract;
    queue <string> data;

    int counter = 1;

    vector <string> extracted1;
    vector <string> extracted2;

    cout << "Please enter student name: ";
    getline(cin, name);
    cout << "Please enter student age: ";
    cin >> age;
    cin.ignore();
    cout << "Please select a faculty: " << endl;
    while (getline(externalF1, extract)) {
        data = splitByComma(extract);
        data.pop();
        cout << counter << ") " << data.front() << endl;
        extracted1.push_back(data.front());
        counter++;
    }
    cin >> choice;
    cin.ignore();
    faculty = extracted1[choice-1];
    cout << "Please select a program: " << endl;
    counter = 1;
    while (getline(externalF2, extract)) {
        data = splitByComma(extract);
        data.pop();
        cout << counter << ") " << data.front() << endl;
        extracted2.push_back(data.front());
        counter++;
    }
    cin >> choice;
    cin.ignore();
    program = extracted2[choice-1];
    
    file << id << "," << name << "," << age << "," << faculty << "," << program << endl;

    file.close();
    externalF1.close();
    externalF2.close();

    cout << "Student added" << endl;
}

void Student::edit () {
    file.open("student.txt", ios::in);
    externalF1.open("faculty.txt", ios::in);
    externalF2.open("program.txt", ios::in);
    temp.open("temp.txt", ios::out);

    int id;
    string name;
    int age;
    string faculty;
    string program;

    int index;
    int choice;
    int counter = 1;
    auto change = 0;
    vector <string> extracted1;
    vector <string> extracted2;
    string extract;
    queue <string> data;

    cout << "Please enter the student ID: ";
    cin >> id;
    cin.ignore();
    
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            index = file.tellg();
            goto found;
        }
    }
    cout << "Student not found" << endl;
    return;

    found:

        cout << "Please select which data to change: " << endl;
        cout << "1) Change student name\n2) Change student age\n3) Change student's faculty\n4) Change student's program" << endl;
        cin >> choice;

        file.seekg(0);
        switch (choice) {
            case 1:
                cout << "Please enter new student name: ";
                cin >> change;
                cin.ignore();
                while (getline(file, extract)) {
                    if (file.tellg() != index) {
                        temp << extract << endl;
                    } else if (file.tellg() == index) {
                        data = splitByComma(extract);
                        data.pop();
                        name = to_string(change);
                        data.pop();
                        age = stoi(data.front());
                        data.pop();
                        faculty = data.front();
                        data.pop();
                        program = data.front();
                        data.pop();

                        temp << id << "," << name << "," << age << "," << faculty << "," << program << endl;
                    }
                }
                break;
            case 2:
                cout << "Please enter new student age: ";
                cin >> change;
                cin.ignore();
                while (getline(file, extract)) {
                    if (file.tellg() != index) {
                        temp << extract << endl;
                    } else if (file.tellg() == index) {
                        data = splitByComma(extract);
                        data.pop();
                        name = data.front();
                        data.pop();
                        age = change;
                        data.pop();
                        faculty = data.front();
                        data.pop();
                        program = data.front();
                        data.pop();

                        temp << id << "," << name << "," << age << "," << faculty << "," << program << endl;
                    }
                }
                break;
            case 3:
                cout << "Please select a new faculty: ";
                while (getline(externalF1, extract)) {
                    data = splitByComma(extract);
                    data.pop();
                    cout << counter << ") " << data.front() << endl;
                    extracted1.push_back(data.front());
                    counter++;
                }
                cin >> change;
                cin.ignore();
                while (getline(file, extract)) {
                    if (file.tellg() != index) {
                        temp << extract << endl;
                    } else if (file.tellg() == index) {
                        data = splitByComma(extract);
                        data.pop();
                        name = data.front();
                        data.pop();
                        age = stoi(data.front());
                        data.pop();
                        faculty = extracted1[choice-1];
                        data.pop();
                        program = data.front();
                        data.pop();

                        temp << id << "," << name << "," << age << "," << faculty << "," << program << endl;
                    }
                }
                break;
            case 4:
                counter = 1;
                cout << "Please select a new program: ";
                while (getline(externalF2, extract)) {
                    data = splitByComma(extract);
                    data.pop();
                    cout << counter << ") " << data.front() << endl;
                    extracted2.push_back(data.front());
                    counter++;
                }
                cin >> change;
                cin.ignore();
                while (getline(file, extract)) {
                    if (file.tellg() != index) {
                        temp << extract << endl;
                    } else if (file.tellg() == index) {
                        data = splitByComma(extract);
                        data.pop();
                        name = data.front();
                        data.pop();
                        age = stoi(data.front());
                        data.pop();
                        faculty = data.front();
                        data.pop();
                        program = extracted2[choice-1];
                        data.pop();

                        temp << id << "," << name << "," << age << "," << faculty << "," << program << endl;
                    }
                }
                break;
            default:
                cout << "Invalid input" << endl;
                file.close();
                externalF1.close();
                externalF2.close();
                temp.close();
                return;
        }

    file.close();
    externalF1.close();
    externalF2.close();
    temp.close();

    cout << "Student edited" << endl;
}

void Student::delete_student () {
    file.open("student.txt", ios::in);
    temp.open("temp.txt", ios::out);

    int id;

    string extract;
    queue <string> data;

    cout << "Please enter the student ID: ";
    cin >> id;
    cin.ignore();

    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            continue;
        }
        temp << extract << endl;
    }

    file.close();
    temp.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    cout << "Student deleted" << endl;
}

void Student::display () {
    file.open("student.txt", ios::in);

    int id, choice;

    string extract;
    queue <string> data;

    cout << "Please select a method to dislay student data: " << endl;
    cout << "1) Display by ID\n2) Display All" << endl;
    cin >> choice;
    cin.ignore();

    switch (choice) {
        case 1:
            cout << "Please enter the student ID: ";
            cin >> id;
            cin.ignore();

            while (getline(file, extract)) {
                data = splitByComma(extract);
                if (stoi(data.front()) == id) {
                    cout << setw(15) << left << "Student ID: " << data.front() << endl;
                    data.pop();
                    cout << setw(15) << left << "Student Name: " << data.front() << endl;
                    data.pop();
                    cout << setw(15) << left << "Student Age: " << data.front() << endl;
                    data.pop();
                    cout << setw(15) << left << "Student Faculty: " << data.front() << endl;
                    data.pop();
                    cout << setw(15) << left << "Student Program: " << data.front() << endl;
                    data.pop();
                    break;
                }
            }
            break;
        case 2:
            while (getline(file, extract)) {
                data = splitByComma(extract);
                cout << setw(15) << left << "Student ID: " << data.front() << endl;
                data.pop();
                cout << setw(15) << left << "Student Name: " << data.front() << endl;
                data.pop();
                cout << setw(15) << left << "Student Age: " << data.front() << endl;
                data.pop();
                cout << setw(15) << left << "Student Faculty: " << data.front() << endl;
                data.pop();
                cout << setw(15) << left << "Student Program: " << data.front() << endl;
                data.pop();
            }
            break;
        default:
            cout << "Invalid input" << endl;
            file.close();
            return;
    }

    file.close();
}



