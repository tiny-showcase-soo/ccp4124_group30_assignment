#include "student.hpp"

Student::Student () {
    file.open("student.txt", ios::in | ios::out | ios::app);
}

void Student::add () {
    string name;
    int age;
    cout << "Please enter student name: ";
    getline(cin, name);
    cout << "Please enter student age: ";
    getline(cin, age);
    
}



