#include <iostream>
#include "TallerSystem.h"

using namespace std;

void showMenu() {
    cout << "\n========================================" << endl;
    cout << "   SISTEMA DE GESTION - TALLER MECANICO" << endl;
    cout << "========================================" << endl;
    cout << "1.  Registrar Cliente" << endl;
    cout << "2.  Registrar Mecanico" << endl;
    cout << "3.  Registrar Vehiculo Electrico" << endl;
    cout << "4.  Registrar Vehiculo de Combustion" << endl;
    cout << "5.  Crear Reparacion" << endl;
    cout << "6.  Completar Reparacion" << endl;
    cout << "7.  Listar Clientes" << endl;
    cout << "8.  Listar Mecanicos" << endl;
    cout << "9.  Listar Vehiculos" << endl;
    cout << "10. Listar Reparaciones" << endl;
    cout << "11. Listar Relaciones Cliente-Vehiculo" << endl;
    cout << "0.  Salir" << endl;
    cout << "========================================" << endl;
    cout << "Seleccione una opcion: ";
}

int main() {
    TallerSystem* system = new TallerSystem();
    int option;
    
    do {
        showMenu();
        cin >> option;
        cin.ignore();
        
        try {
            switch (option) {
                case 1: {
                    string name, phone;
                    int id;
                    double maxCredit;
                    
                    cout << "Nombre: ";
                    getline(cin, name);
                    cout << "ID: ";
                    cin >> id;
                    cin.ignore();
                    cout << "Telefono: ";
                    getline(cin, phone);
                    cout << "Credito maximo: ";
                    cin >> maxCredit;
                    
                    system->registerClient(name, id, phone, maxCredit);
                    break;
                }
                
                case 2: {
                    string name, phone, specialty;
                    int id;
                    
                    cout << "Nombre: ";
                    getline(cin, name);
                    cout << "ID: ";
                    cin >> id;
                    cin.ignore();
                    cout << "Telefono: ";
                    getline(cin, phone);
                    cout << "Especialidad (Electrico/Combustion): ";
                    getline(cin, specialty);
                    
                    system->registerMechanic(name, id, phone, specialty);
                    break;
                }
                
                case 3: {
                    string brand, model, plate;
                    int year, clientId;
                    double currentCharge, maxAutonomy;
                    
                    cout << "Marca: ";
                    getline(cin, brand);
                    cout << "Modelo: ";
                    getline(cin, model);
                    cout << "Año: ";
                    cin >> year;
                    cin.ignore();
                    cout << "Placa: ";
                    getline(cin, plate);
                    cout << "ID del Cliente: ";
                    cin >> clientId;
                    cout << "Carga actual (%): ";
                    cin >> currentCharge;
                    cout << "Autonomia maxima (km): ";
                    cin >> maxAutonomy;
                    
                    system->registerElectricVehicle(brand, model, year, plate, clientId,
                                                   currentCharge, maxAutonomy);
                    break;
                }
                
                case 4: {
                    string brand, model, plate;
                    int year, clientId;
                    double maxTankLiters, currentFuelLiters;
                    
                    cout << "Marca: ";
                    getline(cin, brand);
                    cout << "Modelo: ";
                    getline(cin, model);
                    cout << "Año: ";
                    cin >> year;
                    cin.ignore();
                    cout << "Placa: ";
                    getline(cin, plate);
                    cout << "ID del Cliente: ";
                    cin >> clientId;
                    cout << "Capacidad maxima tanque (litros): ";
                    cin >> maxTankLiters;
                    cout << "Combustible actual (litros): ";
                    cin >> currentFuelLiters;
                    
                    system->registerCombustionVehicle(brand, model, year, plate, clientId,
                                                     maxTankLiters, currentFuelLiters);
                    break;
                }
                
                case 5: {
                    string plate, startDate, description;
                    int mechanicCount;
                    double cost;
                    
                    cout << "Placa del vehiculo: ";
                    getline(cin, plate);
                    cout << "Cantidad de mecanicos: ";
                    cin >> mechanicCount;
                    
                    int* mechanicIds = new int[mechanicCount];
                    for (int i = 0; i < mechanicCount; i++) {
                        cout << "ID del mecanico " << (i + 1) << ": ";
                        cin >> mechanicIds[i];
                    }
                    cin.ignore();
                    
                    cout << "Fecha de inicio (dd/mm/yyyy): ";
                    getline(cin, startDate);
                    cout << "Descripcion: ";
                    getline(cin, description);
                    cout << "Costo: ";
                    cin >> cost;
                    
                    system->createRepair(plate, mechanicIds, mechanicCount, 
                                       startDate, description, cost);
                    
                    delete[] mechanicIds;
                    break;
                }
                
                case 6: {
                    int repairIndex;
                    string endDate;
                    
                    cout << "Numero de reparacion: ";
                    cin >> repairIndex;
                    cin.ignore();
                    cout << "Fecha de finalizacion (dd/mm/yyyy): ";
                    getline(cin, endDate);
                    
                    system->completeRepair(repairIndex - 1, endDate);
                    break;
                }
                
                case 7:
                    system->listAllClients();
                    break;
                    
                case 8:
                    system->listAllMechanics();
                    break;
                    
                case 9:
                    system->listAllVehicles();
                    break;
                    
                case 10:
                    system->listAllRepairs();
                    break;
                    
                case 11:
                    system->listClientVehicleRelations();
                    break;
                    
                case 0:
                    cout << "Saliendo del sistema..." << endl;
                    break;
                    
                default:
                    cout << "Opcion invalida." << endl;
            }
        } catch (TallerException& e) {
            cout << "ERROR: " << e.getMessage() << endl;
        }
        
    } while (option != 0);
    
    delete system;
    return 0;
}
