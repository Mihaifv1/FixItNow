#include "../include/Technician.h"
#include <string>
#include <iostream>
Technician::Technician(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras) : Employee(id, nume, prenume, cnp, dataAngajarii, oras) {
    numarCereriActive = 0;
}
double Technician::calculeazaSalariu() const {
    return salariuBaza + getBonusVechime() + (oras == "Bucuresti" ? 0 : 400) + valoareTotalaReparatii * 0.02;
}
void Technician::afisare() const {
    Employee::afisare();
    std::cout << "Salariul de luna aceasta: " << calculeazaSalariu() << "\n";
    std::cout << "Valoare totala reparatii: " << valoareTotalaReparatii << std::endl;
    for(auto const& spec: specializari) {
        std::cout << spec.first << " " << spec.second << ", ";
    }
    std::cout << std::endl;
}
void Technician::adaugaSpecializare(std::string tip, std::string marca) {
    specializari.push_back(std::make_pair(tip, marca));
}
bool Technician::areCompetente(std::string tip, std::string marca) const {
    for(auto const& spec: specializari) {
        if(spec.first == tip && spec.second == marca) {
            return true;
        }
    }
    return false;
}
void Technician::adaugaReparatie(double valoareReparatie) {
    valoareTotalaReparatii += valoareReparatie;
}