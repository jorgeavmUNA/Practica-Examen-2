#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <iostream>

class Vehicle {
private:
    std::string brand;
    std::string model;
    int year;
    std::string plate;

protected:
    Vehicle(std::string brand, std::string model, int year, std::string plate)
        : brand(brand), model(model), year(year), plate(plate) {}

public:
    std::string getBrand() const {
        return brand;
    }
    
    std::string getModel() const {
        return model;
    }
    
    int getYear() const {
        return year;
    }
    
    std::string getPlate() const {
        return plate;
    }
    
    virtual void display() const = 0;
    virtual std::string getVehicleType() const = 0;
    
    virtual ~Vehicle() {}
};

#endif
