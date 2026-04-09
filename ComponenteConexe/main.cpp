// ============================================================================
// Proiect 1 - Componente conexe pentru grafuri neorientate
//
// Programul citeste un graf neorientat dintr-un fisier text ("graf.in"),
// determina toate componentele conexe si le afiseaza la consola:
//   - numarul de componente
//   - pentru fiecare componenta: numarul de noduri si nodurile care o compun
//
// Algoritmul folosit: parcurgere DFS repetata din fiecare nod nevizitat.
// Complexitate: O(n + m)
// ============================================================================

#include <iostream>

#include "GrafNeorientat.h"

int main() {
    GrafNeorientat graf;

    // Incercam sa citim graful din fisier.
    // Daca nu merge, iesim cu cod de eroare 1.
    if (!graf.citesteDinFisier("graf.in")) {
        return 1;
    }

    std::cout << "Graful are " << graf.getNumarNoduri() << " noduri si "
              << graf.getNumarMuchii() << " muchii.\n\n";

    // Obtinem componentele conexe ca un vector de vectori.
    std::vector<std::vector<int>> componente = graf.componenteConexe();

    std::cout << "Numar de componente conexe: " << componente.size() << "\n\n";

    // Afisam fiecare componenta pe cate un rand, cu index (incepand de la 1),
    // numarul de noduri si lista nodurilor.
    for (std::size_t i = 0; i < componente.size(); ++i) {
        std::cout << "Componenta " << (i + 1) << " ("
                  << componente[i].size() << " noduri): ";

        for (int nod : componente[i]) {
            std::cout << nod << " ";
        }
        std::cout << "\n";
    }

    // Bonus: afisam si componenta cu cele mai multe noduri,
    // asa cum cere exemplul din curs.
    if (!componente.empty()) {
        std::size_t indiceMax = 0;
        for (std::size_t i = 1; i < componente.size(); ++i) {
            if (componente[i].size() > componente[indiceMax].size()) {
                indiceMax = i;
            }
        }

        std::cout << "\nCea mai mare componenta are "
                  << componente[indiceMax].size() << " noduri"
                  << " (contine, de exemplu, nodul "
                  << componente[indiceMax][0] << ").\n";
    }

    return 0;
}
