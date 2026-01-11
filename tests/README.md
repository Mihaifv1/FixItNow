# Teste pentru FixItNow - Service Electrocasnice

Acest director conține fișiere de test pentru validarea funcționalităților aplicației.

## Fișiere disponibile:

1.  **angajati_valizi.csv**
    -   **Rol:** Conține o listă de angajați (Recepționeri, Tehnicieni, Supervizori) cu date corecte și complete.
    -   **Scop:** Verificarea încărcării corecte a personalului și popularea inițială a bazei de date.

2.  **angajati_invalizi.csv**
    -   **Rol:** Conține intrări cu date eronate intenționat (CNP greșit, nume prea scurt, vârstă sub 16 ani, etc.).
    -   **Scop:** Testarea mecanismelor de validare și a gestionării erorilor la citire (aplicația nu trebuie să se oprească, ci să raporteze eroarea).

3.  **electrocasnice.csv**
    -   **Rol:** Catalogul de produse acceptate pentru reparație.
    -   **Scop:** Popularea catalogului de electrocasnice.

4.  **cereri_valide.csv**
    -   **Rol:** Cereri de reparație cu date corecte, pentru electrocasnice existente în catalog.
    -   **Scop:** Testarea fluxului de procesare a cererilor (adăugare, asignare, reparație).

5.  **cereri_invalide.csv**
    -   **Rol:** Cereri cu date incorecte (ex: model inexistent, timestamp invalid).
    -   **Scop:** Verificarea validărilor la introducerea cererilor.

6.  **scenarii_simulare.csv**
    -   **Rol:** Un set extins de cereri menite să testeze capacitatea de gestionare a volumului de muncă.
    -   **Scop:** Verificarea algoritmului de asignare, a limitelor de încărcare per tehnician (max 3 cereri) și a distribuirii sarcinilor.

## Instrucțiuni de rulare:

1.  Din meniul principal al aplicației, selectați opțiunea **5. Incarcare date test**.
2.  Alegeți fișierul dorit pentru a popula sistemul sau pentru a testa validările.
3.  Erorile întâlnite vor fi afișate în consolă, indicând linia și cauza problemei.
