#include "../include/MasinaSpalat.h"
#include <iostream>
#include <string>
MasinaSpalat::MasinaSpalat(std::string model, std::string marca, int anFabricatie, double pretDeCatalog, double capacitate) : Electrocasnic(model, marca, "Masina de spalat", anFabricatie, pretDeCatalog), capacitate(capacitate) {}
void MasinaSpalat::afisare() const {
    Electrocasnic::afisare();
    std::cout << "Capacitate: " << capacitate << " kg" << std::endl;
}
