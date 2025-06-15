#include "subject/subject.hpp"
#include "program/program.hpp"
#include "lecturer/lecturer.hpp"
#include "faculty/faculty.hpp"
#include "student/student.hpp"

#include <iostream>

using namespace std;

int main() {
    Program* program = new Program();
    Subject* subject = new Subject();
    Lecturer* lecturer = new Lecturer();
    Faculty* faculty = new Faculty();
    Student* student = new Student();

    string nameDisplay;
    int main_choice = 0;
    int sub_choice = 0;

    while (main_choice != 6) {
        cout << "Please select a configuration option:" << endl;
        cout << "  1) Program" << endl;
        cout << "  2) Subject" << endl;
        cout << "  3) Lecturer" << endl;
        cout << "  4) Faculty" << endl;
        cout << "  5) Student" << endl;
        cout << "  6) Exit" << endl << endl;
        cout << "Enter your choice (number): ";
        cin >> main_choice;
        cout << endl;

        if (main_choice == 6) {
            break;
        }

        switch (main_choice) {
            case 1: nameDisplay = "programs"; break;
            case 2: nameDisplay = "subjects"; break;
            case 3: nameDisplay = "lecturers"; break;
            case 4: nameDisplay = "faculties"; break;
            case 5: nameDisplay = "students"; break;
            default: nameDisplay.clear(); break;
        }

        if (nameDisplay.empty()) {
            cout << "Invalid selection. Please try again." << endl << endl;
            continue;
        }

        cout << "Select an action for " << nameDisplay << ":" << endl;
        cout << "  1) Add" << endl;
        cout << "  2) Edit" << endl;
        cout << "  3) Delete" << endl;
        cout << "  4) Display" << endl << endl;
        cout << "Enter your choice (number): ";
        cin >> sub_choice;
        cout << endl;
        cin.ignore();

        if (main_choice == 1) {
            if (sub_choice == 1) program->add();
            else if (sub_choice == 2) program->edit();
            else if (sub_choice == 3) program->delete_program();
            else if (sub_choice == 4) program->display();
            else cout << "Invalid action. Please try again." << endl << endl;
        } else if (main_choice == 2) {
            if (sub_choice == 1) subject->add();
            else if (sub_choice == 2) subject->edit();
            else if (sub_choice == 3) subject->delete_subject();
            else if (sub_choice == 4) subject->display();
            else cout << "Invalid action. Please try again." << endl << endl;
        } else if (main_choice == 3) {
            if (sub_choice == 1) lecturer->add();
            else if (sub_choice == 2) lecturer->edit();
            else if (sub_choice == 3) lecturer->delete_lecturer();
            else if (sub_choice == 4) lecturer->display();
            else cout << "Invalid action. Please try again." << endl << endl;
        } else if (main_choice == 4) {
            if (sub_choice == 1) faculty->add();
            else if (sub_choice == 2) faculty->edit();
            else if (sub_choice == 3) faculty->delete_faculty();
            else if (sub_choice == 4) faculty->display();
            else cout << "Invalid action. Please try again." << endl << endl;
        } else if (main_choice == 5) {
            if (sub_choice == 1) student->add();
            else if (sub_choice == 2) student->edit();
            else if (sub_choice == 3) student->delete_student();
            else if (sub_choice == 4) student->display();
            else cout << "Invalid action. Please try again." << endl << endl;
        }
    }

    cout << "Thank you for using the application." << endl << endl;

    delete program;
    delete subject;
    delete lecturer;
    delete faculty;
    delete student;

    system("pause");
    return 0;
}




