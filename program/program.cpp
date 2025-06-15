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

void Program::add() {
    file.open("program.txt", ios::out | ios::app);

    srand(time(0));
    string name;
    int randomNumber = rand();

    cout << "Enter program name: ";
    getline(cin, name);
    cout << endl;

    file << randomNumber << "," << name << endl;

    cout << "Program record successfully added." << endl << endl;
    cout << setw(15) << left << "Program Name:" << name << endl;
    cout << setw(15) << left << "Program ID:" << randomNumber << endl << endl;

    file.close();
}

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
    while (getline(file, replace)) {
        if (file.tellg() == index) {
            temp << extract.front() << "," << name << endl;
        } else {
            temp << replace << endl;
        }
    }

    file.close();
    temp.close();

    remove("program.txt");
    rename("program_temp.txt", "program.txt");
    remove("program_temp.txt");

    cout << "Program record updated." << endl << endl;
    cout << setw(15) << left << "Program Name:" << name << endl;
    cout << setw(15) << left << "Program ID:" << id << endl << endl;
}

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
    while (getline(file, replace)) {
        if (file.tellg() == index) {
            continue;
        } else {
            temp << replace << endl;
        }
    }

    file.close();
    temp.close();

    remove("program.txt");
    rename("program_temp.txt", "program.txt");

    cout << "Program record successfully deleted." << endl << endl;
}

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


