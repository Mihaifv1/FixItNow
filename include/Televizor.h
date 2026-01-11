#pragma once
#include "Electrocasnic.h"
class Televizor : public Electrocasnic {
protected:
    double dimensiune;
public:
    Televizor(std::string model, std::string marca, int anFabricatie, double pretDeCatalog, double dimensiune);
    virtual ~Televizor() = default;
    virtual void afisare() const;
    double getDimensiune() const { return dimensiune;}
    void setDimensiune(double dimensiune) { this->dimensiune = dimensiune;}
};