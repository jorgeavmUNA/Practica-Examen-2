#ifndef COMBUSTIONVEHICLE_H
#define COMBUSTIONVEHICLE_H

#include "Vehicle.h"

class CombustionVehicle : public Vehicle {
private:
    double maxTankLiters;
    double currentFuelLiters;

public:
    CombustionVehicle(std::string brand, std::string model, int year, std::string plate,
                      double maxTankLiters, double currentFuelLiters)
        : Vehicle(brand, model, year, plate),
          maxTankLiters(maxTankLiters),
          currentFuelLiters(currentFuelLiters) {}
    
    double getMaxTankLiters() const {
        return maxTankLiters;
    }
    
    double getCurrentFuelLiters() const {
        return currentFuelLiters;
    }
    
    void setCurrentFuelLiters(double liters) {
        currentFuelLiters = liters;
    }
    
    double calculateTankPercentage() const {
        return (currentFuelLiters / maxTankLiters) * 100.0;
    }
    
    std::string getVehicleType() const override {
        return "Combustion";
    }
    
    void display() const override {
        std::cout << "Vehiculo Combustion | Placa: " << getPlate()
                  << " | Marca: " << getBrand()
                  << " | Modelo: " << getModel()
                  << " | Año: " << getYear()
                  << " | Combustible: " << currentFuelLiters << "/" << maxTankLiters << " L"
                  << " (" << calculateTankPercentage() << "%)" << std::endl;
    }
};

#endif
