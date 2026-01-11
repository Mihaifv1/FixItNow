#pragma once
#include "Electrocasnic.h"
class Frigider : public Electrocasnic {
protected:
    bool areCongelator;
public:
    Frigider(std::string model, std::string marca, int anFabricatie, double pretDeCatalog, bool areCongelator);
    virtual ~Frigider() = default;
    virtual void afisare() const;
    bool getAreCongelator() const { return areCongelator;}
    void setAreCongelator(bool areCongelator) { this->areCongelator = areCongelator;}
};