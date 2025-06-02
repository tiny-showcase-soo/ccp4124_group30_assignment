#pragma once
#include <fstream>

class Student {
    std::fstream file;
    public:
        Student ();
        ~Student ();
        void add ();
        void edit ();
        void delete_student ();
        void display ();
};