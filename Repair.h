#ifndef REPAIR_H
#define REPAIR_H

#include <string>
#include <iostream>

class Repair {
private:
    std::string vehiclePlate;
    int* mechanicIds;
    int mechanicCount;
    std::string startDate;
    std::string endDate;
    std::string description;
    double cost;
    std::string status;

public:
    Repair(std::string plate, int mechanicIds[], int mechanicCount,
           std::string startDate, std::string description, double cost)
        : vehiclePlate(plate), mechanicCount(mechanicCount),
          startDate(startDate), description(description),
          cost(cost), status("En Proceso"), endDate("") {
        
        this->mechanicIds = new int[mechanicCount];
        for (int i = 0; i < mechanicCount; i++) {
            this->mechanicIds[i] = mechanicIds[i];
        }
    }
    
    ~Repair() {
        delete[] mechanicIds;
    }
    
    std::string getVehiclePlate() const {
        return vehiclePlate;
    }
    
    int* getMechanicIds() const {
        return mechanicIds;
    }
    
    int getMechanicCount() const {
        return mechanicCount;
    }
    
    std::string getStartDate() const {
        return startDate;
    }
    
    std::string getEndDate() const {
        return endDate;
    }
    
    std::string getDescription() const {
        return description;
    }
    
    double getCost() const {
        return cost;
    }
    
    std::string getStatus() const {
        return status;
    }
    
    void completeRepair(std::string endDate) {
        this->status = "Completada";
        this->endDate = endDate;
    }
    
    void display() const {
        std::cout << "  Placa: " << vehiclePlate << std::endl;
        std::cout << "  Fecha Inicio: " << startDate << std::endl;
        std::cout << "  Fecha Fin: " << (endDate.empty() ? "N/A" : endDate) << std::endl;
        std::cout << "  Descripcion: " << description << std::endl;
        std::cout << "  Costo: $" << cost << std::endl;
        std::cout << "  Estado: " << status << std::endl;
        std::cout << "  Mecanicos (IDs): ";
        for (int i = 0; i < mechanicCount; i++) {
            std::cout << mechanicIds[i];
            if (i < mechanicCount - 1) std::cout << ", ";
        }
        std::cout << std::endl;
    }
};

#endif
