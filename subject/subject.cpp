#include "subject.hpp"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <iomanip>

Subject::Subject () {
    file.open("subject.txt", ios::in | ios::out | ios::app);
    temp.open("temp.txt", ios::in | ios::out | ios::app);
}

void Subject::add () {
    string name;
    cout << "Please enter subject name: ";
    getline(cin, name);

    file << srand(time(0)) << "," << name << endl;
}

void Subject::edit () {
    uint64_t id;
    string name;

    cout << "Please enter the subject ID: ";
    getline(cin, id);

    cout << "Please insert new program name: ";
    getline(cin, name);

    file.clear();
    file.seekg(0);
    string search;
    queue <string> extract;
    int index;
    while (getline(file, search)) {
        extract = splitByComma(search);
        if (extract.front() == id) {
            index = file.tellg();
            goto editGT;
        }
    }

    cout << "Program not found" << endl;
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

        remove("subject.txt");
        rename("temp.txt", "subject.txt");

        file.open("subject.txt", ios::in | ios::out | ios::app);
        temp.open("temp.txt", ios::in | ios::out | ios::app);
}

void Subject::delete_subject () {
    int id;
    cout << "Please enter subject ID: ";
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

    cout << "Subject not found" << endl;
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

        remove("subject.txt");
        rename("temp.txt", "subject.txt");

        file.open("subject.txt", ios::in | ios::out | ios::app);
        temp.open("temp.txt", ios::in | ios::out | ios::app);
}

void Subject::display () {
    int input;
    cout << "Choose display method: " << endl;
    cout << "1) Display by ID\n2) Display All" << endl;
    cin >> input;

    switch (input) {
        case 1:
            int id;
            cout << "Please enter subject ID: ";
            getline(cin, id);

            file.clear();
            file.seekg(0);
            string search;
            queue <string> extract;
            while (getline(file, search)) {
                extract = splitByComma(search);
                if (extract.front() == id) {
                    cout << "Subject Found" << endl;
                    cout << setw(15) << left << "Subject ID: " << extract.front() << endl;
                    cout << setw(15) << left << "Subject Name: " << extract.back() << endl;
                    return;
                }
            }   
            cout << "Subject not found." << endl;
            break;

        case 2:
            file.clear();
            file.seekg(0);
            string search;
            queue <string> extract;
            while (getline(file, search)) {
                extract = splitByComma(search);
                cout << setw(15) << left << "Subject ID: " << extract.front() << endl;
                cout << setw(15) << left << "Subject Name: " << extract.back() << endl;
            }
            break;
        
        default:
            cout << "Unable to extract data" << endl;
            break;
    }
}


