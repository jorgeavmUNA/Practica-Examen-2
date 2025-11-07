#ifndef ELECTRICVEHICLE_H
#define ELECTRICVEHICLE_H

#include "Vehicle.h"

class ElectricVehicle : public Vehicle {
private:
    double currentChargePercentage;
    double maxAutonomyKm;

public:
    ElectricVehicle(std::string brand, std::string model, int year, std::string plate,
                    double currentCharge, double maxAutonomy)
        : Vehicle(brand, model, year, plate), 
          currentChargePercentage(currentCharge),
          maxAutonomyKm(maxAutonomy) {}
    
    double getCurrentChargePercentage() const {
        return currentChargePercentage;
    }
    
    double getMaxAutonomyKm() const {
        return maxAutonomyKm;
    }
    
    void setCurrentChargePercentage(double charge) {
        currentChargePercentage = charge;
    }
    
    double calculateRemainingAutonomy() const {
        return (currentChargePercentage / 100.0) * maxAutonomyKm;
    }
    
    std::string getVehicleType() const override {
        return "Electrico";
    }
    
    void display() const override {
        std::cout << "Vehiculo Electrico | Placa: " << getPlate()
                  << " | Marca: " << getBrand()
                  << " | Modelo: " << getModel()
                  << " | Año: " << getYear()
                  << " | Carga: " << currentChargePercentage << "%"
                  << " | Autonomia: " << maxAutonomyKm << " km"
                  << " | Autonomia Restante: " << calculateRemainingAutonomy() << " km" << std::endl;
    }
};

#endif
