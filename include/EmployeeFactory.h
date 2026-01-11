#pragma once
#include "Employee.h"
#include "Receptionist.h"
#include "Technician.h"
#include "Supervisor.h"
#include <string>
#include <stdexcept>
class EmployeeFactory {
public:
    static Employee* createEmployee(int tip, int id, const std::string& nume, 
                                   const std::string& prenume, const std::string& cnp,
                                   const std::string& dataAngajarii, const std::string& oras) {
        switch(tip) {
            case 1: 
                return new Receptionist(id, nume, prenume, cnp, dataAngajarii, oras);
            case 2: 
                return new Technician(id, nume, prenume, cnp, dataAngajarii, oras);
            case 3: 
                return new Supervisor(id, nume, prenume, cnp, dataAngajarii, oras);
            default:
                throw std::invalid_argument("Tip angajat invalid");
        }
    }
    static Employee* createEmployee(const std::string& tipStr, int id, const std::string& nume,
                                   const std::string& prenume, const std::string& cnp,
                                   const std::string& dataAngajarii, const std::string& oras) {
        if(tipStr == "Receptionist" || tipStr == "1") {
            return new Receptionist(id, nume, prenume, cnp, dataAngajarii, oras);
        } else if(tipStr == "Technician" || tipStr == "2") {
            return new Technician(id, nume, prenume, cnp, dataAngajarii, oras);
        } else if(tipStr == "Supervisor" || tipStr == "3") {
            return new Supervisor(id, nume, prenume, cnp, dataAngajarii, oras);
        } else {
            throw std::invalid_argument("Tip angajat invalid: " + tipStr);
        }
    }
};
