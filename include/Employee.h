#pragma once
#include <string>
#include <iostream>
class Employee {
protected:
    const int id;
    std::string nume;
    std::string prenume;
    std::string cnp;
    std::string dataAngajarii;
    std::string oras;
    const double salariuBaza = 4000;
    double getBonusVechime() const{
        return (2026-std::stoi(getAn()))/3 * 5.0 / 100 * salariuBaza;
    }
public:
    Employee(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras);
    virtual ~Employee() = default;
    virtual double calculeazaSalariu() const = 0;
    virtual void afisare() const;
    static int validareCNP(const std::string& cnp);
    std::string getNume()const{
        return nume;
    }
    std::string getPrenume()const{
        return prenume;
    }
    std::string getAn()const{
        return dataAngajarii.substr(dataAngajarii.length() - 4);
    }
    std::string getOras()const{
        return oras;
    }
    void setNume(std::string numeNou){
        if(numeNou.length() > 3 && numeNou.length() < 30)
            nume = numeNou;
    }
    virtual std::string getRol()const = 0;
    int getId()const{
        return id;
    }
    std::string getCnp()const{
        return cnp;
    }
    void setCnp(std::string cnpNou){
        if(validareCNP(cnpNou) == 1)
            cnp = cnpNou;
    }
};