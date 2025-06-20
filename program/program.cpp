#include "../utils/utils.hpp"
#include "program.hpp"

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
    Adds a new programme record to the system.
    - Prompts the user to enter the programme name.
    - Generates a random ID for the programme.
    - Writes the programme ID and name to the "program.txt" file.
    - Confirms successful addition to the user.
*/
void Program::add() {
    file.open("program.txt", ios::out | ios::app);

    srand(time(0));
    string name;
    int randomNumber = rand();

    cout << "Enter program name: ";
    getline(cin, name);
    cout << endl;

    // Write the new programme record to the file in CSV format
    file << randomNumber << "," << name << endl;

    // Display confirmation and details to the user
    cout << "Program record successfully added." << endl << endl;
    cout << setw(15) << left << "Program Name:" << name << endl;
    cout << setw(15) << left << "Program ID:" << randomNumber << endl << endl;

    file.close();
}

/*
    Edits an existing programme record.
    - Prompts the user for the Programme ID to edit.
    - Prompts for the new programme name.
    - Searches for the programme in "program.txt".
    - If found, updates the name and rewrites the file.
    - If not found, notifies the user.
*/
void Program::edit() {
    file.open("program.txt", ios::in);
    temp.open("program_temp.txt", ios::out | ios::app);

    string id, name, found;
    queue<string> extract;
    int index = -1;

    cout << "Enter the Program ID to edit: ";
    getline(cin, id);

    cout << "Enter the new program name: ";
    getline(cin, name);

    file.clear();
    file.seekg(0);

    // Search for the programme record and remember its position
    while (getline(file, found)) {
        extract = splitByComma(found);
        if (extract.front() == id) {
            index = file.tellg();
            break;
        }
    }

    if (index == -1) {
        cout << "Program record not found." << endl << endl;
        file.close();
        temp.close();
        return;
    }

    file.clear();
    file.seekg(0);
    string replace;
    // Rewrite all records, updating the matching one
    while (getline(file, replace)) {
        if (file.tellg() == index) {
            temp << extract.front() << "," << name << endl;
        } else {
            temp << replace << endl;
        }
    }

    file.close();
    temp.close();

    // Replace the original file with the updated temp file
    remove("program.txt");
    rename("program_temp.txt", "program.txt");
    remove("program_temp.txt");

    cout << "Program record updated." << endl << endl;
    cout << setw(15) << left << "Program Name:" << name << endl;
    cout << setw(15) << left << "Program ID:" << id << endl << endl;
}

/*
    Deletes a programme record from the system.
    - Prompts the user for the Programme ID to delete.
    - Searches for the programme in "program.txt".
    - If found, removes the record and rewrites the file.
    - If not found, notifies the user.
*/
void Program::delete_program() {
    file.open("program.txt", ios::in);
    temp.open("program_temp.txt", ios::out | ios::app);

    string id, search;
    queue<string> extract;
    int index = -1;

    cout << "Enter the Program ID to delete: ";
    getline(cin, id);

    file.clear();
    file.seekg(0);

    // Search for the programme record and remember its position
    while (getline(file, search)) {
        extract = splitByComma(search);
        if (extract.front() == id) {
            index = file.tellg();
            break;
        }
    }

    if (index == -1) {
        cout << "Program record not found." << endl << endl;
        file.close();
        temp.close();
        return;
    }

    file.clear();
    file.seekg(0);
    string replace;
    // Rewrite all records except the one to be deleted
    while (getline(file, replace)) {
        if (file.tellg() == index) {
            continue;
        } else {
            temp << replace << endl;
        }
    }

    file.close();
    temp.close();

    // Replace the original file with the updated temp file
    remove("program.txt");
    rename("program_temp.txt", "program.txt");

    cout << "Program record successfully deleted." << endl << endl;
}

/*
    Displays programme records.
    - Allows the user to display a programme by ID or display all programmes.
    - For display by ID: prompts for the ID, searches, and displays details if found.
    - For display all: lists all programme records, or notifies if none exist.
*/
void Program::display() {
    file.open("program.txt", ios::in);

    int input;
    cout << "Select display option:" << endl;
    cout << "  1) Display by Program ID" << endl;
    cout << "  2) Display All Programs" << endl;
    cout << "Enter your choice (number): ";
    cin >> input;
    cin.ignore();

    file.clear();
    file.seekg(0);
    string search, id;
    queue<string> extract;

    switch (input) {
        case 1: {
            // Display a programme by ID
            cout << "Enter the Program ID to display: ";
            getline(cin, id);

            bool found = false;
            while (getline(file, search)) {
                extract = splitByComma(search);
                if (extract.front() == id) {
                    cout << "Program record found." << endl << endl;
                    cout << setw(15) << left << "Program ID: " << extract.front() << endl;
                    cout << setw(15) << left << "Program Name: " << extract.back() << endl << endl;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Program record not found." << endl;
            }
            break;
        }
        case 2: {
            // Display all programme records
            cout << "All Program Records:" << endl;
            bool hasData = false;
            while (getline(file, search)) {
                extract = splitByComma(search);
                cout << setw(15) << left << "Program ID: " << extract.front() << endl;
                cout << setw(15) << left << "Program Name: " << extract.back() << endl << endl;
                hasData = true;
            }
            if (!hasData) {
                cout << "No program records found." << endl;
            }
            break;
        }
        default:
            cout << "Invalid selection." << endl << endl;
            break;
    }

    file.close();
}


