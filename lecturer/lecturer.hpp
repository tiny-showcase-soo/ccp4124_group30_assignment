#pragma once
#include <fstream>

using namespace std;

class Lecturer {
    fstream file;
    fstream temp;
    fstream externalF;
    public:
        // Lecturer();
        // ~Lecturer();
        void add ();
        void edit ();
        void delete_lecturer ();
        void display ();
};


