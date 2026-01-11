#pragma once
#include "Electrocasnic.h"
class MasinaSpalat : public Electrocasnic {
protected:
    double capacitate;
public:
    MasinaSpalat(std::string model, std::string marca, int anFabricatie, double pretDeCatalog, double capacitate);
    virtual ~MasinaSpalat() = default;
    virtual void afisare() const;
    double getCapacitate() const { return capacitate;}
    void setCapacitate(double capacitate) { this->capacitate = capacitate;}
};