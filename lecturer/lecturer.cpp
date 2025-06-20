#include "../utils/utils.hpp"
#include "lecturer.hpp"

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

void Lecturer::add() {
    file.open("lecturer.txt", ios::out | ios::app);
    externalF.open("subject.txt", ios::in);

    srand(time(0));
    int randomNumber = rand();
    string subject, extract;
    int choice, counter = 1;
    vector<string> storeSubject;
    queue<string> data;

    cout << "Enter lecturer name: ";
    getline(cin, name); // name is now inherited

    cout << "Select the lecturer's subject area:" << endl;
    while (getline(externalF, extract)) {
        data = splitByComma(extract);
        cout << "  " << counter << ") " << data.back() << endl;
        storeSubject.push_back(data.back());
        counter++;
    }

    if (storeSubject.empty()) {
        cout << "No subjects available to assign." << endl;
        file.close();
        externalF.close();
        return;
    }

    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();
    subject = storeSubject[choice - 1];

    id = randomNumber; // id is now inherited
    file << id << "," << name << "," << subject << endl;
    cout << "Lecturer record successfully added." << endl;

    file.close();
    externalF.close();
}

void Lecturer::edit() {
    file.open("lecturer.txt", ios::in);
    temp.open("temp.txt", ios::out);
    externalF.open("subject.txt", ios::in);

    int id;
    cout << "Enter the Lecturer ID to edit: ";
    cin >> id;
    cin.ignore();

    string extract, name, subject;
    queue<string> data;
    bool found = false;

    while (getline(file, extract)) {
        data = splitByComma(extract);
        int current_id = stoi(data.front());
        data.pop();
        name = data.front();
        data.pop();
        subject = data.front();

        if (current_id == id) {
            int choice1;
            cout << "Select the field to edit:" << endl;
            cout << "  1) Lecturer Name" << endl;
            cout << "  2) Subject Area" << endl;
            cout << "Enter your choice (number): ";
            cin >> choice1;
            cin.ignore();

            if (choice1 == 1) {
                string new_name;
                cout << "Enter the new lecturer name: ";
                getline(cin, new_name);
                temp << id << "," << new_name << "," << subject << endl;
            } else if (choice1 == 2) {
                string extract2;
                queue<string> data2;
                int count = 1, choice2;
                vector<string> storeSubject;
                cout << "Select the new subject area from the list below:" << endl;
                while (getline(externalF, extract2)) {
                    data2 = splitByComma(extract2);
                    cout << "  " << count << ") " << data2.back() << endl;
                    storeSubject.push_back(data2.back());
                    count++;
                }
                cout << "Enter your choice (number): ";
                cin >> choice2;
                cin.ignore();
                string new_subject = storeSubject[choice2 - 1];
                temp << id << "," << name << "," << new_subject << endl;
            } else {
                cout << "Invalid selection. Operation cancelled." << endl;
                temp << id << "," << name << "," << subject << endl;
            }
            found = true;
        } else {
            temp << current_id << "," << name << "," << subject << endl;
        }
    }

    if (found) {
        cout << "Lecturer record updated." << endl;
    } else {
        cout << "Lecturer record not found." << endl;
    }

    file.close();
    temp.close();
    externalF.close();

    remove("lecturer.txt");
    rename("temp.txt", "lecturer.txt");
}

void Lecturer::delete_lecturer() {
    file.open("lecturer.txt", ios::in);
    temp.open("temp.txt", ios::out);

    int id;
    cout << "Enter the Lecturer ID to delete: ";
    cin >> id;
    cin.ignore();

    string extract;
    queue<string> data;
    bool found = false;

    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            found = true;
            continue;
        }
        temp << extract << endl;
    }

    file.close();
    temp.close();

    remove("lecturer.txt");
    rename("temp.txt", "lecturer.txt");

    if (found)
        cout << "Lecturer record successfully deleted." << endl;
    else
        cout << "Lecturer record not found." << endl;
}

void Lecturer::display() {
    file.open("lecturer.txt", ios::in);

    int choice, id;
    cout << "Select display option:" << endl;
    cout << "  1) Display by Lecturer ID" << endl;
    cout << "  2) Display All Lecturers" << endl;
    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();

    string reading;
    queue<string> data;

    switch (choice) {
        case 1: {
            cout << "Enter the Lecturer ID to display: ";
            cin >> id;
            cin.ignore();
            bool found = false;
            while (getline(file, reading)) {
                data = splitByComma(reading);
                if (stoi(data.front()) == id) {
                    cout << setw(14) << left << "Lecturer ID: " << setw(7) << left << data.front(); data.pop();
                    cout << setw(16) << left << "Lecturer Name: " << setw(30) << left << data.front(); data.pop();
                    cout << setw(15) << left << "Subject Area: " << setw(35) << left << data.front() << endl;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Lecturer record not found." << endl;
            }
            break;
        }
        case 2: {
            cout << "All Lecturer Records:" << endl;
            bool hasData = false;
            while (getline(file, reading)) {
                data = splitByComma(reading);
                cout << setw(14) << left << "Lecturer ID: " << setw(7) << left << data.front(); data.pop();
                cout << setw(16) << left << "Lecturer Name: " << setw(30) << left << data.front(); data.pop();
                cout << setw(15) << left << "Subject Area: " << setw(35) << left << data.front() << endl;
                hasData = true;
            }
            if (!hasData) {
                cout << "No lecturer records found." << endl;
            }
            break;
        }
        default:
            cout << "Invalid selection." << endl;
            break;
    }

    file.close();
}
