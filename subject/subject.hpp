#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace std;

class Subject {
    fstream file;
    fstream temp;
    public:
        Subject ();
        ~Subject ();
        void add ();
        void edit ();
        void delete_subject ();
        void display ();
}

