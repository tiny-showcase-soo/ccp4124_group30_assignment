#include "../utils/utils.hpp"
#include "faculty.hpp"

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

void Faculty::add () {
    file.open("faculty.txt", ios::out | ios::app);
    externalF.open("lecturer.txt", ios::in);

    srand(time(0));

    int id = rand();
    string name;
    string dean;
    int choice;

    cout << "Please enter the name of faculty: ";
    getline(cin, name);

    cout << "Please select the Dean of the faculty: " << endl;
    string extract;
    queue <string> data;
    int count = 1;
    vector <string> data2;
    while (getline(externalF, extract)) {
        data = splitByComma(extract);
        data.pop();
        cout << count << ") " << data.front() << endl;
        data2.push_back(data.front());
    }

    if (data2.empty()) {
        cout << "Sorry, there is no lecturer to choose." << endl;
        return;
    }

    cin >> choice;
    cin.ignore();

    if (choice > data2.size()) {
        cout << "Invalid input" << endl;
        return;
    }

    dean = data2[choice-1];

    file << id << "," << name << "," << dean << endl;

    file.close();

    cout << "Faculty Added" << endl;
}

void Faculty::edit () {
    file.open("faculty.txt", ios::in);
    temp.open("temp.txt", ios::out | ios::app);
    externalF.open("lecturer.txt", ios::in);

    int id;
    int index = -1;
    int choice;
    string name;
    string dean;

    cout << "Please enter the faculty ID: ";
    cin >> id;
    cin.ignore();

    string extract;
    queue <string> data;
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) == id) {
            index = file.tellg();
        }
    }
    if (index == -1) {
        cout << "Faculty not found" << endl;
        return;
    }

    cout << "Please select which data to change: " << endl;
    cout << "1) Change name of faculty \n2) Change dean of faculty" << endl;
    cin >> choice;
    cin.ignore();

    file.seekg(0);
    int choice2;
    string change;
    vector <string> lecturerName;
    string extract2;
    queue <string> data2;
    int counter = 1;
    switch (choice) {
        case 1:
            cout << "Please enter the new name of the faculty: ";
            getline(cin, change);
            while (getline(file, extract2)) 
            {
                if (file.tellg() == index) {
                    data2 = splitByComma(extract2);
                    temp << id << "," << change << "," << data2.back() << endl;
                    continue;
                }
                temp << extract2 << endl;
            }
            break;
        case 2:
            cout << "Please enter the new dean of the faculty: " << endl;
            while (getline(externalF, extract2)) {
                data = splitByComma(extract2);
                data.pop();
                cout << counter << ") " << data.front() << endl;
                lecturerName.push_back(data.front());
                counter++;
            }
            cin >> choice;
            cin.ignore();

            change = lecturerName[choice-1];

            while (getline(file, extract2)) {
                if (file.tellg() == index) {
                    data2 = splitByComma(extract2);
                    data2.pop();
                    temp << id << "," << data2.front() << "," << change << endl;
                    continue;
                }
                temp << extract2 << endl;
            }
            break;
        default:
            cout << "Invalid input" << endl;
            return;
    }

    file.close();
    temp.close();
    externalF.close();

    remove("faculty.txt");
    rename("temp.txt", "faculty.txt");

    cout << "Lecturer data edited" << endl;
}

void Faculty::delete_faculty () {
    file.open("faculty.txt", ios::in);
    temp.open("temp.txt", ios::out | ios::app);

    int index, id;

    cout << "Please enter the faculty ID: ";
    cin >> id;
    cin.ignore();

    string extract;
    queue <string> data;
    while (getline(file, extract)) {
        data = splitByComma(extract);
        if (stoi(data.front()) != id) {
            temp << extract << endl;
            // check if there is
        }
    }

    file.close();
    temp.close();

    remove("faculty.txt");
    rename("temp.txt", "faculty.txt");
    
    cout << "Faculty successfully removed" << endl;
}

void Faculty::display () {
    file.open("faculty.txt", ios::in);

    int choice;
    int id;

    cout << "Please select how you want the data to display: " << endl;
    cout << "1) Display by ID \n2) Display All" << endl;
    cin >> choice;
    cin.ignore();

    string extract;
    queue <string> data;
    switch (choice) {
        case 1:
            cout << "Please enter the faculty ID: ";
            cin >> id;
            cin.ignore();

            while (getline(file, extract)) {
                data = splitByComma(extract);
                if (stoi(data.front()) == id) {
                    cout << setw(15) << left << "Faculty ID: " << data.front();
                    data.pop();
                    cout << setw(15) << left << "Faculty Name: " << data.front();
                    data.pop();
                    cout << setw(15) << left << "Faculty's Dean: " << data.front();
                    break;
                }
            }
            break;
        case 2:
            while (getline(file, extract)) {
                data = splitByComma(extract);
                cout << setw(15) << left << "Faculty ID: " << data.front();
                data.pop();
                cout << setw(15) << left << "Faculty Name: " << data.front();
                data.pop();
                cout << setw(15) << left << "Faculty's Dean: " << data.front();
            }
            break;
        default:
            cout << "Invalid Input" << endl;
            return;
    }

    file.close();
}
