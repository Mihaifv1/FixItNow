#pragma once
#include "Employee.h"
class Supervisor : public Employee {
public:
    Supervisor(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras);
    double calculeazaSalariu() const override;
    virtual ~Supervisor() = default;
    void afisare() const override;
    std::string getRol() const override{
        return "Supervisor";
    }
};