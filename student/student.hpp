#pragma once
#include <iostream>
#include <fstream>
#include "../person/person.hpp"

using namespace std;

class Student : public Person {
    fstream file;
    fstream temp;
    fstream externalF1;
    fstream externalF2;
public:
    Student() : Person() {}
    Student(int id, const string& name) : Person(id, name) {}
    void add();
    void edit();
    void delete_student();
    void display();
};