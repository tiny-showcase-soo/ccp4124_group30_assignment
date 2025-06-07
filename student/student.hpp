#pragma once
#include <iostream>
#include <fstream>

using namespace std;

class Student {
    fstream file;
    fstream temp;
    fstream externalF1;
    fstream externalF2;
    public:
        // Student ();
        // ~Student ();
        void add ();
        void edit ();
        void delete_student ();
        void display ();
};