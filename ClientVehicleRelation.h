#ifndef CLIENTVEHICLERELATION_H
#define CLIENTVEHICLERELATION_H

#include <string>
#include <iostream>

class ClientVehicleRelation {
private:
    int clientId;
    std::string vehiclePlate;

public:
    ClientVehicleRelation(int clientId, std::string plate)
        : clientId(clientId), vehiclePlate(plate) {}
    
    int getClientId() const {
        return clientId;
    }
    
    std::string getVehiclePlate() const {
        return vehiclePlate;
    }
    
    void display() const {
        std::cout << "Cliente ID: " << clientId 
                  << " -> Vehiculo Placa: " << vehiclePlate << std::endl;
    }
};

#endif
