#include "../include/Frigider.h"
#include <iostream>
#include <string>
Frigider::Frigider(std::string model, std::string marca, int anFabricatie, double pretDeCatalog, bool areCongelator) : Electrocasnic(model, marca, "Frigider", anFabricatie, pretDeCatalog), areCongelator(areCongelator) {}
void Frigider::afisare() const {
    Electrocasnic::afisare();
    std::cout << "Are congelator: " << (areCongelator ? "Da" : "Nu") << std::endl;
}
