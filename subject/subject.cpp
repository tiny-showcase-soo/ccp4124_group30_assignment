#include "subject.hpp"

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
    
}


