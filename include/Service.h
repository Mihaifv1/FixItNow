#pragma once
#include "Cerere.h"
#include "Employee.h"
#include "Electrocasnic.h"
#include <vector>
#include <utility>
#include <thread>
#include <mutex>
#include <atomic>
#include <string>
class Service{
private:
    std::vector<Cerere*> cereriAsteptare;
    std::vector<Cerere*> cereriInLucru;
    std::vector<Cerere*> cereriFinalizate;
    std::vector<Employee*> angajati;
    std::vector<Electrocasnic*> catalog;
    std::vector<std::string> activityLog;
    std::thread workerThread;
    std::mutex dataMutex;
    std::atomic<bool> running{false};
    std::atomic<int> currentTime{0};
    Service();
    static Service* instance;
public:
    static Service* getInstance();
    Service(const Service& s) = delete;
    Service& operator=(const Service& s) = delete;
    ~Service();
    void adaugareAngajat(Employee* e);
    void stergereAngajat(Employee* e);
    void afisareAngajati() const;
    void adaugareInCatalog(Electrocasnic* e);
    bool eInCatalog(Electrocasnic* e);
    void afisareCatalog() const;
    void adaugareCerere(Cerere* c);
    void afisareCereriAsteptare();
    void afisareCereriInLucru();
    void afisareCereriFinalizate();
    void asignareCereri();
    void cautareAngajat(std::string cnp);
    void startBackgroundWorker();
    void stopBackgroundWorker();
    void backgroundTick();
    void afisareLog();
    void clearLog();
    bool verificaServiceFunctional();
    void genereazaRaportTop3Salarii();
    void genereazaRaportReparatieLunga();
    void genereazaRaportCereriAsteptare();
};