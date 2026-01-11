#include "../include/Service.h"
#include "../include/Receptionist.h"
#include "../include/Technician.h"
#include "../include/Supervisor.h"
#include "../include/Frigider.h"
#include "../include/Televizor.h"
#include "../include/MasinaSpalat.h"
#include "../include/Cerere.h"
#include "../include/EmployeeFactory.h"
#include "../include/ElectrocasnicFactory.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(' ');
    if (std::string::npos == first) {
        return str;
    }
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}
void afisareMeniuPrincipal(){
    std::cout << "\n=== FixItNow - Service Electrocasnice ===" << std::endl;
    std::cout << "1. Gestiune Angajati" << std::endl;
    std::cout << "2. Gestiune Electrocasnice" << std::endl;
    std::cout << "3. Procesare Cereri" << std::endl;
    std::cout << "4. Vezi activitatea" << std::endl;
    std::cout << "5. Incarcare date test" << std::endl;
    std::cout << "6. Rapoarte" << std::endl;
    std::cout << "0. Iesire" << std::endl;
    std::cout << "Alegeti optiunea: ";
}
void meniuAngajati(Service* service){
    int optiune;
    do {
        std::cout << "\n--- Gestiune Angajati ---" << std::endl;
        std::cout << "1. Adauga angajat" << std::endl;
        std::cout << "2. Cauta angajat (CNP)" << std::endl;
        std::cout << "3. Afiseaza toti angajatii" << std::endl;
        std::cout << "0. Inapoi" << std::endl;
        std::cout << "Optiune: ";
        if(!(std::cin >> optiune)){
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Eroare: Introduceti un numar valid!" << std::endl;
            continue;
        }
        switch(optiune){
            case 1: {
                int tip;
                std::cout << "Tip angajat (1-Receptionist, 2-Technician, 3-Supervisor): ";
                std::cin >> tip;
                int id;
                std::string nume, prenume, cnp, dataAngajarii, oras;
                std::cout << "ID: "; std::cin >> id;
                std::cout << "Nume: "; std::cin >> nume;
                std::cout << "Prenume: "; std::cin >> prenume;
                std::cout << "CNP: "; std::cin >> cnp;
                std::cout << "Data angajarii (DD.MM.YYYY): "; std::cin >> dataAngajarii;
                std::cout << "Oras: "; std::cin >> oras;
                try {
                    Employee* angajat = EmployeeFactory::createEmployee(tip, id, nume, prenume, cnp, dataAngajarii, oras);
                    if(tip == 2){
                        Technician* tech = dynamic_cast<Technician*>(angajat);
                        if(tech){
                            int nrSpec;
                            std::cout << "Numar specializari: "; std::cin >> nrSpec;
                            for(int i = 0; i < nrSpec; i++){
                                std::string tipEl, marca;
                                std::cout << "Tip electrocasnic: "; std::cin >> tipEl;
                                std::cout << "Marca: "; std::cin >> marca;
                                tech->adaugaSpecializare(tipEl, marca);
                            }
                        }
                    }
                    service->adaugareAngajat(angajat);
                    std::cout << "Angajat adaugat cu succes!" << std::endl;
                } catch(const std::exception& e){
                    std::cout << "Eroare: " << e.what() << std::endl;
                }
                break;
            }
            case 2: {
                std::string cnp;
                std::cout << "Introduceti CNP: ";
                std::cin >> cnp;
                service->cautareAngajat(cnp);
                break;
            }
            case 3:
                service->afisareAngajati();
                break;
        }
    } while(optiune != 0);
}
void meniuElectrocasnice(Service* service){
    int optiune;
    do {
        std::cout << "\n--- Gestiune Electrocasnice ---" << std::endl;
        std::cout << "1. Adauga model in catalog" << std::endl;
        std::cout << "2. Afiseaza catalog" << std::endl;
        std::cout << "0. Inapoi" << std::endl;
        std::cout << "Optiune: ";
        if(!(std::cin >> optiune)){
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Eroare: Introduceti un numar valid!" << std::endl;
            continue;
        }
        switch(optiune){
            case 1: {
                try {
                    int tip;
                    std::cout << "Tip (1-Frigider, 2-TV, 3-Masina spalat): ";
                    if(!(std::cin >> tip)){
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        std::cout << "Eroare: Tip invalid!" << std::endl;
                        break;
                    }
                    std::string model, marca;
                    int an;
                    double pret;
                    std::cout << "Model: "; std::cin >> model;
                    std::cout << "Marca: "; std::cin >> marca;
                    std::cout << "An fabricatie: ";
                    if(!(std::cin >> an)){
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        std::cout << "Eroare: An invalid!" << std::endl;
                        break;
                    }
                    std::cout << "Pret catalog: ";
                    if(!(std::cin >> pret)){
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        std::cout << "Eroare: Pret invalid!" << std::endl;
                        break;
                    }
                    double specificatie = 0;
                    if(tip == 1){
                        bool congelator;
                        std::cout << "Are congelator (1-Da, 0-Nu): ";
                        if(!(std::cin >> congelator)){
                            std::cin.clear();
                            std::cin.ignore(10000, '\n');
                            std::cout << "Eroare: Valoare invalida!" << std::endl;
                            break;
                        }
                        specificatie = congelator ? 1.0 : 0.0;
                    } else if(tip == 2){
                        std::cout << "Diagonala (cm): ";
                        if(!(std::cin >> specificatie)){
                            std::cin.clear();
                            std::cin.ignore(10000, '\n');
                            std::cout << "Eroare: Valoare invalida!" << std::endl;
                            break;
                        }
                    } else if(tip == 3){
                        std::cout << "Capacitate (kg): ";
                        if(!(std::cin >> specificatie)){
                            std::cin.clear();
                            std::cin.ignore(10000, '\n');
                            std::cout << "Eroare: Valoare invalida!" << std::endl;
                            break;
                        }
                    }
                    Electrocasnic* aparat = ElectrocasnicFactory::createElectrocasnic(tip, model, marca, an, pret, specificatie);
                    service->adaugareInCatalog(aparat);
                    std::cout << "Adaugat in catalog!" << std::endl;
                } catch(const std::exception& e){
                    std::cout << "Eroare: " << e.what() << std::endl;
                }
                break;
            }
            case 2:
                service->afisareCatalog();
                break;
        }
    } while(optiune != 0);
}
void meniuRapoarte(Service* service){
    int optiune;
    do {
        std::cout << "\n--- Rapoarte ---" << std::endl;
        std::cout << "1. Top 3 angajati cu cel mai mare salariu" << std::endl;
        std::cout << "2. Tehnicianul cu cea mai lunga reparatie" << std::endl;
        std::cout << "3. Cereri in asteptare (grupate)" << std::endl;
        std::cout << "0. Inapoi" << std::endl;
        std::cout << "Optiune: ";
        std::cin >> optiune;
        switch(optiune){
            case 1:
                service->genereazaRaportTop3Salarii();
                break;
            case 2:
                service->genereazaRaportReparatieLunga();
                break;
            case 3:
                service->genereazaRaportCereriAsteptare();
                break;
        }
    } while(optiune != 0);
}
void meniuCereri(Service* service){
    int optiune;
    do {
        std::cout << "\n--- Procesare Cereri ---" << std::endl;
        std::cout << "1. Adauga cerere" << std::endl;
        std::cout << "2. Afiseaza cereri in asteptare" << std::endl;
        std::cout << "3. Afiseaza cereri in lucru" << std::endl;
        std::cout << "4. Afiseaza cereri finalizate" << std::endl;
        std::cout << "5. Asignare cereri" << std::endl;
        std::cout << "0. Inapoi" << std::endl;
        std::cout << "Optiune: ";
        if(!(std::cin >> optiune)){
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Eroare: Introduceti un numar valid!" << std::endl;
            continue;
        }
        switch(optiune){
            case 1: {
                int id, nivelComplexitate;
                std::string tip, marca, model, timestamp;
                int anFabricatie;
                double pretCatalog;
                std::cout << "ID cerere: "; std::cin >> id;
                std::cout << "Tip (Frigider/Televizor/MasinaSpalat): "; std::cin >> tip;
                std::cout << "Marca: "; std::cin >> marca;
                std::cout << "Model: "; std::cin >> model;
                std::cout << "An fabricatie: "; std::cin >> anFabricatie;
                std::cout << "Pret catalog: "; std::cin >> pretCatalog;
                std::cout << "Nivel complexitate (1-5): "; std::cin >> nivelComplexitate;
                DataTimestamp ts;
                std::cout << "An: "; std::cin >> ts.an;
                std::cout << "Luna: "; std::cin >> ts.luna;
                std::cout << "Zi: "; std::cin >> ts.zi;
                std::cout << "Ora: "; std::cin >> ts.ora;
                std::cout << "Minut: "; std::cin >> ts.min;
                try {
                    double specificatie;
                    if(tip == "Frigider") {
                        bool congelator;
                        std::cout << "Are congelator (1-Da, 0-Nu): "; std::cin >> congelator;
                        specificatie = congelator ? 1.0 : 0.0;
                    } else if(tip == "Televizor") {
                        std::cout << "Diagonala (cm): "; std::cin >> specificatie;
                    } else if(tip == "MasinaSpalat") {
                        std::cout << "Capacitate (kg): "; std::cin >> specificatie;
                    } else {
                        std::cout << "Tip invalid!" << std::endl;
                        break;
                    }
                    Electrocasnic* aparat = ElectrocasnicFactory::createElectrocasnic(tip, model, marca, 
                                                                                     anFabricatie, pretCatalog, 
                                                                                     std::to_string((int)specificatie));
                    int vechime = 2026 - anFabricatie;
                    int durata = vechime * nivelComplexitate;
                    double pret = pretCatalog * durata;
                    Cerere* cerere = new Cerere(id, aparat, ts, nivelComplexitate, pret, -1);
                    cerere->setDurataRamasa(durata);
                    service->adaugareCerere(cerere);
                    std::cout << "Cerere adaugata cu succes!" << std::endl;
                } catch(const std::exception& e) {
                    std::cout << "Eroare: " << e.what() << std::endl;
                }
                break;
            }
            case 2:
                service->afisareCereriAsteptare();
                break;
            case 3:
                service->afisareCereriInLucru();
                break;
            case 4:
                service->afisareCereriFinalizate();
                break;
            case 5:
                service->asignareCereri();
                std::cout << "Cereri asignate!" << std::endl;
                break;
        }
    } while(optiune != 0);
}
void incarcareAngajatiCSV(Service* service, const std::string& fisier) {
    std::ifstream file(fisier);
    if (!file.is_open()) {
        std::cout << "Eroare: Nu se poate deschide fisierul " << fisier << std::endl;
        return;
    }
    std::string line;
    int lineNumber = 0;
    int angajatiIncarcati = 0;
    int erori = 0;
    std::getline(file, line);
    lineNumber++;
    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;
        std::vector<std::string> fields = split(line, ',');
        if (fields.size() < 7) {
            std::cout << "Eroare la citire: Linia " << lineNumber << " - numar insuficient de campuri" << std::endl;
            erori++;
            continue;
        }
        try {
            int tip = std::stoi(trim(fields[0]));
            int id = std::stoi(trim(fields[1]));
            std::string nume = trim(fields[2]);
            std::string prenume = trim(fields[3]);
            std::string cnp = trim(fields[4]);
            std::string dataAngajarii = trim(fields[5]);
            std::string oras = trim(fields[6]);
            std::string specializari = fields.size() > 7 ? trim(fields[7]) : "";
            Employee* angajat = EmployeeFactory::createEmployee(tip, id, nume, prenume, cnp, dataAngajarii, oras);
            if (tip == 2) {
                Technician* tech = dynamic_cast<Technician*>(angajat);
                if (tech && !specializari.empty()) {
                    std::vector<std::string> specs = split(specializari, ';');
                    for (const auto& spec : specs) {
                        std::vector<std::string> parts = split(spec, ':');
                        if (parts.size() == 2) {
                            tech->adaugaSpecializare(trim(parts[0]), trim(parts[1]));
                        }
                    }
                }
            }
            service->adaugareAngajat(angajat);
            angajatiIncarcati++;
        } catch (const std::invalid_argument& e) {
            std::cout << "Eroare la citire: Angajat invalid pe linia " << lineNumber 
                      << ", cauza: " << e.what() << std::endl;
            erori++;
        } catch (const std::exception& e) {
            std::cout << "Eroare la citire: Angajat invalid pe linia " << lineNumber 
                      << ", cauza: " << e.what() << std::endl;
            erori++;
        }
    }
    file.close();
    std::cout << "\n=== Rezumat incarcare ===" << std::endl;
    std::cout << "Angajati incarcati cu succes: " << angajatiIncarcati << std::endl;
    std::cout << "Erori: " << erori << std::endl;
}
void incarcareElectrocasniceCSV(Service* service, const std::string& fisier) {
    std::ifstream file(fisier);
    if (!file.is_open()) {
        std::cout << "Eroare: Nu se poate deschide fisierul " << fisier << std::endl;
        return;
    }
    std::string line;
    int lineNumber = 0;
    int aparateIncarcare = 0;
    int erori = 0;
    std::getline(file, line);
    lineNumber++;
    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;
        std::vector<std::string> fields = split(line, ',');
        if (fields.size() < 6) {
            std::cout << "Eroare la citire: Linia " << lineNumber << " - numar insuficient de campuri" << std::endl;
            erori++;
            continue;
        }
        try {
            std::string tip = trim(fields[0]);
            std::string model = trim(fields[1]);
            std::string marca = trim(fields[2]);
            int anFabricatie = std::stoi(trim(fields[3]));
            double pretCatalog = std::stod(trim(fields[4]));
            std::string specificatie = trim(fields[5]);
            Electrocasnic* aparat = ElectrocasnicFactory::createElectrocasnic(tip, model, marca, 
                                                                             anFabricatie, pretCatalog, 
                                                                             specificatie);
            service->adaugareInCatalog(aparat);
            aparateIncarcare++;
        } catch (const std::exception& e) {
            std::cout << "Eroare la citire: Linia " << lineNumber 
                      << ", cauza: " << e.what() << std::endl;
            erori++;
        }
    }
    file.close();
    std::cout << "\n=== Rezumat incarcare ===" << std::endl;
    std::cout << "Electrocasnice incarcare cu succes: " << aparateIncarcare << std::endl;
    std::cout << "Erori: " << erori << std::endl;
}
void incarcareCereriCSV(Service* service, const std::string& fisier) {
    std::ifstream file(fisier);
    if (!file.is_open()) {
        std::cout << "Eroare: Nu se poate deschide fisierul " << fisier << std::endl;
        return;
    }
    std::string line;
    int lineNumber = 0;
    int cereriIncarcare = 0;
    int erori = 0;
    std::getline(file, line);
    lineNumber++;
    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;
        std::vector<std::string> fields = split(line, ',');
        if (fields.size() < 9) {
            std::cout << "Eroare la citire: Linia " << lineNumber << " - numar insuficient de campuri" << std::endl;
            erori++;
            continue;
        }
        try {
            int id = std::stoi(trim(fields[0]));
            std::string tip = trim(fields[1]);
            std::string marca = trim(fields[2]);
            std::string model = trim(fields[3]);
            int anFabricatie = std::stoi(trim(fields[4]));
            double pretCatalog = std::stod(trim(fields[5]));
            std::string specificatie = trim(fields[6]);
            std::string timestamp = trim(fields[7]);
            int nivelComplexitate = std::stoi(trim(fields[8]));
            std::vector<std::string> dateParts = split(timestamp, ' ');
            if (dateParts.size() != 2) {
                std::cout << "Eroare la citire: Cerere cu id " << id 
                          << " nu poate fi procesata - timestamp invalid" << std::endl;
                erori++;
                continue;
            }
            std::vector<std::string> dateFields = split(dateParts[0], '-');
            std::vector<std::string> timeFields = split(dateParts[1], ':');
            if (dateFields.size() != 3 || timeFields.size() != 2) {
                std::cout << "Eroare la citire: Cerere cu id " << id 
                          << " nu poate fi procesata - timestamp invalid" << std::endl;
                erori++;
                continue;
            }
            DataTimestamp ts;
            ts.an = std::stoi(dateFields[0]);
            ts.luna = std::stoi(dateFields[1]);
            ts.zi = std::stoi(dateFields[2]);
            ts.ora = std::stoi(timeFields[0]);
            ts.min = std::stoi(timeFields[1]);
            Electrocasnic* aparat = ElectrocasnicFactory::createElectrocasnic(tip, model, marca,
                                                                             anFabricatie, pretCatalog,
                                                                             specificatie);
            int vechime = 2026 - anFabricatie;
            int durata = vechime * nivelComplexitate;
            double pret = pretCatalog * durata;
            Cerere* cerere = new Cerere(id, aparat, ts, nivelComplexitate, pret, -1);
            cerere->setDurataRamasa(durata);
            cerere->setIdTehnicianAsignat(-1);
            service->adaugareCerere(cerere);
            cereriIncarcare++;
        } catch (const std::runtime_error& e) {
            std::cout << "Eroare: " << e.what() << " (linia " << lineNumber << ")" << std::endl;
            erori++;
        } catch (const std::exception& e) {
            std::cout << "Eroare la citire: Linia " << lineNumber 
                      << ", cauza: " << e.what() << std::endl;
            erori++;
        }
    }
    file.close();
    std::cout << "\n=== Rezumat incarcare ===" << std::endl;
    std::cout << "Cereri incarcare cu succes: " << cereriIncarcare << std::endl;
    std::cout << "Erori: " << erori << std::endl;
}
void meniuIncarcareTest(Service* service){
    int optiune;
    do {
        std::cout << "\n--- Incarcare Date Test ---" << std::endl;
        std::cout << "1. Angajati valizi (angajati_valizi.csv)" << std::endl;
        std::cout << "2. Angajati invalizi (angajati_invalizi.csv)" << std::endl;
        std::cout << "3. Catalog electrocasnice (electrocasnice.csv)" << std::endl;
        std::cout << "4. Cereri valide (cereri_valide.csv)" << std::endl;
        std::cout << "5. Cereri invalide (cereri_invalide.csv)" << std::endl;
        std::cout << "6. Scenarii simulare (scenarii_simulare.csv)" << std::endl;
        std::cout << "0. Inapoi" << std::endl;
        std::cout << "Optiune: ";
        std::cin >> optiune;
        std::string fisier;
        switch(optiune){
            case 1:
                fisier = "tests/angajati_valizi.csv";
                incarcareAngajatiCSV(service, fisier);
                break;
            case 2:
                fisier = "tests/angajati_invalizi.csv";
                incarcareAngajatiCSV(service, fisier);
                break;
            case 3:
                fisier = "tests/electrocasnice.csv";
                incarcareElectrocasniceCSV(service, fisier);
                break;
            case 4:
                fisier = "tests/cereri_valide.csv";
                incarcareCereriCSV(service, fisier);
                break;
            case 5:
                fisier = "tests/cereri_invalide.csv";
                incarcareCereriCSV(service, fisier);
                break;
            case 6:
                fisier = "tests/scenarii_simulare.csv";
                incarcareCereriCSV(service, fisier);
                break;
        }
    } while(optiune != 0);
}
int main(){
    Service* service = Service::getInstance();
    service->startBackgroundWorker();
    int optiune;
    do {
        afisareMeniuPrincipal();
        if(!(std::cin >> optiune)){
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Eroare: Introduceti un numar valid!" << std::endl;
            continue;
        }
        switch(optiune){
            case 1:
                meniuAngajati(service);
                break;
            case 2:
                meniuElectrocasnice(service);
                break;
            case 3:
                meniuCereri(service);
                break;
            case 4:
                service->afisareLog();
                break;
            case 5:
                meniuIncarcareTest(service);
                break;
            case 6:
                meniuRapoarte(service);
                break;
            case 0:
                std::cout << "Se opreste sistemul..." << std::endl;
                service->stopBackgroundWorker();
                std::cout << "La revedere!" << std::endl;
                break;
            default:
                std::cout << "Optiune invalida!" << std::endl;
        }
    } while(optiune != 0);
    return 0;
}