#include "subject/subject.hpp"
#include "program/program.hpp"

#include <iostream>

using namespace std;

int main () {
    Subject* subject;
    Program* program;

    string nameDisplay;
    int main_choice;
    int sub_choice;

    while (choice != 3) { // temporary
        cout << "Please select a choice for configuration: " << endl;
        cout << "1) Program \n2) Subject \n3) Exit" << endl;
        cin >> main_choice;

        switch (main_choice) {
            case 1:
                nameDisplay = "programs";
                break;
            case 2:
                nameDisplay = "subjects";
                break;
            default:
                break;
        }

        

        cout << "Please select an action to take: " <<

    }

    system("pause");
    return 0;
}




