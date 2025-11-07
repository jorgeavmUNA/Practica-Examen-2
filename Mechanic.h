#ifndef MECHANIC_H
#define MECHANIC_H

#include "Person.h"

class Mechanic : public Person {
private:
    std::string specialty;

public:
    Mechanic(std::string name, int id, std::string phone, std::string specialty)
        : Person(name, id, phone, "Mecanico"), specialty(specialty) {}
    
    std::string getSpecialty() const {
        return specialty;
    }
    
    void display() const override {
        std::cout << "Mecanico ID: " << getId() 
                  << " | Nombre: " << getName()
                  << " | Telefono: " << getPhone()
                  << " | Especialidad: " << specialty << std::endl;
    }
};

#endif
