#ifndef GRAF_PONDERAT_H
#define GRAF_PONDERAT_H

#include <limits>
#include <string>
#include <vector>

// ============================================================================
// Clasa GrafPonderat - reprezinta un graf PONDERAT NEORIENTAT folosind liste
// de adiacenta. Fiecare muchie are asociat un cost (pozitiv).
//
// Aceasta clasa este folosita pentru a implementa algoritmul lui Dijkstra,
// care determina drumurile minime dintr-un nod sursa catre toate celelalte
// noduri ale grafului.
//
// Restrictie importanta a lui Dijkstra: costurile muchiilor trebuie sa fie
// NENEGATIVE. Daca avem costuri negative, trebuie folosit alt algoritm
// (de exemplu Bellman-Ford).
// ============================================================================
class GrafPonderat {
public:
    // Valoare folosita pentru "infinit" (distanta catre un nod inca neatins).
    // Impartim INT_MAX la 2 ca sa nu avem overflow cand adunam un cost
    // la o distanta "infinita" in timpul relaxarii muchiilor.
    // "inline" permite definirea constantei direct in header (C++17).
    static inline const int INFINIT = std::numeric_limits<int>::max() / 2;

private:
    int n;  // numarul de noduri (varfuri)
    int m;  // numarul de muchii

    // Structura simpla pentru un vecin: ce nod este si cu ce cost ajungem
    // la el pe muchia respectiva.
    struct Vecin {
        int nod;
        int cost;
    };

    // adiacenta[i] = vector cu toti vecinii nodului i (impreuna cu costul)
    // Rezervam n+1 pozitii pentru a indexa comod de la 1 la n.
    std::vector<std::vector<Vecin>> adiacenta;

public:
    // Constructor. Creeaza un graf gol (sau cu un numar prestabilit de noduri).
    explicit GrafPonderat(int numarNoduri = 0);

    // Citeste graful dintr-un fisier text.
    // Format asteptat:
    //   - prima linie: n m  (numar de noduri, numar de muchii)
    //   - urmatoarele m linii: u v cost  (muchie intre u si v, de cost "cost")
    bool citesteDinFisier(const std::string& numeFisier);

    // Adauga o muchie neorientata intre u si v, cu costul dat.
    void adaugaMuchie(int u, int v, int cost);

    // Getter-i
    int getNumarNoduri() const;
    int getNumarMuchii() const;

    // Algoritmul lui Dijkstra.
    // Calculeaza distantele minime de la "sursa" la toate celelalte noduri.
    //
    // Parametri:
    //   sursa - nodul de plecare (numerotat de la 1 la n)
    //   tata  - vector de iesire: tata[i] = predecesorul nodului i in
    //           arborele drumurilor minime (-1 daca i e sursa sau nu e atins)
    //
    // Returneaza:
    //   vector D de lungime n+1 in care D[i] este distanta minima de la
    //   sursa la nodul i. Daca nu exista drum, D[i] = INFINIT.
    //
    // Complexitate: O((n + m) * log n) datorita folosirii unei cozi de
    // prioritati (min-heap) in locul cautarii liniare a minimului.
    std::vector<int> dijkstra(int sursa, std::vector<int>& tata) const;

    // Reconstruieste drumul efectiv de la sursa la destinatie, folosind
    // vectorul de predecesori obtinut din dijkstra().
    // Returneaza drumul sub forma unui vector ordonat: [sursa, ..., destinatie].
    // Daca nu exista drum intre cele doua noduri, returneaza un vector gol.
    std::vector<int> reconstruiesteDrumul(int sursa, int destinatie,
                                          const std::vector<int>& tata) const;
};

#endif // GRAF_PONDERAT_H
