# FixItNow - Service Electrocasnice

Aplicație de management pentru service de reparații electrocasnice, implementată în C++ folosind principii OOP.

## 📋 Cerințe

- **Compilator**: g++ cu suport C++17
- **Make**: pentru build automatizat
- **LaTeX**: pentru generarea documentației PDF (opțional)

## 🚀 Compilare și Rulare

```bash
# Compilare
make

# Rulare
./fixitnow

# Curățare fișiere compilate
make clean
```

## 📁 Structura Proiectului

```
proiect_oop/
├── include/           # Header files (.h)
│   ├── Employee.h
│   ├── Technician.h
│   ├── Receptionist.h
│   ├── Supervisor.h
│   ├── Electrocasnic.h
│   ├── Frigider.h
│   ├── Televizor.h
│   ├── MasinaSpalat.h
│   ├── Cerere.h
│   ├── Service.h
│   ├── EmployeeFactory.h
│   └── ElectrocasnicFactory.h
├── src/               # Implementation files (.cpp)
│   ├── Employee.cpp
│   ├── Technician.cpp
│   ├── Receptionist.cpp
│   ├── Supervisor.cpp
│   ├── Electrocasnic.cpp
│   ├── Frigider.cpp
│   ├── Televizor.cpp
│   ├── MasinaSpalat.cpp
│   ├── Cerere.cpp
│   ├── Service.cpp
│   └── main.cpp
├── tests/             # Fișiere de test CSV
│   ├── angajati_validi.csv
│   ├── angajati_invalizi.csv
│   ├── electrocasnice.csv
│   ├── cereri_valide.csv
│   ├── cereri_invalide.csv
│   ├── scenarii_simulare.csv
│   └── README.md
├── obj/               # Fișiere obiect (.o)
├── Makefile
├── documentatie_tehnica.tex
└── README.md
```

## 🎯 Funcționalități

### 1. Gestiune Angajați
- ✅ Adăugare angajați (Tehnician, Recepționer, Supervizor)
- ✅ Afișare listă angajați
- ✅ Căutare după CNP
- ✅ Calcul salariu cu bonusuri
- ✅ Validare CNP și vârstă minimă (16 ani)

### 2. Gestiune Electrocasnice
- ✅ Catalog de aparate (Frigider, Televizor, Mașină Spălat)
- ✅ Adăugare în catalog
- ✅ Afișare catalog complet
- ✅ Verificare existență

### 3. Procesare Cereri
- ✅ Adăugare cereri de reparații
- ✅ Asignare automată la tehnicieni
- ✅ Afișare cereri (așteptare, în lucru, finalizate)
- ✅ Simulare pas cu pas
- ✅ Validare service funcțional (min 3 tehnicieni, 1 recepționer, 1 supervizor)

### 4. Încărcare Date Test
- ✅ Import angajați din CSV
- ✅ Import catalog din CSV
- ✅ Import cereri din CSV
- ✅ Raportare erori fără crash

### 5. Raportare
- ✅ Top 3 angajați cu cel mai mare salariu
- ✅ Tehnicianul cu cea mai lungă reparație
- ✅ Cereri în așteptare grupate pe tip/marcă/model

### 6. Simulare
- ✅ Simulare pas cu pas
- ✅ Mesaje detaliate la fiecare tic
- ✅ Asignare automată după finalizare

## 🏗️ Design Patterns

- **Singleton**: Clasa `Service` - o singură instanță globală
- **Factory**: `EmployeeFactory` și `ElectrocasnicFactory` pentru crearea obiectelor
- **Strategy**: Calcul salariu diferit pentru fiecare tip de angajat

## 📊 Testare

### Fișiere de Test Disponibile

1. **angajati_validi.csv** - 10 angajați valizi
2. **angajati_invalizi.csv** - 10 cazuri de eroare
3. **electrocasnice.csv** - 28 modele de aparate
4. **cereri_valide.csv** - 20 cereri valide
5. **cereri_invalide.csv** - 12 cereri invalide
6. **scenarii_simulare.csv** - 42 cereri în 6 scenarii

### Cum să Testezi

```
1. Rulează aplicația: ./fixitnow
2. Selectează opțiunea 5 (Încărcare date test)
3. Încarcă:
   - Opțiunea 1: angajati_validi.csv
   - Opțiunea 3: electrocasnice.csv
   - Opțiunea 4: cereri_valide.csv
4. Selectează opțiunea 4 (Simulare) de mai multe ori
5. Selectează opțiunea 6 (Rapoarte) pentru a genera CSV-uri
```

## 📈 Rapoarte Generate

După rulare, vor fi generate următoarele fișiere CSV:

- `raport_top3_salarii.csv` - Top 3 angajați cu cel mai mare salariu
- `raport_reparatie_lunga.csv` - Tehnicianul cu cea mai lungă reparație
- `raport_cereri_asteptare.csv` - Cereri în așteptare grupate

## 🔍 Validări Implementate

- ✅ CNP valid (lungime, cifre, cifră de control)
- ✅ Vârstă minimă 16 ani la angajare
- ✅ Nume/Prenume 3-30 caractere
- ✅ Service funcțional (minim 3 tehnicieni, 1 recepționer, 1 supervizor)
- ✅ Nivel complexitate 1-5
- ✅ Aparat în catalog

## 👨‍💻 Autor

Vijulie Mihai-Florin
Proiect OOP - C++  
Ianuarie 2026

## 📝 Licență

Proiect academic - Universitate
