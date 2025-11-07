#ifndef TALLERSYSTEM_H
#define TALLERSYSTEM_H

#include "LinkedList.h"
#include "Person.h"
#include "Client.h"
#include "Mechanic.h"
#include "Vehicle.h"
#include "ElectricVehicle.h"
#include "CombustionVehicle.h"
#include "Repair.h"
#include "ClientVehicleRelation.h"
#include "exceptions.h"

class TallerSystem {
private:
    LinkedList<Person*>* personList;
    LinkedList<Vehicle*>* vehicleList;
    LinkedList<Repair*>* repairList;
    LinkedList<ClientVehicleRelation*>* clientVehicleRelations;

public:
    TallerSystem() {
        personList = new LinkedList<Person*>();
        vehicleList = new LinkedList<Vehicle*>();
        repairList = new LinkedList<Repair*>();
        clientVehicleRelations = new LinkedList<ClientVehicleRelation*>();
    }
    
    ~TallerSystem() {
        for (int i = 0; i < personList->getSize(); i++) {
            delete personList->getAt(i);
        }
        delete personList;
        
        for (int i = 0; i < vehicleList->getSize(); i++) {
            delete vehicleList->getAt(i);
        }
        delete vehicleList;
        
        for (int i = 0; i < repairList->getSize(); i++) {
            delete repairList->getAt(i);
        }
        delete repairList;
        
        for (int i = 0; i < clientVehicleRelations->getSize(); i++) {
            delete clientVehicleRelations->getAt(i);
        }
        delete clientVehicleRelations;
    }
    
    void registerClient(std::string name, int id, std::string phone, double maxCredit) {
        Client* client = new Client(name, id, phone, maxCredit);
        personList->add(client);
        std::cout << "Cliente registrado exitosamente." << std::endl;
    }
    
    void registerMechanic(std::string name, int id, std::string phone, std::string specialty) {
        if (specialty != "Electrico" && specialty != "Combustion") {
            throw TallerException("Especialidad invalida. Debe ser 'Electrico' o 'Combustion'");
        }
        
        Mechanic* mechanic = new Mechanic(name, id, phone, specialty);
        personList->add(mechanic);
        std::cout << "Mecanico registrado exitosamente." << std::endl;
    }
    
    void registerElectricVehicle(std::string brand, std::string model, int year, 
                                 std::string plate, int clientId,
                                 double currentCharge, double maxAutonomy) {
        try {
            findClientById(clientId);
            
            ElectricVehicle* vehicle = new ElectricVehicle(brand, model, year, plate,
                                                          currentCharge, maxAutonomy);
            vehicleList->add(vehicle);
            
            ClientVehicleRelation* relation = new ClientVehicleRelation(clientId, plate);
            clientVehicleRelations->add(relation);
            
            std::cout << "Vehiculo electrico registrado exitosamente." << std::endl;
        } catch (ClientNotFoundException& e) {
            std::cout << "Error: " << e.getMessage() << std::endl;
            throw;
        }
    }
    
    void registerCombustionVehicle(std::string brand, std::string model, int year,
                                   std::string plate, int clientId,
                                   double maxTankLiters, double currentFuelLiters) {
        try {
            findClientById(clientId);
            
            CombustionVehicle* vehicle = new CombustionVehicle(brand, model, year, plate,
                                                               maxTankLiters, currentFuelLiters);
            vehicleList->add(vehicle);
            
            ClientVehicleRelation* relation = new ClientVehicleRelation(clientId, plate);
            clientVehicleRelations->add(relation);
            
            std::cout << "Vehiculo de combustion registrado exitosamente." << std::endl;
        } catch (ClientNotFoundException& e) {
            std::cout << "Error: " << e.getMessage() << std::endl;
            throw;
        }
    }
    
    void createRepair(std::string plate, int mechanicIds[], int mechanicCount,
                     std::string startDate, std::string description, double cost) {
        try {
            Vehicle* vehicle = findVehicleByPlate(plate);
            std::string vehicleType = vehicle->getVehicleType();
            
            for (int i = 0; i < mechanicCount; i++) {
                Mechanic* mechanic = findMechanicById(mechanicIds[i]);
                std::string mechanicSpecialty = mechanic->getSpecialty();
                
                if (mechanicSpecialty != vehicleType) {
                    throw WrongSpecialtyException();
                }
            }
            
            Repair* repair = new Repair(plate, mechanicIds, mechanicCount, 
                                       startDate, description, cost);
            repairList->add(repair);
            
            std::cout << "Reparacion creada exitosamente." << std::endl;
        } catch (VehicleNotFoundException& e) {
            std::cout << "Error: " << e.getMessage() << std::endl;
            throw;
        } catch (MechanicNotFoundException& e) {
            std::cout << "Error: " << e.getMessage() << std::endl;
            throw;
        } catch (WrongSpecialtyException& e) {
            std::cout << "Error: " << e.getMessage() << std::endl;
            throw;
        }
    }
    
    void completeRepair(int repairIndex, std::string endDate) {
        if (repairIndex < 0 || repairIndex >= repairList->getSize()) {
            throw TallerException("Indice de reparacion invalido");
        }
        
        Repair* repair = repairList->getAt(repairIndex);
        repair->completeRepair(endDate);
        
        std::cout << "Reparacion completada exitosamente." << std::endl;
    }
    
    int countClientVehicles(int clientId) {
        int count = 0;
        for (int i = 0; i < clientVehicleRelations->getSize(); i++) {
            ClientVehicleRelation* relation = clientVehicleRelations->getAt(i);
            if (relation->getClientId() == clientId) {
                count++;
            }
        }
        return count;
    }
    
    void listAllClients() {
        std::cout << "\n=== LISTA DE CLIENTES ===" << std::endl;
        if (personList->isEmpty()) {
            std::cout << "No hay personas registradas." << std::endl;
            return;
        }
        
        for (int i = 0; i < personList->getSize(); i++) {
            Person* person = personList->getAt(i);
            if (person->getPersonType() == "Cliente") {
                person->display();
                int vehicleCount = countClientVehicles(person->getId());
                std::cout << "  Cantidad de vehiculos: " << vehicleCount << std::endl;
            }
        }
    }
    
    void listAllMechanics() {
        std::cout << "\n=== LISTA DE MECANICOS ===" << std::endl;
        if (personList->isEmpty()) {
            std::cout << "No hay personas registradas." << std::endl;
            return;
        }
        
        for (int i = 0; i < personList->getSize(); i++) {
            Person* person = personList->getAt(i);
            if (person->getPersonType() == "Mecanico") {
                person->display();
            }
        }
    }
    
    void listAllVehicles() {
        std::cout << "\n=== LISTA DE VEHICULOS ===" << std::endl;
        if (vehicleList->isEmpty()) {
            std::cout << "No hay vehiculos registrados." << std::endl;
            return;
        }
        
        for (int i = 0; i < vehicleList->getSize(); i++) {
            vehicleList->getAt(i)->display();
        }
    }
    
    void listAllRepairs() {
        std::cout << "\n=== LISTA DE REPARACIONES ===" << std::endl;
        if (repairList->isEmpty()) {
            std::cout << "No hay reparaciones registradas." << std::endl;
            return;
        }
        
        for (int i = 0; i < repairList->getSize(); i++) {
            std::cout << "Reparacion #" << (i + 1) << ":" << std::endl;
            repairList->getAt(i)->display();
            std::cout << std::endl;
        }
    }
    
    void listClientVehicleRelations() {
        std::cout << "\n=== RELACIONES CLIENTE-VEHICULO ===" << std::endl;
        if (clientVehicleRelations->isEmpty()) {
            std::cout << "No hay relaciones registradas." << std::endl;
            return;
        }
        
        for (int i = 0; i < clientVehicleRelations->getSize(); i++) {
            clientVehicleRelations->getAt(i)->display();
        }
    }

private:
    Client* findClientById(int id) {
        for (int i = 0; i < personList->getSize(); i++) {
            Person* person = personList->getAt(i);
            if (person->getPersonType() == "Cliente" && person->getId() == id) {
                return dynamic_cast<Client*>(person);
            }
        }
        throw ClientNotFoundException();
    }
    
    Mechanic* findMechanicById(int id) {
        for (int i = 0; i < personList->getSize(); i++) {
            Person* person = personList->getAt(i);
            if (person->getPersonType() == "Mecanico" && person->getId() == id) {
                return dynamic_cast<Mechanic*>(person);
            }
        }
        throw MechanicNotFoundException();
    }
    
    Vehicle* findVehicleByPlate(std::string plate) {
        for (int i = 0; i < vehicleList->getSize(); i++) {
            Vehicle* vehicle = vehicleList->getAt(i);
            if (vehicle->getPlate() == plate) {
                return vehicle;
            }
        }
        throw VehicleNotFoundException();
    }
};

#endif
