#include "subject/subject.hpp"
#include "program/program.hpp"
#include "lecturer/lecturer.hpp"
#include "faculty/faculty.hpp" 
#include "student/student.hpp" // change

#include <iostream>

using namespace std;

int main () {
    Program* program = new Program();
    Subject* subject = new Subject();
    Lecturer* lecturer = new Lecturer(); 
    Faculty* faculty = new Faculty();
    Student* student = new Student();
    // change

    string nameDisplay;
    int main_choice = 0;
    int sub_choice = 0;

    while (main_choice != 6) { // change
        cout << "Please select a choice for configuration: " << endl;
        cout << "1) Program \n2) Subject \n3) Lecturer \n4) Faculty \n5) Student \n6) Exit" << endl << endl; //change
        cin >> main_choice;
        cout << endl;

        if (main_choice == 6) { // change
            break;
        }

        switch (main_choice) {
            case 1:
                nameDisplay = "programs";
                break;
            case 2:
                nameDisplay = "subjects";
                break;
            case 3:
                nameDisplay = "lecturers";
                break;
            case 4:
                nameDisplay = "faculties";
                break;
            case 5:
                nameDisplay = "students";
                break;
            default:
                break;
        } // change

        if (nameDisplay.empty()) {
            cout << "Invalid Input" << endl;
            break;
        }

        cout << "Selection an action for " << nameDisplay << ": " << endl;
        cout << "1) Add \n2) Edit \n3) Delete \n4) Display" << endl << endl;
        cin >> sub_choice;
        cout << endl;
        cin.ignore();

        if (main_choice == 1 && sub_choice == 1) {
            program->add();
        } else if (main_choice == 1 && sub_choice == 2) {
            program->edit();
        } else if (main_choice == 1 && sub_choice == 3) {
            program->delete_program();
        } else if (main_choice == 1 && sub_choice == 4) {
            program->display();
        } else if (main_choice == 2 && sub_choice == 1) {
            subject->add();
        } else if (main_choice == 2 && sub_choice == 2) {
            subject->edit();
        } else if (main_choice == 2 && sub_choice == 3) {
            subject->delete_subject();
        } else if (main_choice == 2 && sub_choice == 4) {
            subject->display();
        } else if (main_choice == 3 && sub_choice == 1) {
            lecturer->add();
        } else if (main_choice == 3 && sub_choice == 2) {
            lecturer->edit();
        } else if (main_choice == 3 && sub_choice == 3) {
            lecturer->delete_lecturer();
        } else if (main_choice == 3 && sub_choice == 4) {
            lecturer->display();
        } else if (main_choice == 4 && sub_choice == 1) {
            faculty->add();
        } else if (main_choice == 4 && sub_choice == 2) {
            faculty->edit();
        } else if (main_choice == 4 && sub_choice == 3) {
            faculty->delete_faculty();
        } else if (main_choice == 4 && sub_choice == 4) {
            faculty->display();
        } else if (main_choice == 5 && sub_choice == 1) {
            student->add();
        } else if (main_choice == 5 && sub_choice == 2) {
            student->edit();
        } else if (main_choice == 5 && sub_choice == 3) {
            student->delete_student();
        } else if (main_choice == 5 && sub_choice == 4) {
            student->display();
        } // change
    }

    cout << "Thank you for using the app" << endl << endl;

    delete program;
    delete subject;

    system("pause");
    return 0;
}




