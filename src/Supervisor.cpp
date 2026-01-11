#include "../include/Supervisor.h"
#include <iostream>
Supervisor::Supervisor(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras) : Employee(id, nume, prenume, cnp, dataAngajarii, oras) {}
void Supervisor::afisare() const {
    Employee::afisare();
    std::cout << "Functie de Supervizor!"<<std::endl;
    std::cout << "Salariul de luna aceasta: " << calculeazaSalariu() << "\n";
}
double Supervisor::calculeazaSalariu() const {
    return salariuBaza + salariuBaza * 0.2 + getBonusVechime() + (oras == "Bucuresti" ? 0 : 400);
}
