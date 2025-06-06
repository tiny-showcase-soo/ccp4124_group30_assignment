#pragma once
#include <fstream>

using namespace std;

class Subject {
    fstream file;
    fstream temp;
    public:
        // Subject ();
        // ~Subject ();
        void add ();
        void edit ();
        void delete_subject ();
        void display ();
};

