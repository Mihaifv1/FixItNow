#pragma once
#include "Employee.h"
#include <list>
#include <utility>
class Technician : public Employee {
protected:
    std::list<std::pair<std::string, std::string>> specializari;
    double valoareTotalaReparatii = 0;
    int numarCereriActive = 0;
public:
    Technician(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras);
    double calculeazaSalariu() const override;
    void afisare() const override;
    void adaugaSpecializare(std::string tip, std::string marca);
    void adaugaReparatie(double valoareReparatie);
    bool areCompetente(std::string tip, std::string marca) const;
    std::string getRol() const override{
        return "Technician";
    }
    int getNumarCereriActive() const{
        return numarCereriActive;
    }
    void incrementareNumarCereriActive(){
        numarCereriActive++;
    }
    void decrementareNumarCereriActive(){
        numarCereriActive--;
    }
};
