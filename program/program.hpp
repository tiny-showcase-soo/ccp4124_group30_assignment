#pragma once
#include <fstream>

using namespace std;

class Program {
    fstream file;
    fstream temp;
    public:
        // Program();
        // ~Program();
        void add ();
        void edit ();
        void delete_program ();
        void display ();
};



