#ifndef CLIENT_H
#define CLIENT_H

#include "Person.h"

class Client : public Person {
private:
    double maxCredit;

public:
    Client(std::string name, int id, std::string phone, double maxCredit)
        : Person(name, id, phone, "Cliente"), maxCredit(maxCredit) {}
    
    double getMaxCredit() const {
        return maxCredit;
    }
    
    void display() const override {
        std::cout << "Cliente ID: " << getId() 
                  << " | Nombre: " << getName()
                  << " | Telefono: " << getPhone()
                  << " | Credito Maximo: $" << maxCredit << std::endl;
    }
};

#endif
