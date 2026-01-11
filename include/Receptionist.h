#pragma once
#include "Employee.h"
#include <list>
#include <string>
class Receptionist : public Employee {
protected:
    std::list<int> comenzi;
public:
    Receptionist(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras);
    ~Receptionist() = default;
    double calculeazaSalariu() const override;
    void adaugaComanda(int comanda);
    void stergeComanda(int comanda);
    void afisare() const override;
    std::string getRol() const override{
        return "Receptionist";
    }
};