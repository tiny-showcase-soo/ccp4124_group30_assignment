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

/*
    Adds a new lecturer record to the system.
    - Prompts the user to enter the lecturer's name.
    - Displays available subjects for selection.
    - Ensures at least one subject exists before proceeding.
    - Generates a random ID for the lecturer.
    - Writes the lecturer record to "lecturer.txt" in CSV format.
    - Confirms successful addition to the user.
*/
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

    // Display available subjects for selection
    cout << "Select the lecturer's subject area:" << endl;
    while (getline(externalF, extract)) {
        data = splitByComma(extract);
        cout << "  " << counter << ") " << data.back() << endl;
        storeSubject.push_back(data.back());
        counter++;
    }

    // Check if any subjects exist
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

    // Generate a random ID for the lecturer and write the record to file
    id = randomNumber; // id is now inherited
    file << id << "," << name << "," << subject << endl;
    cout << "Lecturer record successfully added." << endl;

    file.close();
    externalF.close();
}

/*
    Edits an existing lecturer record.
    - Prompts the user for the Lecturer ID to edit.
    - Searches for the lecturer in "lecturer.txt".
    - If found, allows editing of name or subject area.
    - Updates the record and rewrites the file.
    - If not found, notifies the user.
*/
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

    // Search for the lecturer record and process editing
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
                // Edit lecturer name
                string new_name;
                cout << "Enter the new lecturer name: ";
                getline(cin, new_name);
                temp << id << "," << new_name << "," << subject << endl;
            } else if (choice1 == 2) {
                // Edit subject area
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
            // Write unchanged records to the temp file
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

    // Replace the original file with the updated temp file
    remove("lecturer.txt");
    rename("temp.txt", "lecturer.txt");
}

/*
    Deletes a lecturer record from the system.
    - Prompts the user for the Lecturer ID to delete.
    - Searches for the lecturer in "lecturer.txt".
    - If found, removes the record and rewrites the file.
    - Confirms successful deletion to the user.
*/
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

    // Copy all records except the one to be deleted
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

    // Replace the original file with the updated temp file
    remove("lecturer.txt");
    rename("temp.txt", "lecturer.txt");

    if (found)
        cout << "Lecturer record successfully deleted." << endl;
    else
        cout << "Lecturer record not found." << endl;
}

/*
    Displays lecturer records.
    - Allows the user to display a lecturer by ID or display all lecturers.
    - For display by ID: prompts for the ID, searches, and displays details if found.
    - For display all: lists all lecturer records, or notifies if none exist.
*/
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
            // Display a lecturer by ID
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
            // Display all lecturer records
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
