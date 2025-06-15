#pragma once
#include <fstream>
#include "../person/person.hpp"

using namespace std;

class Lecturer : public Person {
    fstream file;
    fstream temp;
    fstream externalF;
public:
    Lecturer() : Person() {}
    Lecturer(int id, const string& name) : Person(id, name) {}
    void add();
    void edit();
    void delete_lecturer();
    void display();
};


