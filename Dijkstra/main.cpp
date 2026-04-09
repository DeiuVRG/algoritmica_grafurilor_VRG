// ============================================================================
// Proiect 2 - Drum minim cu algoritmul lui Dijkstra
//
// Programul citeste un graf ponderat neorientat dintr-un fisier text
// ("graf.in"), cere utilizatorului un nod sursa si afiseaza:
//   - distanta minima de la sursa la fiecare alt nod
//   - drumul efectiv (secventa de noduri) pentru fiecare destinatie
//
// Algoritmul: Dijkstra cu min-heap (priority_queue).
// Restrictie: costurile muchiilor trebuie sa fie nenegative.
// Complexitate: O((n + m) * log n)
// ============================================================================

#include <iostream>

#include "GrafPonderat.h"

int main() {
    GrafPonderat graf;

    // Citim graful din fisier. Daca nu reusim, iesim cu cod de eroare.
    if (!graf.citesteDinFisier("graf.in")) {
        return 1;
    }

    std::cout << "Graful are " << graf.getNumarNoduri() << " noduri si "
              << graf.getNumarMuchii() << " muchii.\n";

    // Cerem nodul sursa de la utilizator.
    int sursa;
    std::cout << "Nod sursa (intre 1 si " << graf.getNumarNoduri() << "): ";
    std::cin >> sursa;

    // Validam ca sursa este in intervalul corect.
    if (sursa < 1 || sursa > graf.getNumarNoduri()) {
        std::cerr << "Nod sursa invalid.\n";
        return 1;
    }

    // Rulam Dijkstra. In "tata" se vor salva predecesorii pentru
    // reconstructia drumurilor.
    std::vector<int> tata;
    std::vector<int> D = graf.dijkstra(sursa, tata);

    std::cout << "\nDistante minime de la nodul " << sursa << ":\n";
    std::cout << "------------------------------------------------\n";

    // Afisam pentru fiecare nod distanta si drumul propriu-zis.
    for (int i = 1; i <= graf.getNumarNoduri(); ++i) {
        std::cout << "  " << sursa << " -> " << i << " : ";

        // Daca distanta a ramas "infinit", nodul nu este accesibil din sursa
        // (graful poate avea componente diferite).
        if (D[i] >= GrafPonderat::INFINIT) {
            std::cout << "nu exista drum\n";
            continue;
        }

        std::cout << "distanta = " << D[i];

        // Reconstruim drumul si il afisam in forma "sursa -> ... -> destinatie".
        std::vector<int> drum = graf.reconstruiesteDrumul(sursa, i, tata);
        std::cout << "   drum: ";
        for (std::size_t j = 0; j < drum.size(); ++j) {
            std::cout << drum[j];
            if (j + 1 < drum.size()) {
                std::cout << " -> ";
            }
        }
        std::cout << "\n";
    }

    return 0;
}
