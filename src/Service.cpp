#include "../include/Service.h"
#include <vector>
#include <utility>
#include <algorithm>
#include "../include/Technician.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <map>
#include <tuple>
#include <iomanip>
#include <chrono>
Service* Service::instance = nullptr;
Service* Service::getInstance(){
    if(instance == nullptr){
        instance = new Service();
    }
    return instance;
}
Service::Service(){
}
Service::~Service(){
    stopBackgroundWorker();
    for(auto i : angajati){
        delete i;
    }
    for(auto i : cereriAsteptare){
        delete i;
    }
    for(auto i : cereriInLucru){
        delete i;
    }
    for(auto i : cereriFinalizate){
        delete i;
    }
}
void Service::adaugareAngajat(Employee* e){
    std::lock_guard<std::mutex> lock(dataMutex);
    angajati.push_back(e);
}
void Service::stergereAngajat(Employee* e){
    auto it = std::find(angajati.begin(), angajati.end(), e);
    if(it != angajati.end()){
        angajati.erase(it);
    }
}
void Service::afisareAngajati() const{
    for(auto i : angajati){
        std::cout << i->getRol() << ": " << i->getNume() << " " << i->getPrenume() << std::endl;
    }
}
void Service::adaugareInCatalog(Electrocasnic* e){
    catalog.push_back(e);
}
bool Service::eInCatalog(Electrocasnic* e){
    for(auto i : catalog){
        if(*i == *e){
            return true;
        }
    }
    return false;
}
void Service::afisareCatalog() const{
    if(catalog.empty()){
        std::cout << "Catalogul este gol!" << std::endl;
        return;
    }
    std::cout << "\n=== Catalog Electrocasnice ===" << std::endl;
    for(auto i : catalog){
        i->afisare();
        std::cout << "---" << std::endl;
    }
    std::cout << "Total: " << catalog.size() << " aparate" << std::endl;
}
void Service::adaugareCerere(Cerere* c){
    if(c->getNivelComplexitate() < 1 || c->getNivelComplexitate() > 5){
        throw std::runtime_error("Nivel complexitate invalid (" + std::to_string(c->getNivelComplexitate()) + "). Trebuie sa fie intre 1 si 5");
    }
    if(!eInCatalog(c->getElectrocasnic())){
        Electrocasnic* e = c->getElectrocasnic();
        throw std::runtime_error("Electrocasnicul nu exista in catalog (Tip: " + e->getTip() + ", Marca: " + e->getMarca() + ", Model: " + e->getModel() + ")");
    }
    std::lock_guard<std::mutex> lock(dataMutex);
    cereriAsteptare.push_back(c);
}
void Service::afisareCereriAsteptare(){
    std::lock_guard<std::mutex> lock(dataMutex);
    if(cereriAsteptare.empty()){
        std::cout << "Nu exista cereri in asteptare!" << std::endl;
        return;
    }
    std::cout << "\n=== Cereri in Asteptare (" << cereriAsteptare.size() << ") ===" << std::endl;
    for(auto cerere : cereriAsteptare){
        std::cout << "ID: " << cerere->getId() 
                  << " | " << cerere->getElectrocasnic()->getTip()
                  << " " << cerere->getElectrocasnic()->getMarca()
                  << " " << cerere->getElectrocasnic()->getModel()
                  << " | Complexitate: " << cerere->getNivelComplexitate()
                  << " | Pret: " << cerere->getPret() << " RON" << std::endl;
    }
}
void Service::afisareCereriInLucru(){
    std::lock_guard<std::mutex> lock(dataMutex);
    if(cereriInLucru.empty()){
        std::cout << "Nu exista cereri in lucru!" << std::endl;
        return;
    }
    std::cout << "\n=== Cereri in Lucru (" << cereriInLucru.size() << ") ===" << std::endl;
    for(auto cerere : cereriInLucru){
        std::string numeTehnic = "Necunoscut";
        int idTehnic = cerere->getIdTehnicianAsignat();
        for(auto angajat : angajati){
            if(angajat->getId() == idTehnic){
                numeTehnic = angajat->getNume() + " " + angajat->getPrenume();
                break;
            }
        }
        std::cout << "ID: " << cerere->getId()
                  << " | " << cerere->getElectrocasnic()->getTip()
                  << " " << cerere->getElectrocasnic()->getMarca()
                  << " " << cerere->getElectrocasnic()->getModel()
                  << " | Tehnic: " << numeTehnic << " (ID " << idTehnic << ")"
                  << " | Timp ramas: " << cerere->getDurataRamasa() << std::endl;
    }
}
void Service::afisareCereriFinalizate(){
    std::lock_guard<std::mutex> lock(dataMutex);
    if(cereriFinalizate.empty()){
        std::cout << "Nu exista cereri finalizate!" << std::endl;
        return;
    }
    std::cout << "\n=== Cereri Finalizate (" << cereriFinalizate.size() << ") ===" << std::endl;
    for(auto cerere : cereriFinalizate){
        std::string numeTehnic = "Necunoscut";
        int idTehnic = cerere->getIdTehnicianAsignat();
        for(auto angajat : angajati){
            if(angajat->getId() == idTehnic){
                numeTehnic = angajat->getNume() + " " + angajat->getPrenume();
                break;
            }
        }
        std::cout << "ID: " << cerere->getId()
                  << " | " << cerere->getElectrocasnic()->getTip()
                  << " " << cerere->getElectrocasnic()->getMarca()
                  << " " << cerere->getElectrocasnic()->getModel()
                  << " | Tehnic: " << numeTehnic
                  << " | Pret: " << cerere->getPret() << " RON" << std::endl;
    }
}
void Service::asignareCereri(){
    if(!verificaServiceFunctional()) {
        return; 
    }
    std::sort(cereriAsteptare.begin(), cereriAsteptare.end(), [](Cerere* c1, Cerere* c2){return *c1 < *c2;});
    auto it = cereriAsteptare.begin();
    while(it != cereriAsteptare.end()){
        Cerere* cerere = *it;
        Technician* bestTech = nullptr;
        int minCereri = 3; 
        for(auto angajat : angajati){
            if(angajat->getRol() == "Technician"){
                Technician* tech = dynamic_cast<Technician*>(angajat);
                if(tech && tech->areCompetente(cerere->getElectrocasnic()->getTip(), cerere->getElectrocasnic()->getMarca())){
                    int active = tech->getNumarCereriActive();
                    if(active < 3 && active < minCereri){
                        minCereri = active;
                        bestTech = tech;
                    }
                }
            }
        }
        if(bestTech){
            cerere->setIdTehnicianAsignat(bestTech->getId());
            cerere->setStatus(0); 
            bestTech->incrementareNumarCereriActive();
            cereriInLucru.push_back(cerere);
            it = cereriAsteptare.erase(it);
        } else {
            it++;
        }
    }
}
void Service::backgroundTick(){
    std::lock_guard<std::mutex> lock(dataMutex);
    int nrTehnicieni = 0;
    int nrReceptionisti = 0;
    int nrSupervizori = 0;
    for(auto angajat : angajati){
        if(angajat->getRol() == "Technician") nrTehnicieni++;
        else if(angajat->getRol() == "Receptionist") nrReceptionisti++;
        else if(angajat->getRol() == "Supervisor") nrSupervizori++;
    }
    if(nrTehnicieni < 3 || nrReceptionisti < 1 || nrSupervizori < 1) {
        return; 
    }
    currentTime++;
    int timp = currentTime.load();
    std::string logEntry = "[Timp " + std::to_string(timp) + "]";
    activityLog.push_back(logEntry);
    auto it = cereriInLucru.begin();
    while(it != cereriInLucru.end()){
        Cerere* cerere = *it;
        int durataRamasa = cerere->getDurataRamasa() - 1;
        cerere->setDurataRamasa(durataRamasa);
        std::string numeTehnic = "";
        int idTehnician = cerere->getIdTehnicianAsignat();
        for(auto angajat : angajati){
            if(angajat->getId() == idTehnician){
                numeTehnic = angajat->getNume() + " " + angajat->getPrenume();
                break;
            }
        }
        if(durataRamasa <= 0){
            logEntry = "  Tehnician " + numeTehnic + " (ID " + std::to_string(idTehnician) + 
                       ") finalizeaza cererea " + std::to_string(cerere->getId());
            activityLog.push_back(logEntry);
            cerere->setStatus(1);
            for(auto angajat : angajati){
                if(angajat->getId() == idTehnician){
                    Technician* tech = dynamic_cast<Technician*>(angajat);
                    if(tech){
                        tech->decrementareNumarCereriActive();
                        tech->adaugaReparatie(cerere->getPret());
                        break;
                    }
                }
            }
            cereriFinalizate.push_back(cerere);
            it = cereriInLucru.erase(it);
        }
        else{
            logEntry = "  Tehnician " + numeTehnic + " (ID " + std::to_string(idTehnician) + 
                       ") proceseaza cererea " + std::to_string(cerere->getId()) + 
                       " (raman " + std::to_string(durataRamasa) + " unitati de timp)";
            activityLog.push_back(logEntry);
            it++;
        }
    }
    std::sort(cereriAsteptare.begin(), cereriAsteptare.end(), [](Cerere* c1, Cerere* c2){return *c1 < *c2;});
    auto it2 = cereriAsteptare.begin();
    while(it2 != cereriAsteptare.end()){
        Cerere* cerere = *it2;
        Technician* bestTech = nullptr;
        int minCereri = 3;
        for(auto angajat : angajati){
            if(angajat->getRol() == "Technician"){
                Technician* tech = dynamic_cast<Technician*>(angajat);
                if(tech && tech->areCompetente(cerere->getElectrocasnic()->getTip(), cerere->getElectrocasnic()->getMarca())){
                    int active = tech->getNumarCereriActive();
                    if(active < 3 && active < minCereri){
                        minCereri = active;
                        bestTech = tech;
                    }
                }
            }
        }
        if(bestTech){
            cerere->setIdTehnicianAsignat(bestTech->getId());
            cerere->setStatus(0);
            bestTech->incrementareNumarCereriActive();
            cereriInLucru.push_back(cerere);
            logEntry = "  Tehnician " + bestTech->getNume() + " " + bestTech->getPrenume() + 
                       " (ID " + std::to_string(bestTech->getId()) + ") primeste cererea " + 
                       std::to_string(cerere->getId());
            activityLog.push_back(logEntry);
            it2 = cereriAsteptare.erase(it2);
        } else {
            it2++;
        }
    }
    if(!cereriAsteptare.empty()){
        logEntry = "  Cereri in asteptare: ";
        for(size_t i = 0; i < cereriAsteptare.size(); i++){
            logEntry += std::to_string(cereriAsteptare[i]->getId());
            if(i < cereriAsteptare.size() - 1) logEntry += ", ";
        }
        activityLog.push_back(logEntry);
    }
    if(cereriInLucru.empty() && cereriAsteptare.empty() && !cereriFinalizate.empty()){
        activityLog.push_back("  Toate cererile au fost procesate!");
    }
}
void Service::startBackgroundWorker(){
    if(running.load()) return; 
    running = true;
    workerThread = std::thread([this](){
        while(running.load()){
            std::this_thread::sleep_for(std::chrono::seconds(1));
            if(running.load()){
                backgroundTick();
            }
        }
    });
}
void Service::stopBackgroundWorker(){
    running = false;
    if(workerThread.joinable()){
        workerThread.join();
    }
}
void Service::afisareLog(){
    std::lock_guard<std::mutex> lock(dataMutex);
    if(activityLog.empty()){
        std::cout << "\n=== Log Activitate ===" << std::endl;
        std::cout << "Nu exista activitate inregistrata." << std::endl;
        std::cout << "(Asigurati-va ca ati incarcat angajati si cereri)" << std::endl;
        return;
    }
    std::cout << "\n=== Log Activitate (ultimele 50 intrari) ===" << std::endl;
    size_t startIdx = activityLog.size() > 50 ? activityLog.size() - 50 : 0;
    for(size_t i = startIdx; i < activityLog.size(); i++){
        std::cout << activityLog[i] << std::endl;
    }
    std::cout << "\n(Total: " << activityLog.size() << " intrari in log)" << std::endl;
}
void Service::clearLog(){
    std::lock_guard<std::mutex> lock(dataMutex);
    activityLog.clear();
}
void Service::cautareAngajat(std::string cnp){
    int ok = 0;
    for(auto i : angajati){
        if(i->getCnp() == cnp){
            i->afisare();
            ok = 1;
        }
    }
    if(ok == 0)
        std::cout << "Angajatul nu a fost gasit" << std::endl;
}
bool Service::verificaServiceFunctional(){
    std::lock_guard<std::mutex> lock(dataMutex);
    int nrTehnicieni = 0;
    int nrReceptionisti = 0;
    int nrSupervizori = 0;
    for(auto angajat : angajati){
        if(angajat->getRol() == "Technician") {
            nrTehnicieni++;
        } else if(angajat->getRol() == "Receptionist") {
            nrReceptionisti++;
        } else if(angajat->getRol() == "Supervisor") {
            nrSupervizori++;
        }
    }
    if(nrTehnicieni < 3) {
        std::cout << "ATENTIE: Service-ul nu este functional! Sunt necesari minim 3 tehnicieni (actual: " 
                  << nrTehnicieni << ")" << std::endl;
        return false;
    }
    if(nrReceptionisti < 1) {
        std::cout << "ATENTIE: Service-ul nu este functional! Este necesar minim 1 receptioner (actual: " 
                  << nrReceptionisti << ")" << std::endl;
        return false;
    }
    if(nrSupervizori < 1) {
        std::cout << "ATENTIE: Service-ul nu este functional! Este necesar minim 1 supervizor (actual: " 
                  << nrSupervizori << ")" << std::endl;
        return false;
    }
    return true;
}
void Service::genereazaRaportTop3Salarii(){
    std::lock_guard<std::mutex> lock(dataMutex);
    std::ofstream file("raport_top3_salarii.csv");
    if(!file.is_open()){
        std::cout << "Eroare: Nu se poate crea fisierul raport_top3_salarii.csv" << std::endl;
        return;
    }
    file << "Pozitie,Nume,Prenume,Rol,Salariu" << std::endl;
    if(angajati.empty()){
        std::cout << "Nu exista angajati pentru raport!" << std::endl;
        file.close();
        return;
    }
    std::vector<std::pair<Employee*, double>> angajatiCuSalariu;
    for(auto angajat : angajati){
        angajatiCuSalariu.push_back({angajat, angajat->calculeazaSalariu()});
    }
    std::sort(angajatiCuSalariu.begin(), angajatiCuSalariu.end(),
        [](const std::pair<Employee*, double>& a, const std::pair<Employee*, double>& b){
            if(std::abs(a.second - b.second) > 0.01){ 
                return a.second > b.second; 
            }
            std::string numeA = a.first->getNume() + " " + a.first->getPrenume();
            std::string numeB = b.first->getNume() + " " + b.first->getPrenume();
            return numeA < numeB;
        });
    int count = std::min(3, (int)angajatiCuSalariu.size());
    for(int i = 0; i < count; i++){
        Employee* angajat = angajatiCuSalariu[i].first;
        double salariu = angajatiCuSalariu[i].second;
        file << (i+1) << ","
             << angajat->getNume() << ","
             << angajat->getPrenume() << ","
             << angajat->getRol() << ","
             << std::fixed << std::setprecision(2) << salariu << std::endl;
    }
    file.close();
    std::cout << "Raport generat: raport_top3_salarii.csv" << std::endl;
}
void Service::genereazaRaportReparatieLunga(){
    std::lock_guard<std::mutex> lock(dataMutex);
    std::ofstream file("raport_reparatie_lunga.csv");
    if(!file.is_open()){
        std::cout << "Eroare: Nu se poate crea fisierul raport_reparatie_lunga.csv" << std::endl;
        return;
    }
    file << "ID,Nume,Prenume,CNP,DataAngajarii,Oras,DurataMaxima,CerereID" << std::endl;
    if(cereriFinalizate.empty()){
        std::cout << "Nu exista cereri finalizate pentru raport!" << std::endl;
        file.close();
        return;
    }
    Cerere* cerereMaxima = cereriFinalizate[0];
    int durataMaxima = cerereMaxima->getDurataRamasa(); 
    int anCurent = 2026;
    int vechimeMax = anCurent - cerereMaxima->getElectrocasnic()->getAnFabricatie();
    durataMaxima = vechimeMax * cerereMaxima->getNivelComplexitate();
    for(auto cerere : cereriFinalizate){
        int vechime = anCurent - cerere->getElectrocasnic()->getAnFabricatie();
        int durata = vechime * cerere->getNivelComplexitate();
        if(durata > durataMaxima){
            durataMaxima = durata;
            cerereMaxima = cerere;
        }
    }
    int idTehnician = cerereMaxima->getIdTehnicianAsignat();
    Employee* tehnician = nullptr;
    for(auto angajat : angajati){
        if(angajat->getId() == idTehnician){
            tehnician = angajat;
            break;
        }
    }
    if(tehnician){
        file << tehnician->getId() << ","
             << tehnician->getNume() << ","
             << tehnician->getPrenume() << ","
             << tehnician->getCnp() << ","
             << tehnician->getAn() << ","
             << tehnician->getOras() << ","
             << durataMaxima << ","
             << cerereMaxima->getId() << std::endl;
    }
    file.close();
    std::cout << "Raport generat: raport_reparatie_lunga.csv" << std::endl;
}
void Service::genereazaRaportCereriAsteptare(){
    std::lock_guard<std::mutex> lock(dataMutex);
    std::ofstream file("raport_cereri_asteptare.csv");
    if(!file.is_open()){
        std::cout << "Eroare: Nu se poate crea fisierul raport_cereri_asteptare.csv" << std::endl;
        return;
    }
    file << "Tip,Marca,Model,NumarCereri" << std::endl;
    if(cereriAsteptare.empty()){
        std::cout << "Nu exista cereri in asteptare pentru raport!" << std::endl;
        file.close();
        return;
    }
    std::map<std::tuple<std::string, std::string, std::string>, int> grupuri;
    for(auto cerere : cereriAsteptare){
        Electrocasnic* aparat = cerere->getElectrocasnic();
        auto cheie = std::make_tuple(aparat->getTip(), aparat->getMarca(), aparat->getModel());
        grupuri[cheie]++;
    }
    std::vector<std::pair<std::tuple<std::string, std::string, std::string>, int>> grupuriVector(
        grupuri.begin(), grupuri.end());
    std::sort(grupuriVector.begin(), grupuriVector.end(),
        [](const auto& a, const auto& b){
            return a.first < b.first; 
        });
    for(const auto& grup : grupuriVector){
        file << std::get<0>(grup.first) << ","  
             << std::get<1>(grup.first) << ","  
             << std::get<2>(grup.first) << ","  
             << grup.second << std::endl;       
    }
    file.close();
    std::cout << "Raport generat: raport_cereri_asteptare.csv" << std::endl;
}
