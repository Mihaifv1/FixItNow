#pragma once
#include <string>
class Electrocasnic {
protected:
    std::string model;
    std::string marca;
    std::string tip;
    int anFabricatie;
    double pretDeCatalog;
public:
    Electrocasnic(std::string model, std::string marca, std::string tip, int anFabricatie, double pretDeCatalog);
    virtual ~Electrocasnic() = default;
    virtual void afisare() const;
    int getAnFabricatie() const { return anFabricatie;}
    std::string getMarca() const { return marca;}
    std::string getModel() const { return model;}
    std::string getTip() const { return tip;}
    double getPretDeCatalog() const { return pretDeCatalog;}
    bool operator==(const Electrocasnic& e) const {
       return model == e.model && marca == e.marca && tip == e.tip && anFabricatie == e.anFabricatie;
    }
};