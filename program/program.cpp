#include "program.hpp"

#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <queue>

using namespace std;

Program::Program () {
    file.open("program.txt", ios::in | ios::out | ios::app);
    temp.open("temp.txt", ios::in | ios::out | ios::app);
}

void Program::add () {
    string name;
    cout << "Please enter program name: ";
    getline(cin, name);
    file << srand(time(0)) << "," << name << endl;
}

void Program::edit () {
    uint64_t id;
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

    cout << "Program not found." << endl;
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
        rename("temp.txt", "program.txt");

        file.open("program.txt", ios::in | ios::out | ios::app);
        temp.open("temp.txt", ios::in | ios::out | ios::app);
}

void Program::delete_program () {
    int id;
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

    cout << "Program not found" << endl;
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
        rename("temp.txt", "program.txt");

        file.open("program.txt", ios::in | ios::out | ios::app);
        temp.open("temp.txt", ios::in | ios::out | ios::app);
}

void Program::display () {
    int input;
    cout << "Choose display method: " << endl;
    cout << "1) Display by ID\n2) Display All" << endl;
    cin >> input;

    switch (input) {
        case 1:
            int id;
            cout << "Please enter program ID: ";
            getline(cin, id);

            file.clear();
            file.seekg(0);
            string search;
            queue <string> extract;
            while (getline(file, search)) {
                extract = splitByComma(search);
                if (extract.front() == id) {
                    cout << "Program Found" << endl;
                    cout << setw(15) << left << "Program ID: " << extract.front() << endl;
                    cout << setw(15) << left << "Program Name: " << extract.back() << endl;
                    return;
                }
            }   
            cout << "Program not found." << endl;
            break;

        case 2:
            file.clear();
            file.seekg(0);
            string search;
            queue <string> extract;
            while (getline(file, search)) {
                extract = splitByComma(search);
                cout << setw(15) << left << "Program ID: " << extract.front() << endl;
                cout << setw(15) << left << "Program Name: " << extract.back() << endl;
            }
            break;
        
        default:
            cout << "Unable to extract data" << endl;
            break;
    }
}


