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

/*
    Adds a new student record to the system.
    - Prompts the user to enter the student's name and age.
    - Displays available faculties and programmes for selection.
    - Ensures at least one faculty and one programme exist before proceeding.
    - Generates a random ID for the student.
    - Writes the student record to "student.txt" in CSV format.
    - Confirms successful addition to the user.
*/
void Student::add() {
    file.open("student.txt", ios::out | ios::app);
    externalF1.open("faculty.txt", ios::in);
    externalF2.open("program.txt", ios::in);

    int age;
    string faculty;
    string program;

    int choice, counter = 1;
    string extract;
    queue<string> data;
    vector<string> extracted1, extracted2;

    cout << "Enter student name: ";
    getline(cin, name); // name is now inherited
    cout << "Enter student age: ";
    cin >> age;
    cin.ignore();

    // Display available faculties for selection
    cout << "Select a faculty:" << endl;
    while (getline(externalF1, extract)) {
        data = splitByComma(extract);
        data.pop();
        cout << "  " << counter << ") " << data.front() << endl;
        extracted1.push_back(data.front());
        counter++;
    }

    // Check if any faculties exist
    if (extracted1.empty()) {
        cout << "No faculties available to assign. Cannot add student." << endl;
        file.close();
        externalF1.close();
        externalF2.close();
        return;
    }

    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();
    faculty = extracted1[choice - 1];

    // Display available programmes for selection
    cout << "Select a program:" << endl;
    counter = 1;
    while (getline(externalF2, extract)) {
        data = splitByComma(extract);
        data.pop();
        cout << "  " << counter << ") " << data.front() << endl;
        extracted2.push_back(data.front());
        counter++;
    }

    // Check if any programmes exist
    if (extracted2.empty()) {
        cout << "No programs available to assign. Cannot add student." << endl;
        file.close();
        externalF1.close();
        externalF2.close();
        return;
    }

    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();
    program = extracted2[choice - 1];

    // Generate a random ID for the student and write the record to file
    id = rand(); // id is now inherited
    file << id << "," << name << "," << age << "," << faculty << "," << program << endl;

    file.close();
    externalF1.close();
    externalF2.close();

    cout << "Student record successfully added." << endl;
}

/*
    Edits an existing student record.
    - Prompts the user for the Student ID to edit.
    - Searches for the student in "student.txt".
    - If found, allows editing of name, age, faculty, or programme.
    - Updates the record and rewrites the file.
    - If not found, notifies the user.
*/
void Student::edit() {
    file.open("student.txt", ios::in);
    externalF1.open("faculty.txt", ios::in);
    externalF2.open("program.txt", ios::in);
    temp.open("temp.txt", ios::out);

    int id, index = -1, choice, counter = 1;
    string name, faculty, program, extract;
    int age;
    queue<string> data;
    vector<string> extracted1, extracted2;

    cout << "Enter the Student ID to edit: ";
    cin >> id;
    cin.ignore();

    // Search for the student record and remember its position
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            index = file.tellg();
            break;
        }
    }
    if (index == -1) {
        cout << "Student record not found." << endl;
        file.close();
        externalF1.close();
        externalF2.close();
        temp.close();
        return;
    }

    cout << "Select the field to edit:" << endl;
    cout << "  1) Student Name" << endl;
    cout << "  2) Student Age" << endl;
    cout << "  3) Student Faculty" << endl;
    cout << "  4) Student Program" << endl;
    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();

    file.clear();
    file.seekg(0);

    switch (choice) {
        case 1: {
            // Edit student name
            string new_name;
            cout << "Enter the new student name: ";
            getline(cin, new_name);
            while (getline(file, extract)) {
                if (file.tellg() != index) {
                    temp << extract << endl;
                } else {
                    data = splitByComma(extract);
                    data.pop();
                    name = new_name;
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
        }
        case 2: {
            // Edit student age
            int new_age;
            cout << "Enter the new student age: ";
            cin >> new_age;
            cin.ignore();
            while (getline(file, extract)) {
                if (file.tellg() != index) {
                    temp << extract << endl;
                } else {
                    data = splitByComma(extract);
                    data.pop();
                    name = data.front();
                    data.pop();
                    age = new_age;
                    data.pop();
                    faculty = data.front();
                    data.pop();
                    program = data.front();
                    data.pop();
                    temp << id << "," << name << "," << age << "," << faculty << "," << program << endl;
                }
            }
            break;
        }
        case 3: {
            // Edit student faculty
            cout << "Select a new faculty:" << endl;
            counter = 1;
            while (getline(externalF1, extract)) {
                data = splitByComma(extract);
                data.pop();
                cout << "  " << counter << ") " << data.front() << endl;
                extracted1.push_back(data.front());
                counter++;
            }
            int new_faculty_choice;
            cout << "Enter your choice (number): ";
            cin >> new_faculty_choice;
            cin.ignore();
            faculty = extracted1[new_faculty_choice - 1];
            file.clear();
            file.seekg(0);
            while (getline(file, extract)) {
                if (file.tellg() != index) {
                    temp << extract << endl;
                } else {
                    data = splitByComma(extract);
                    data.pop();
                    name = data.front();
                    data.pop();
                    age = stoi(data.front());
                    data.pop();
                    data.pop(); // skip old faculty
                    program = data.front();
                    data.pop();
                    temp << id << "," << name << "," << age << "," << faculty << "," << program << endl;
                }
            }
            break;
        }
        case 4: {
            // Edit student programme
            cout << "Select a new program:" << endl;
            counter = 1;
            while (getline(externalF2, extract)) {
                data = splitByComma(extract);
                data.pop();
                cout << "  " << counter << ") " << data.front() << endl;
                extracted2.push_back(data.front());
                counter++;
            }
            int new_program_choice;
            cout << "Enter your choice (number): ";
            cin >> new_program_choice;
            cin.ignore();
            program = extracted2[new_program_choice - 1];
            file.clear();
            file.seekg(0);
            while (getline(file, extract)) {
                if (file.tellg() != index) {
                    temp << extract << endl;
                } else {
                    data = splitByComma(extract);
                    data.pop();
                    name = data.front();
                    data.pop();
                    age = stoi(data.front());
                    data.pop();
                    faculty = data.front();
                    data.pop();
                    data.pop(); // skip old program
                    temp << id << "," << name << "," << age << "," << faculty << "," << program << endl;
                }
            }
            break;
        }
        default:
            cout << "Invalid selection. Operation cancelled." << endl;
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

    // Replace the original file with the updated temp file
    remove("student.txt");
    rename("temp.txt", "student.txt");

    cout << "Student record updated." << endl;
}

/*
    Deletes a student record from the system.
    - Prompts the user for the Student ID to delete.
    - Searches for the student in "student.txt".
    - If found, removes the record and rewrites the file.
    - Confirms successful deletion to the user.
*/
void Student::delete_student() {
    file.open("student.txt", ios::in);
    temp.open("temp.txt", ios::out);

    int id;
    string extract;
    queue<string> data;

    cout << "Enter the Student ID to delete: ";
    cin >> id;
    cin.ignore();

    // Copy all records except the one to be deleted
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            continue;
        }
        temp << extract << endl;
    }

    file.close();
    temp.close();

    // Replace the original file with the updated temp file
    remove("student.txt");
    rename("temp.txt", "student.txt");

    cout << "Student record successfully deleted." << endl;
}

/*
    Displays student records.
    - Allows the user to display a student by ID or display all students.
    - For display by ID: prompts for the ID, searches, and displays details if found.
    - For display all: lists all student records, or notifies if none exist.
*/
void Student::display() {
    file.open("student.txt", ios::in);

    int id, choice;
    string extract;
    queue<string> data;

    cout << "Select display option:" << endl;
    cout << "  1) Display by Student ID" << endl;
    cout << "  2) Display All Students" << endl;
    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();

    switch (choice) {
        case 1: {
            // Display a student by ID
            cout << "Enter the Student ID to display: ";
            cin >> id;
            cin.ignore();

            bool found = false;
            while (getline(file, extract)) {
                data = splitByComma(extract);
                if (stoi(data.front()) == id) {
                    cout << endl;
                    cout << setw(15) << left << "Student ID: " << data.front() << endl; data.pop();
                    cout << setw(15) << left << "Student Name: " << data.front() << endl; data.pop();
                    cout << setw(15) << left << "Student Age: " << data.front() << endl; data.pop();
                    cout << setw(15) << left << "Student Faculty: " << data.front() << endl; data.pop();
                    cout << setw(15) << left << "Student Program: " << data.front() << endl; data.pop();
                    cout << endl;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Student record not found." << endl;
            }
            break;
        }
        case 2: {
            // Display all student records
            cout << "All Student Records:" << endl;
            bool hasData = false;
            while (getline(file, extract)) {
                data = splitByComma(extract);
                cout << endl;
                cout << setw(15) << left << "Student ID: " << data.front() << endl; data.pop();
                cout << setw(15) << left << "Student Name: " << data.front() << endl; data.pop();
                cout << setw(15) << left << "Student Age: " << data.front() << endl; data.pop();
                cout << setw(15) << left << "Student Faculty: " << data.front() << endl; data.pop();
                cout << setw(15) << left << "Student Program: " << data.front() << endl; data.pop();
                cout << endl;
                hasData = true;
            }
            if (!hasData) {
                cout << "No student records found." << endl;
            }
            break;
        }
        default:
            cout << "Invalid selection." << endl;
            break;
    }

    file.close();
}



