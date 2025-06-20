#include "../utils/utils.hpp"
#include "subject.hpp"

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
    Adds a new subject record to the system.
    - Prompts the user to enter the subject name.
    - Generates a random ID for the subject.
    - Writes the subject ID and name to the "subject.txt" file.
    - Confirms successful addition to the user.
*/
void Subject::add() {
    file.open("subject.txt", ios::out | ios::app);

    srand(time(0));
    string name;
    int randomNumber = rand();
    cout << "Enter subject name: ";
    getline(cin, name);
    cout << endl;

    // Write the new subject record to the file in CSV format
    file << randomNumber << "," << name << endl;

    // Display confirmation and details to the user
    cout << "Subject record successfully added." << endl << endl;
    cout << setw(15) << left << "Subject Name:" << name << endl;
    cout << setw(15) << left << "Subject ID:" << randomNumber << endl << endl;

    file.close();
}

/*
    Edits an existing subject record.
    - Prompts the user for the subject ID to edit.
    - Prompts for the new subject name.
    - Searches for the subject in "subject.txt".
    - If found, updates the name and rewrites the file.
    - If not found, notifies the user.
*/
void Subject::edit() {
    file.open("subject.txt", ios::in);
    temp.open("subject_temp.txt", ios::out | ios::app);

    string id, name, search;
    queue<string> extract;
    bool found = false;

    cout << "Enter the Subject ID to edit: ";
    getline(cin, id);

    cout << "Enter the new subject name: ";
    getline(cin, name);

    file.clear();
    file.seekg(0);

    // Read each record and update the matching subject
    while (getline(file, search)) {
        extract = splitByComma(search);
        if (extract.front() == id) {
            // Write the updated record to the temp file
            temp << extract.front() << "," << name << endl;
            found = true;
        } else {
            // Write unchanged records to the temp file
            temp << search << endl;
        }
    }

    file.close();
    temp.close();

    if (found) {
        // Replace the original file with the updated temp file
        remove("subject.txt");
        rename("subject_temp.txt", "subject.txt");
        remove("subject_temp.txt");

        cout << "Subject record updated." << endl << endl;
        cout << setw(15) << left << "Subject Name:" << name << endl;
        cout << setw(15) << left << "Subject ID:" << id << endl << endl;
    } else {
        // Clean up temp file and notify user if not found
        remove("subject_temp.txt");
        cout << "Subject record not found." << endl << endl;
    }
}

/*
    Deletes a subject record from the system.
    - Prompts the user for the subject ID to delete.
    - Searches for the subject in "subject.txt".
    - If found, removes the record and rewrites the file.
    - If not found, notifies the user.
*/
void Subject::delete_subject() {
    file.open("subject.txt", ios::in);
    temp.open("subject_temp.txt", ios::out | ios::app);

    string id, search;
    queue<string> extract;
    bool found = false;

    cout << "Enter the Subject ID to delete: ";
    getline(cin, id);

    file.clear();
    file.seekg(0);

    // Copy all records except the one to be deleted
    while (getline(file, search)) {
        extract = splitByComma(search);
        if (extract.front() == id) {
            found = true;
            continue; // Skip the record to be deleted
        }
        temp << search << endl;
    }

    file.close();
    temp.close();

    if (found) {
        // Replace the original file with the updated temp file
        remove("subject.txt");
        rename("subject_temp.txt", "subject.txt");
        cout << "Subject record successfully deleted." << endl << endl;
    } else {
        // Clean up temp file and notify user if not found
        remove("subject_temp.txt");
        cout << "Subject record not found." << endl << endl;
    }
}

/*
    Displays subject records.
    - Allows the user to display a subject by ID or display all subjects.
    - For display by ID: prompts for the ID, searches, and displays details if found.
    - For display all: lists all subject records, or notifies if none exist.
*/
void Subject::display() {
    file.open("subject.txt", ios::in);

    int input;
    cout << "Select display option:" << endl;
    cout << "  1) Display by Subject ID" << endl;
    cout << "  2) Display All Subjects" << endl;
    cout << "Enter your choice (number): ";
    cin >> input;
    cin.ignore();

    file.clear();
    file.seekg(0);
    string search, id;
    queue<string> extract;

    switch (input) {
        case 1: {
            cout << "Enter the Subject ID to display: ";
            getline(cin, id);

            bool found = false;
            // Search for the subject by ID
            while (getline(file, search)) {
                extract = splitByComma(search);
                if (extract.front() == id) {
                    cout << "Subject record found." << endl << endl;
                    cout << setw(15) << left << "Subject ID: " << extract.front() << endl;
                    cout << setw(15) << left << "Subject Name: " << extract.back() << endl << endl;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Subject record not found." << endl;
            }
            break;
        }
        case 2: {
            cout << "All Subject Records:" << endl;
            bool hasData = false;
            // Display all subject records
            while (getline(file, search)) {
                extract = splitByComma(search);
                cout << setw(15) << left << "Subject ID: " << extract.front() << endl;
                cout << setw(15) << left << "Subject Name: " << extract.back() << endl << endl;
                hasData = true;
            }
            if (!hasData) {
                cout << "No subject records found." << endl;
            }
            break;
        }
        default:
            cout << "Invalid selection." << endl << endl;
            break;
    }

    file.close();
}


