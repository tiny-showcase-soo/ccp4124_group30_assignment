#include "../utils/utils.hpp"
#include "faculty.hpp"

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

void Faculty::add() {
    file.open("faculty.txt", ios::out | ios::app);
    externalF.open("lecturer.txt", ios::in);

    srand(time(0));
    int id = rand();
    string name, dean, extract;
    int choice, count = 1;
    queue<string> data;
    vector<string> data2;

    cout << "Enter faculty name: ";
    getline(cin, name);

    cout << "Select the Dean for this faculty:" << endl;
    while (getline(externalF, extract)) {
        data = splitByComma(extract);
        data.pop();
        cout << "  " << count << ") " << data.front() << endl;
        data2.push_back(data.front());
        count++;
    }

    if (data2.empty()) {
        cout << "No lecturers available to assign as Dean." << endl;
        file.close();
        externalF.close();
        return;
    }

    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();

    if (choice < 1 || choice > static_cast<int>(data2.size())) {
        cout << "Invalid selection. Operation cancelled." << endl;
        file.close();
        externalF.close();
        return;
    }

    dean = data2[choice - 1];
    file << id << "," << name << "," << dean << endl;

    file.close();
    externalF.close();

    cout << "Faculty record successfully added." << endl;
}

void Faculty::edit() {
    file.open("faculty.txt", ios::in);
    temp.open("temp.txt", ios::out | ios::app);
    externalF.open("lecturer.txt", ios::in);

    int id, index = -1, choice;
    string name, dean, extract;
    queue<string> data;

    cout << "Enter the Faculty ID to edit: ";
    cin >> id;
    cin.ignore();

    // Find the faculty and remember its position
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            index = file.tellg();
            break;
        }
    }

    if (index == -1) {
        cout << "Faculty record not found." << endl;
        file.close();
        temp.close();
        externalF.close();
        return;
    }

    cout << "Select the field to edit:" << endl;
    cout << "  1) Faculty Name" << endl;
    cout << "  2) Dean" << endl;
    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();

    file.clear();
    file.seekg(0);

    int choice2, counter = 1;
    string change, extract2;
    vector<string> lecturerName;
    queue<string> data2;

    switch (choice) {
        case 1:
            cout << "Enter the new faculty name: ";
            getline(cin, change);
            while (getline(file, extract2)) {
                if (file.tellg() == index) {
                    data2 = splitByComma(extract2);
                    temp << id << "," << change << "," << data2.back() << endl;
                } else {
                    temp << extract2 << endl;
                }
            }
            break;
        case 2:
            cout << "Select the new Dean from the list below:" << endl;
            while (getline(externalF, extract2)) {
                data = splitByComma(extract2);
                data.pop();
                cout << "  " << counter << ") " << data.front() << endl;
                lecturerName.push_back(data.front());
                counter++;
            }
            cout << "Enter your choice (number): ";
            cin >> choice2;
            cin.ignore();

            if (choice2 < 1 || choice2 > static_cast<int>(lecturerName.size())) {
                cout << "Invalid selection. Operation cancelled." << endl;
                break;
            }
            change = lecturerName[choice2 - 1];

            file.clear();
            file.seekg(0);
            while (getline(file, extract2)) {
                if (file.tellg() == index) {
                    data2 = splitByComma(extract2);
                    data2.pop();
                    temp << id << "," << data2.front() << "," << change << endl;
                } else {
                    temp << extract2 << endl;
                }
            }
            break;
        default:
            cout << "Invalid selection. Operation cancelled." << endl;
            break;
    }

    file.close();
    temp.close();
    externalF.close();

    remove("faculty.txt");
    rename("temp.txt", "faculty.txt");

    cout << "Faculty record updated." << endl;
}

void Faculty::delete_faculty() {
    file.open("faculty.txt", ios::in);
    temp.open("temp.txt", ios::out | ios::app);

    int id;
    cout << "Enter the Faculty ID to delete: ";
    cin >> id;
    cin.ignore();

    string extract;
    queue<string> data;
    bool found = false;
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) != id) {
            temp << extract << endl;
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("faculty.txt");
    rename("temp.txt", "faculty.txt");

    if (found)
        cout << "Faculty record successfully deleted." << endl;
    else
        cout << "Faculty record not found." << endl;
}

void Faculty::display() {
    file.open("faculty.txt", ios::in);

    int choice, id;
    cout << "Select display option:" << endl;
    cout << "  1) Display by Faculty ID" << endl;
    cout << "  2) Display All Faculties" << endl;
    cout << "Enter your choice (number): ";
    cin >> choice;
    cin.ignore();

    string extract;
    queue<string> data;

    switch (choice) {
        case 1: {
            cout << "Enter the Faculty ID to display: ";
            cin >> id;
            cin.ignore();

            bool found = false;
            while (getline(file, extract)) {
                data = splitByComma(extract);
                if (stoi(data.front()) == id) {
                    cout << setw(13) << left << "Faculty ID: " << setw(15) << left << data.front(); data.pop();
                    cout << setw(15) << left << "Faculty Name: " << setw(40) << left << data.front(); data.pop();
                    cout << setw(7) << left << "Dean: " << setw(25) << left << data.front() << endl;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Faculty record not found." << endl;
            }
            break;
        }
        case 2: {
            cout << "All Faculty Records:" << endl;
            bool hasData = false;
            while (getline(file, extract)) {
                data = splitByComma(extract);
                cout << setw(13) << left << "Faculty ID: " << setw(15) << left << data.front(); data.pop();
                cout << setw(15) << left << "Faculty Name: " << setw(40) << left << data.front(); data.pop();
                cout << setw(7) << left << "Dean: " << setw(25) << left << data.front() << endl;
                hasData = true;
            }
            if (!hasData) {
                cout << "No faculty records found." << endl;
            }
            break;
        }
        default:
            cout << "Invalid selection." << endl;
            break;
    }

    file.close();
}
