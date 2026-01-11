#include"../include/Receptionist.h"
#include <list>
#include <iostream>
#include <string>
Receptionist::Receptionist(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras) : Employee(id, nume, prenume, cnp, dataAngajarii, oras) {
    comenzi = std::list<int>();
}
void Receptionist::adaugaComanda(int comanda) {
    comenzi.push_back(comanda);
}
void Receptionist::stergeComanda(int comanda) {
    comenzi.remove(comanda);
}
void Receptionist::afisare() const {
    Employee::afisare();
    std::cout << "Salariul de luna aceasta: " << calculeazaSalariu() << "\n";
    std::cout << "Comenzi: ";
    for(int comanda : comenzi)
        std::cout << comanda << " ";
    std::cout << "\n";
}
double Receptionist::calculeazaSalariu() const {
       return salariuBaza + getBonusVechime() + (oras == "Bucuresti" ? 0 : 400);
}
