#pragma once
#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <queue>

using namespace std;

class Program {
    fstream file;
    fstream temp;
    public:
        Program();
        ~Program();
        void add ();
        void edit ();
        void delete_program ();
        void display ();
};



