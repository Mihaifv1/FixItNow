#include "../include/Employee.h"
#include <stdexcept>
#include <vector>
#include <numeric>
Employee::Employee(int id, std::string nume, std::string prenume, std::string cnp, std::string dataAngajarii, std::string oras) : id(id), nume(nume), prenume(prenume), cnp(cnp), dataAngajarii(dataAngajarii), oras(oras) {
    if(validareCNP(cnp) == 0)
        throw std::invalid_argument("CNP invalid (" + cnp + ")");
    if(nume.length() < 3 || nume.length() > 30)
        throw std::invalid_argument("Nume invalid (" + nume + ")");
    if(prenume.length() < 3 || prenume.length() > 30)
        throw std::invalid_argument("Prenume invalid (" + prenume + ")");
    int anNastere = std::stoi(cnp.substr(1, 2));
    char primaCifra = cnp[0];
    if(primaCifra == '1' || primaCifra == '2') {
        anNastere += 1900;
    } else if(primaCifra == '5' || primaCifra == '6') {
        anNastere += 2000;
    }
    size_t lastDot = dataAngajarii.find_last_of('.');
    int anAngajare = std::stoi(dataAngajarii.substr(lastDot + 1));
    int varsta = anAngajare - anNastere;
    if(varsta < 16) {
        throw std::invalid_argument("Angajatul trebuie sa aiba minim 16 ani la angajare (varsta: " + std::to_string(varsta) + ")");
    }
}
void Employee::afisare() const {
    std::cout << "ID: " << id << "\n";
    std::cout << "Nume: " << nume << "\n";
    std::cout << "Prenume: " << prenume << "\n";
    std::cout << "CNP: " << cnp << "\n";
    std::cout << "Data angajarii: " << dataAngajarii << "\n";
    std::cout << "Oras: " << oras << "\n";
    std::cout << "Salariu baza: " << salariuBaza << "\n";
}
int Employee::validareCNP(const std::string& cnp) {
    if(cnp.length() != 13)
        return 0;
    for(size_t i = 0; i < 13; i++) {
        if(cnp[i] < '0' || cnp[i] > '9')
            return 0;
    }
    const int key[] = {2, 7, 9, 1, 4, 6, 3, 5, 8, 2, 7, 9};
    int sum = 0;
    for(int i = 0; i < 12; i++) {
        sum += (cnp[i] - '0') * key[i];
    }
    int remainder = sum % 11;
    int controlDigit = (remainder == 10) ? 1 : remainder;
    if (controlDigit != (cnp[12] - '0'))
        return 0;
    return 1;   
}