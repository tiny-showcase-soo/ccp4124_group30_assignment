#pragma once
#include <iostream>
#include <fstream>

using namespace std;

class Student {
    fstream file;
    public:
        Student ();
        ~Student ();
        void add ();
        void edit ();
        void delete_student ();
        void display ();
};