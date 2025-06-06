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

// Program::Program () {
//     file.open("program.txt", ios::in | ios::out | ios::app);
//     temp.open("program_temp.txt", ios::in | ios::out | ios::app);
// }

void Program::add () {
    file.open("program.txt", ios::out | ios::app);

    srand(time(0));
    string name;
    int randomNumber = rand();
    cout << "Please enter program name: ";
    getline(cin, name);
    cout << endl;
    file << randomNumber << "," << name << endl;

    cout << "Program Added!" << endl << endl;
    cout << setw(15) << left << "Program Name:" << name << endl;
    cout << setw(15) << left << "Program ID:" << randomNumber << endl << endl;

    file.close();
}

void Program::edit () {
    file.open("program.txt", ios::in);
    temp.open("program_temp.txt", ios::out | ios::app);

    string id;
    string name;

    cout << "Please enter the program ID: ";
    getline(cin, id);

    cout << "Please insert new program name: ";
    getline(cin, name);

    file.clear();
    file.seekg(0);
    string found;
    queue <string> extract;
    int index;
    while (getline(file, found)) {
        extract = splitByComma(found);
        if (extract.front() == id) {
            index = file.tellg();
            goto editGT;
        }
    }

    cout << "Program not found." << endl << endl;
    return;

    editGT:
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

        cout << "Details successfully changed!" << endl << endl;
        cout << setw(15) << left << "Program Name:" << name << endl;
        cout << setw(15) << left << "Program ID:" << id << endl << endl;
}

void Program::delete_program () {
    file.open("program.txt", ios::in);
    temp.open("program_temp.txt", ios::out | ios::app);

    string id;
    cout << "Please enter program ID: ";
    getline(cin, id);

    file.clear();
    file.seekg(0);
    queue <string> extract;
    string search;
    int index;
    while (getline(file, search)) {
        extract = splitByComma(search);
        if (extract.front() == id) {
            index = file.tellg();
            goto deleteGT;
        }
    }

    cout << "Program not found" << endl << endl;
    file.close();
    temp.close();
    return;

    deleteGT:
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

        cout << "Program successfully deleted!" << endl << endl;
}

void Program::display () {
    file.open("program.txt", ios::in);

    int input;
    cout << "Choose display method: " << endl;
    cout << "1) Display by ID\n2) Display All" << endl;
    cin >> input;
    cin.ignore();

    file.clear();
    file.seekg(0);
    string search;
    queue <string> extract;

    string id;
    switch (input) {
        case 1:
            cout << "Please enter program ID: ";
            getline(cin, id);

            while (getline(file, search)) {
                extract = splitByComma(search);
                if (extract.front() == id) {
                    cout << "Program Found!" << endl << endl;
                    cout << setw(15) << left << "Program ID: " << extract.front() << endl;
                    cout << setw(15) << left << "Program Name: " << extract.back() << endl << endl;
                    file.close();
                    return;
                }
            }   
            cout << "Program not found!" << endl;
            break;

        case 2:
            while (getline(file, search)) {
                extract = splitByComma(search);
                cout << setw(15) << left << "Program ID: " << extract.front() << endl;
                cout << setw(15) << left << "Program Name: " << extract.back() << endl << endl;
            }
            break;
        
        default:
            cout << "Unable to extract data!" << endl << endl;
            break;
    }

    file.close();
}


