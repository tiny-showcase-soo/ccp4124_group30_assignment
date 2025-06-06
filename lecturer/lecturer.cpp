#include "../utils/utils.hpp"
#include "lecturer.hpp"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <queue>
#include <string>
#include <ctime>

using namespace std;

// Lecturer::Lecturer () {
//     file.open("lecturer.txt", ios::in | ios::out | ios::app);
//     temp.open("lecturer_temp.txt", ios::in | ios::out | ios::app);
// }

void Lecturer::add () {
    // open file
    file.open("lecturer.txt", ios::out | ios::app);

    // randomise
    srand(time(0));

    // init var
    string name;
    string subject;
    int randomNumber = rand();

    // prompt user
    cout << "Please enter lecturer name: ";
    getline(cin, name);

    cout << "Choose the lecturer's domain: " << endl;
    string extract;
    queue <string> data;
    while (getline()) 
    {

    }

}
