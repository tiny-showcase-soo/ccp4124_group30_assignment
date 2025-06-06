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

// Subject::Subject () {
//     file.open("subject.txt", ios::in | ios::out | ios::app);
//     temp.open("subject_temp.txt", ios::in | ios::out | ios::app);
// }

void Subject::add () {
    file.open("subject.txt", ios::out | ios::app);

    srand(time(0));
    string name;
    int randomNumber = rand();
    cout << "Please enter subject name: ";
    getline(cin, name);
    cout << endl;

    file << randomNumber << "," << name << endl;

    cout << "Subject Added!" << endl << endl;
    cout << setw(15) << left << "Subject Name:" << name << endl;
    cout << setw(15) << left << "Subject ID:" << randomNumber << endl << endl;

    file.close();
}

void Subject::edit () {
    file.open("subject.txt", ios::in);
    temp.open("subject_temp.txt", ios::out | ios::app);

    string id;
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

    cout << "Program not found" << endl << endl;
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
        rename("subject_temp.txt", "subject.txt");
        remove("subject_temp.txt");

        cout << "Details successfully changed!" << endl << endl;
        cout << setw(15) << left << "Subject Name:" << name << endl;
        cout << setw(15) << left << "Subject ID:" << id << endl << endl;
}

void Subject::delete_subject () {
    file.open("subject.txt", ios::in);
    temp.open("subject_temp.txt", ios::out | ios::app);

    string id;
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

    cout << "Subject not found" << endl << endl;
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

        remove("subject.txt");
        rename("subject_temp.txt", "subject.txt");

        cout << "Subject successfully deleted!" << endl << endl;
}

void Subject::display () {
    file.open("subject.txt", ios::in);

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
            cout << "Please enter subject ID: ";
            getline(cin, id);

            while (getline(file, search)) {
                extract = splitByComma(search);
                if (extract.front() == id) {
                    cout << "Subject Found!" << endl << endl;
                    cout << setw(15) << left << "Subject ID: " << extract.front() << endl;
                    cout << setw(15) << left << "Subject Name: " << extract.back() << endl << endl;
                    file.close();
                    return;
                }
            }   
            cout << "Subject not found!" << endl;
            break;

        case 2:
            while (getline(file, search)) {
                extract = splitByComma(search);
                cout << setw(15) << left << "Subject ID: " << extract.front() << endl;
                cout << setw(15) << left << "Subject Name: " << extract.back() << endl << endl;
            }
            break;
        
        default:
            cout << "Unable to extract data!" << endl << endl;
            break;
    }

    file.close();
}


