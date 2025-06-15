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

void Subject::add() {
    file.open("subject.txt", ios::out | ios::app);

    srand(time(0));
    string name;
    int randomNumber = rand();
    cout << "Enter subject name: ";
    getline(cin, name);
    cout << endl;

    file << randomNumber << "," << name << endl;

    cout << "Subject record successfully added." << endl << endl;
    cout << setw(15) << left << "Subject Name:" << name << endl;
    cout << setw(15) << left << "Subject ID:" << randomNumber << endl << endl;

    file.close();
}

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

    while (getline(file, search)) {
        extract = splitByComma(search);
        if (extract.front() == id) {
            temp << extract.front() << "," << name << endl;
            found = true;
        } else {
            temp << search << endl;
        }
    }

    file.close();
    temp.close();

    if (found) {
        remove("subject.txt");
        rename("subject_temp.txt", "subject.txt");
        remove("subject_temp.txt");

        cout << "Subject record updated." << endl << endl;
        cout << setw(15) << left << "Subject Name:" << name << endl;
        cout << setw(15) << left << "Subject ID:" << id << endl << endl;
    } else {
        remove("subject_temp.txt");
        cout << "Subject record not found." << endl << endl;
    }
}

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

    while (getline(file, search)) {
        extract = splitByComma(search);
        if (extract.front() == id) {
            found = true;
            continue;
        }
        temp << search << endl;
    }

    file.close();
    temp.close();

    if (found) {
        remove("subject.txt");
        rename("subject_temp.txt", "subject.txt");
        cout << "Subject record successfully deleted." << endl << endl;
    } else {
        remove("subject_temp.txt");
        cout << "Subject record not found." << endl << endl;
    }
}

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


