#include "GrafNeorientat.h"

#include <fstream>
#include <iostream>

// ----------------------------------------------------------------------------
// Constructor
// ----------------------------------------------------------------------------
GrafNeorientat::GrafNeorientat(int numarNoduri) : n(numarNoduri), m(0) {
    // Redimensionam lista de adiacenta ca sa avem indici valizi de la 1 la n.
    // Pozitia 0 ramane nefolosita, dar e mai comod decat sa scadem 1 peste tot.
    adiacenta.resize(n + 1);
}

// ----------------------------------------------------------------------------
// Citire graf din fisier text
// ----------------------------------------------------------------------------
bool GrafNeorientat::citesteDinFisier(const std::string& numeFisier) {
    std::ifstream fin(numeFisier);

    // Verificam ca fisierul a fost deschis cu succes.
    // Daca nu exista sau nu poate fi citit, anuntam si ne intoarcem.
    if (!fin.is_open()) {
        std::cerr << "Eroare: nu pot deschide fisierul \""
                  << numeFisier << "\"\n";
        return false;
    }

    // Prima linie contine numarul de noduri si numarul de muchii.
    fin >> n >> m;

    // Resetam lista de adiacenta pentru cazul in care obiectul Graf
    // a mai fost folosit inainte (ex: citire de la zero a altui graf).
    adiacenta.assign(n + 1, std::vector<int>());

    // Citim cele m muchii, cate una pe linie.
    for (int i = 0; i < m; ++i) {
        int u, v;
        fin >> u >> v;
        adaugaMuchie(u, v);
    }

    fin.close();
    return true;
}

// ----------------------------------------------------------------------------
// Adaugare muchie
// ----------------------------------------------------------------------------
void GrafNeorientat::adaugaMuchie(int u, int v) {
    // Intr-un graf neorientat, muchia (u, v) inseamna ca u este vecin cu v
    // SI v este vecin cu u. De aceea adaugam in ambele liste.
    adiacenta[u].push_back(v);
    adiacenta[v].push_back(u);
}

// ----------------------------------------------------------------------------
// Getter-i
// ----------------------------------------------------------------------------
int GrafNeorientat::getNumarNoduri() const {
    return n;
}

int GrafNeorientat::getNumarMuchii() const {
    return m;
}

// ----------------------------------------------------------------------------
// Parcurgere DFS recursiva
//
// Mecanism:
//   1) marcam nodul curent ca vizitat si il adaugam in componenta
//   2) ne uitam la toti vecinii lui
//   3) pentru fiecare vecin nevizitat, apelam recursiv dfs()
//
// Recursivitatea simuleaza comportamentul unei stive (LIFO): cand intram
// intr-un apel nou, "coboram" mai adanc in graf; cand iesim dintr-un apel,
// ne intoarcem la nodul anterior si incercam urmatorul vecin.
// ----------------------------------------------------------------------------
void GrafNeorientat::dfs(int nod, std::vector<bool>& vizitat,
               std::vector<int>& componenta) const {
    vizitat[nod] = true;
    componenta.push_back(nod);

    // Parcurgem vecinii in ordinea in care au fost adaugati.
    for (int vecin : adiacenta[nod]) {
        if (!vizitat[vecin]) {
            dfs(vecin, vizitat, componenta);
        }
    }
}

// ----------------------------------------------------------------------------
// Determinarea componentelor conexe
//
// Algoritm (pseudocod din curs):
//   nrc <- 0
//   Use <- False           // niciun nod vizitat
//   pentru i = 1..n executa
//     daca NOT Use[i] atunci
//       nrc <- nrc + 1
//       parcurge_df(i)
//
// Fiecare apel DFS "prinde" o componenta conexa intreaga pentru ca, pornind
// dintr-un nod, ajungem la toate nodurile legate de el prin lanturi.
// ----------------------------------------------------------------------------
std::vector<std::vector<int>> GrafNeorientat::componenteConexe() const {
    std::vector<std::vector<int>> rezultat;

    // Vector de marcaje: vizitat[i] = true daca nodul i a fost deja explorat.
    // Initial toate nodurile sunt nevizitate.
    std::vector<bool> vizitat(n + 1, false);

    // Incercam sa pornim o noua parcurgere DFS din fiecare nod.
    // Daca nodul a fost deja vizitat intr-o parcurgere anterioara, il sarim.
    for (int nod = 1; nod <= n; ++nod) {
        if (!vizitat[nod]) {
            // Nod nevizitat => incepem o noua componenta.
            std::vector<int> componenta;
            dfs(nod, vizitat, componenta);
            rezultat.push_back(componenta);
        }
    }

    return rezultat;
}
