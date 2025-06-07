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

// Lecturer::Lecturer () {
//     file.open("lecturer.txt", ios::in | ios::out | ios::app);
//     temp.open("lecturer_temp.txt", ios::in | ios::out | ios::app);
// }

void Lecturer::add () {
    // open file
    file.open("lecturer.txt", ios::out | ios::app);
    externalF.open("subject.txt", ios::in);

    // randomise
    srand(time(0));

    // init var
    string name;
    int choice;
    string subject;
    int randomNumber = rand();

    // prompt user
    cout << "Please enter lecturer name: ";
    getline(cin, name);

    cout << "Choose the lecturer's domain: " << endl;
    string extract;
    vector <string> storeSubject;
    queue <string> data;
    int counter = 1;
    while (getline(externalF, extract)) 
    {
        data = splitByComma(extract);
        cout << counter << ") " << data.back() << endl;
        storeSubject.push_back(data.back());
        counter++;
    }
    if (data.empty()) {
        cout << "Sorry, there is no subject available." << endl;
        file.close();
        externalF.close();
        return;
    }
    cin >> choice;
    cin.ignore();

    subject = storeSubject[choice-1];

    file << randomNumber << "," << name << "," << subject << endl;

    cout << "Lecturer added!" << endl;

    file.close();
    externalF.close();
}

void Lecturer::edit () {
    // open file
    file.open("lecturer.txt", ios::in);
    temp.open("temp.txt", ios::out);
    externalF.open("subject.txt", ios::in);

    // init var
    int id;
    string name;
    string subject;

    // prompt user
    cout << "Please enter the lecturer's ID: ";
    cin >> id;
    cin.ignore();

    // search lecturer
    string extract;
    queue <string> data;
    while (getline(file, extract)) {
        data = splitByComma(extract);
        data.pop();
        name = data.front();
        data.pop();
        subject = data.front();
        if (stoi(data.front()) == id) {
            int choice1;
            int choice2;
            string new_name;
            string new_subject;

            cout << "Please select which data to change: " << endl;
            cout << "1) Change lecturer's name" << endl;
            cout << "2) Change lecturer's domain" << endl;
            cin >> choice1;
            cin.ignore();

            string extract2;
            queue <string> data2;
            int count = 1;
            vector <string> storeSubject;
            switch (choice1) {
                case 1:
                    cout << "Please enter new lecturer's name: ";
                    cin >> new_name;
                    cin.ignore();
                    temp << id << "," << new_name << "," << subject << endl;
                    break;
                case 2:
                    cout << "Please enter new lecturer's new domain: " << endl;
                    while (getline(externalF, extract2)) {
                        data2 = splitByComma(extract2);
                        cout << count << ") " << data2.back() << endl;
                        storeSubject.push_back(data2.back());
                        count++;
                    }
                    cin >> choice2;
                    new_subject = storeSubject[choice2-1];
                    temp << id << "," << name << "," << new_subject << endl;
                    break;
                default:
                    cout << "Invalid input." << endl;
                    return;
            }
        } else if (stoi(data.front()) != id) {
            temp << id << "," << name << "," << subject << endl;
        }
    }
    cout << "Lecturer's information edited" << endl;
    file.close();
    temp.close();
    externalF.close();
}

void Lecturer::delete_lecturer () {
    file.open("lecturer.txt", ios::in);
    temp.open("temp.txt", ios::out);
    
    int id;
    int index;

    cout << "Please enter lecturer's ID: ";
    cin >> id;
    cin.ignore();

    string extract;
    queue <string> data;
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            index = file.tellg();
            break;
        }
    }

    file.clear();
    file.seekg(0);
    string extract2;
    while (getline(file, extract2)) {
        if (file.tellg() == index) {
            continue;
        }
        temp << extract2 << endl;
    }

    file.close();
    temp.close();

    remove("lecturer.txt");
    rename("temp.txt", "lecturer.txt");

    cout << "Lecturer deleted" << endl;
}

void Lecturer::display () {
    file.open("lecturer.txt", ios::in);

    int choice;
    int id;

    cout << "Please select method of display: " << endl;
    cout << "1) Display by ID\n2) Display All" << endl;
    cin >> choice;
    cin.ignore();

    string reading;
    queue <string> data;
    switch (choice) {
        case 1:
            cout << "Please enter lecturer's ID: ";
            cin >> id;
            cin.ignore();
            while (getline(file, reading)) {
                data = splitByComma(reading);
            
                if (stoi(data.front()) == id) {
                    cout << "\n" << data.front() << endl;
                    data.pop();
                    cout << data.front() << endl;
                    data.pop();
                    cout << data.front() << endl;
                    break;
                }
            }
            break;
        case 2:
            while (getline(file, reading)) {
                data = splitByComma(reading);
                cout << "\n" << data.front() << endl;
                data.pop();
                cout << data.front() << endl;
                data.pop();
                cout << data.front() << endl;
            }
            break;
    }

    file.close();
}
