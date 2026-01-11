#pragma once
#include "Electrocasnic.h"
#include "Frigider.h"
#include "Televizor.h"
#include "MasinaSpalat.h"
#include <string>
#include <stdexcept>
class ElectrocasnicFactory {
public:
    static Electrocasnic* createElectrocasnic(const std::string& tip, const std::string& model,
                                             const std::string& marca, int anFabricatie,
                                             double pretCatalog, const std::string& specificatie) {
        if(tip == "Frigider") {
            bool congelator = (std::stoi(specificatie) == 1);
            return new Frigider(model, marca, anFabricatie, pretCatalog, congelator);
        } else if(tip == "Televizor") {
            double diagonala = std::stod(specificatie);
            return new Televizor(model, marca, anFabricatie, pretCatalog, diagonala);
        } else if(tip == "MasinaSpalat") {
            double capacitate = std::stod(specificatie);
            return new MasinaSpalat(model, marca, anFabricatie, pretCatalog, capacitate);
        } else {
            throw std::invalid_argument("Tip electrocasnic invalid: " + tip);
        }
    }
    static Electrocasnic* createElectrocasnic(int tip, const std::string& model,
                                             const std::string& marca, int anFabricatie,
                                             double pretCatalog, double specificatieNum) {
        switch(tip) {
            case 1: 
                return new Frigider(model, marca, anFabricatie, pretCatalog, 
                                   specificatieNum == 1.0);
            case 2: 
                return new Televizor(model, marca, anFabricatie, pretCatalog, specificatieNum);
            case 3: 
                return new MasinaSpalat(model, marca, anFabricatie, pretCatalog, specificatieNum);
            default:
                throw std::invalid_argument("Tip electrocasnic invalid");
        }
    }
};
