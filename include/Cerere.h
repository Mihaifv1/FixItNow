#pragma once
#include "Electrocasnic.h"
#include "Technician.h"
struct DataTimestamp{
    int an;
    int luna;
    int zi;
    int ora;
    int min;
};
class Cerere{
private:
    int id;
    Electrocasnic* electrocasnic = nullptr;
    DataTimestamp timestamp;
    int nivelComplexitate;
    int durataRamasa;
    double pret;
    int status; 
    int idTehnicianAsignat; 
public:
    Cerere();
    Cerere(int id, Electrocasnic* electrocasnic, DataTimestamp timestamp, int nivelComplexitate,int pret, int status);
    ~Cerere();
    void afisare() const;
    void setId(int id) { this->id = id;}
    void setElectrocasnic(Electrocasnic* electrocasnic) { this->electrocasnic = electrocasnic;}
    void setTimestamp(int an, int luna, int zi, int ora, int min) { this->timestamp.an = an; this->timestamp.luna = luna; this->timestamp.zi = zi; this->timestamp.ora = ora; this->timestamp.min = min;}
    void setNivelComplexitate(int nivelComplexitate) { this->nivelComplexitate = nivelComplexitate;}
    void setDurataRamasa(int durataRamasa) { this->durataRamasa = durataRamasa;}
    void setPret(int pret) { this->pret = pret;}
    void setStatus(int status) { this->status = status;}
    void setIdTehnicianAsignat(int idTehnicianAsignat) { this->idTehnicianAsignat = idTehnicianAsignat;}
    int getId() const { return id;}
    Electrocasnic* getElectrocasnic() const { return electrocasnic;}    
    int getTimestampAn() const { return timestamp.an;}
    int getTimestampLuna() const { return timestamp.luna;}
    int getTimestampZi() const { return timestamp.zi;}
    int getTimestampOra() const { return timestamp.ora;}
    int getTimestampMin() const { return timestamp.min;}
    int getNivelComplexitate() const { return nivelComplexitate;}
    int getDurataRamasa() const { return durataRamasa;}
    int getPret() const { return pret;}
    int getStatus() const { return status;}
    int getIdTehnicianAsignat() const { return idTehnicianAsignat;}
    bool operator<(const Cerere& c) const;
};