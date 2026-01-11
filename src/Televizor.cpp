#include "../include/Televizor.h"
#include <iostream>
#include <string>
Televizor::Televizor(std::string model, std::string marca, int anFabricatie, double pretDeCatalog, double dimensiune) : Electrocasnic(model, marca, "Televizor", anFabricatie, pretDeCatalog), dimensiune(dimensiune) {}
void Televizor::afisare() const {
    Electrocasnic::afisare();
    std::cout << "Dimensiune: " << dimensiune << " cm" << std::endl;
}