#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

class Person {
private:
    std::string name;
    int id;
    std::string phone;
    std::string personType;

protected:
    Person(std::string name, int id, std::string phone, std::string personType)
        : name(name), id(id), phone(phone), personType(personType) {}

public:
    std::string getName() const {
        return name;
    }
    
    int getId() const {
        return id;
    }
    
    std::string getPhone() const {
        return phone;
    }
    
    std::string getPersonType() const {
        return personType;
    }
    
    virtual void display() const = 0;
    
    virtual ~Person() {}
};

#endif
