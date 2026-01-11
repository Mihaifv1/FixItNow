#include "../include/Electrocasnic.h"
#include <string>
#include <iostream>
Electrocasnic::Electrocasnic(std::string model, std::string marca, std::string tip, int anFabricatie, double pretDeCatalog) : model(model), marca(marca), tip(tip), anFabricatie(anFabricatie), pretDeCatalog(pretDeCatalog) {}
void Electrocasnic::afisare() const {
    std::cout << "Model: " << model << std::endl;
    std::cout << "Marca: " << marca << std::endl;
    std::cout << "Tip: " << tip << std::endl;
    std::cout << "An fabricatie: " << anFabricatie << std::endl;
    std::cout << "Pret de catalog: " << pretDeCatalog << std::endl;
}