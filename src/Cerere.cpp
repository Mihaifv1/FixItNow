#include "../include/Cerere.h"
#include <iostream>
void Cerere::afisare() const {
    std::cout << "Id cerere: " << id << std::endl;
    std::cout << "Electrocasnic: " << electrocasnic->getModel() << std::endl;
}
Cerere::Cerere(int id, Electrocasnic* electrocasnic, DataTimestamp timestamp, int nivelComplexitate, int pret, int status) : id(id), electrocasnic(electrocasnic), timestamp(timestamp), nivelComplexitate(nivelComplexitate), durataRamasa(nivelComplexitate * (2026 - electrocasnic->getAnFabricatie())), pret(pret), status(status) {}
Cerere::Cerere() : id(0), electrocasnic(nullptr), timestamp({0, 0, 0, 0, 0}), nivelComplexitate(0), durataRamasa(0), pret(0), status(0) {}
Cerere::~Cerere(){
    delete electrocasnic;
}
bool Cerere::operator<(const Cerere& c) const {
    if(timestamp.an != c.timestamp.an)
        return timestamp.an < c.timestamp.an;
    if(timestamp.luna != c.timestamp.luna)
        return timestamp.luna < c.timestamp.luna;
    if(timestamp.zi != c.timestamp.zi)
        return timestamp.zi < c.timestamp.zi;
    if(timestamp.ora != c.timestamp.ora)
        return timestamp.ora < c.timestamp.ora;
    return timestamp.min < c.timestamp.min;
}