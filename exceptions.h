#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <string>

class TallerException {
private:
    std::string message;

public:
    TallerException(std::string msg) : message(msg) {}
    
    std::string getMessage() const {
        return message;
    }
};

class VehicleNotFoundException : public TallerException {
public:
    VehicleNotFoundException() : TallerException("Vehiculo no encontrado") {}
};

class ClientNotFoundException : public TallerException {
public:
    ClientNotFoundException() : TallerException("Cliente no encontrado") {}
};

class MechanicNotFoundException : public TallerException {
public:
    MechanicNotFoundException() : TallerException("Mecanico no encontrado") {}
};

class WrongSpecialtyException : public TallerException {
public:
    WrongSpecialtyException() : TallerException("Especialidad del mecanico no coincide con el tipo de vehiculo") {}
};

class EmptyListException : public TallerException {
public:
    EmptyListException() : TallerException("La lista esta vacia") {}
};

#endif
