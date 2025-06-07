#pragma once
#include <fstream>

using namespace std;

class Faculty {
    fstream file;
    fstream temp;
    fstream externalF;
    public:
        // Faculty ();
        // ~Faculty ();
        void add ();
        void edit ();
        void delete_faculty ();
        void display ();
};

