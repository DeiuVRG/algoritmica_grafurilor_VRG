#include "GrafPonderat.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <utility>

// ----------------------------------------------------------------------------
// Constructor
// ----------------------------------------------------------------------------
GrafPonderat::GrafPonderat(int numarNoduri) : n(numarNoduri), m(0) {
    // Lasam pozitia 0 neutilizata si indexam de la 1.
    adiacenta.resize(n + 1);
}

// ----------------------------------------------------------------------------
// Citire graf din fisier text
// ----------------------------------------------------------------------------
bool GrafPonderat::citesteDinFisier(const std::string& numeFisier) {
    std::ifstream fin(numeFisier);

    if (!fin.is_open()) {
        std::cerr << "Eroare: nu pot deschide fisierul \""
                  << numeFisier << "\"\n";
        return false;
    }

    // Prima linie: numar noduri si numar muchii.
    fin >> n >> m;

    // Resetam listele de adiacenta (utile daca reutilizam obiectul).
    adiacenta.assign(n + 1, std::vector<Vecin>());

    // Citim cele m muchii: pe fiecare linie asteptam trei numere u, v, cost.
    for (int i = 0; i < m; ++i) {
        int u, v, cost;
        fin >> u >> v >> cost;
        adaugaMuchie(u, v, cost);
    }

    fin.close();
    return true;
}

// ----------------------------------------------------------------------------
// Adaugare muchie ponderata
// ----------------------------------------------------------------------------
void GrafPonderat::adaugaMuchie(int u, int v, int cost) {
    // Graf neorientat => adaugam muchia in ambele liste, cu acelasi cost.
    adiacenta[u].push_back({v, cost});
    adiacenta[v].push_back({u, cost});
}

// ----------------------------------------------------------------------------
// Getter-i
// ----------------------------------------------------------------------------
int GrafPonderat::getNumarNoduri() const {
    return n;
}

int GrafPonderat::getNumarMuchii() const {
    return m;
}

// ----------------------------------------------------------------------------
// Algoritmul lui Dijkstra
//
// Idee generala:
//   Tinem un vector D[i] = distanta minima cunoscuta pana acum de la sursa
//   la nodul i. La inceput D[sursa] = 0 si D[i] = infinit pentru rest.
//
//   La fiecare pas:
//     1) alegem nodul nevizitat cu cea mai mica valoare D[i] (numit "nod curent")
//     2) il marcam ca "finalizat" - adica stim sigur distanta minima pana la el
//     3) incercam sa "relaxam" muchiile care pleaca din el: pentru fiecare
//        vecin v, daca D[curent] + cost(curent, v) < D[v], atunci
//        actualizam D[v] si retinem "curent" ca parinte al lui v
//
// De ce functioneaza: pentru ca toate costurile sunt pozitive, odata ce un
// nod e ales cu D[i] minim, nu mai exista nicio alta ruta mai buna catre el
// (orice alta ruta ar trece printr-un nod nevizitat cu D mai mare).
//
// Implementare:
//   Folosim o coada de prioritati (min-heap) in care tinem perechi
//   (distanta_curenta, nod). std::priority_queue este implicit max-heap,
//   asa ca ii dam comparatorul std::greater pentru a-l transforma in min-heap.
//
//   Un truc important: o data cu relaxarea unui vecin, impingem in coada
//   o noua intrare. E posibil sa avem in coada mai multe intrari pentru
//   acelasi nod, cu distante diferite. Cand scoatem una, verificam daca
//   distanta din coada este cea mai actuala; daca nu, o ignoram (continue).
//
// Complexitate: O((n + m) * log n)
// ----------------------------------------------------------------------------
std::vector<int> GrafPonderat::dijkstra(int sursa, std::vector<int>& tata) const {
    // D[i] = distanta minima gasita pana acum de la sursa la nodul i.
    // Initial, toate distantele sunt "infinit" (nu am atins niciun nod).
    std::vector<int> D(n + 1, INFINIT);

    // tata[i] = nodul din care am ajuns la i pe drumul minim gasit;
    // -1 inseamna "inca nu are parinte" (sursa sau nod inaccesibil).
    tata.assign(n + 1, -1);

    // Min-heap cu perechi (distanta, nod). Vrem sa scoatem mereu nodul
    // cu cea mai mica distanta curenta.
    using PereDistNod = std::pair<int, int>;
    std::priority_queue<PereDistNod,
                        std::vector<PereDistNod>,
                        std::greater<PereDistNod>> coada;

    // Punctul de plecare: distanta catre sursa este 0.
    D[sursa] = 0;
    coada.push({0, sursa});

    while (!coada.empty()) {
        // Scoatem nodul cu distanta curenta minima din coada.
        int distCurenta = coada.top().first;
        int nod = coada.top().second;
        coada.pop();

        // Daca in coada era o intrare "veche" (cu distanta mai mare decat
        // cea mai buna pe care o cunoastem pentru acest nod), o ignoram.
        // Asta se intampla pentru ca nu stergem vechile valori din heap,
        // ci doar adaugam altele noi cand facem o imbunatatire.
        if (distCurenta > D[nod]) {
            continue;
        }

        // Relaxam muchiile: incercam sa imbunatatim distantele vecinilor.
        for (const Vecin& vec : adiacenta[nod]) {
            int distNoua = D[nod] + vec.cost;

            // Daca am gasit o ruta mai buna catre vec.nod, o salvam si
            // impingem o noua intrare in coada.
            if (distNoua < D[vec.nod]) {
                D[vec.nod] = distNoua;
                tata[vec.nod] = nod;
                coada.push({distNoua, vec.nod});
            }
        }
    }

    return D;
}

// ----------------------------------------------------------------------------
// Reconstructia drumului minim de la sursa la destinatie
//
// Dupa ce am rulat Dijkstra, avem vectorul tata[] care ne spune pentru
// fiecare nod din ce nod am ajuns la el pe ruta optima. Pentru a reface
// drumul, pornim din destinatie si urmam legaturile tata[] inapoi pana
// ajungem la sursa (unde tata este -1). La final inversam lista ca sa
// obtinem drumul in ordinea corecta: de la sursa catre destinatie.
// ----------------------------------------------------------------------------
std::vector<int> GrafPonderat::reconstruiesteDrumul(
    int sursa, int destinatie, const std::vector<int>& tata) const {

    std::vector<int> drum;

    // Caz special: daca destinatia nu este sursa si nu are parinte,
    // inseamna ca nu e accesibila => returnam un drum gol.
    if (destinatie != sursa && tata[destinatie] == -1) {
        return drum;
    }

    // Urcam pe lantul de parinti pana la sursa.
    for (int nod = destinatie; nod != -1; nod = tata[nod]) {
        drum.push_back(nod);
    }

    // Am pornit din destinatie, asa ca vectorul e in ordine inversa.
    std::reverse(drum.begin(), drum.end());
    return drum;
}
