#pragma once
#include <string>

class Person {
protected:
    int id;
    std::string name;
public:
    Person() : id(0), name("") {}
    Person(int id, const std::string& name) : id(id), name(name) {}
    virtual ~Person() {}

    // Overloaded constructors
    void setId(int id) { this->id = id; }
    void setName(const std::string& name) { this->name = name; }
    int getId() const { return id; }
    std::string getName() const { return name; }
};