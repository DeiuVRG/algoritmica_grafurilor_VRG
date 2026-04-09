#ifndef GRAF_NEORIENTAT_H
#define GRAF_NEORIENTAT_H

#include <vector>
#include <string>

// ============================================================================
// Clasa GrafNeorientat - reprezinta un graf NEORIENTAT folosind liste de
// adiacenta.
//
// De ce liste de adiacenta si nu matrice?
//   - ocupa mai putina memorie cand graful este rar (putine muchii)
//   - parcurgerea vecinilor unui nod se face direct, fara sa verificam
//     toate pozitiile dintr-un rand de matrice
//   - e reprezentarea cea mai potrivita pentru DFS/BFS
//
// Nodurile sunt indexate de la 1 la n (asa cum se obisnuieste in probleme
// de teoria grafurilor si in exemplele din curs).
// ============================================================================
class GrafNeorientat {
private:
    int n;  // numarul de noduri (varfuri)
    int m;  // numarul de muchii

    // adiacenta[i] = vector cu toti vecinii nodului i
    // folosim n+1 pozitii ca sa putem indexa comod de la 1
    std::vector<std::vector<int>> adiacenta;

    // Functie ajutatoare pentru parcurgerea DFS (Depth-First Search).
    // Plecam din "nod" si vizitam recursiv toti vecinii nevizitati.
    // Toate nodurile vizitate in aceasta "scufundare" formeaza o
    // componenta conexa si sunt adaugate in vectorul "componenta".
    void dfs(int nod, std::vector<bool>& vizitat,
             std::vector<int>& componenta) const;

public:
    // Constructor: creeaza un graf cu numarNoduri noduri si nicio muchie.
    // Parametrul are valoare implicita 0 ca sa putem declara un graf gol
    // si apoi sa-l populam din fisier.
    explicit GrafNeorientat(int numarNoduri = 0);

    // Citeste graful dintr-un fisier text.
    // Format asteptat:
    //   - prima linie: n m  (numar noduri, numar muchii)
    //   - urmatoarele m linii: u v  (o muchie intre nodul u si nodul v)
    // Returneaza true daca citirea s-a facut cu succes, false altfel.
    bool citesteDinFisier(const std::string& numeFisier);

    // Adauga o muchie neorientata intre nodurile u si v.
    // Fiind graf neorientat, muchia se adauga in ambele liste.
    void adaugaMuchie(int u, int v);

    // Getter-i simpli pentru numarul de noduri si muchii.
    int getNumarNoduri() const;
    int getNumarMuchii() const;

    // Determina TOATE componentele conexe ale grafului.
    //
    // Idee: pornim pe rand din fiecare nod nevizitat si facem o parcurgere
    // DFS. Toate nodurile atinse in acea parcurgere formeaza o componenta.
    // Daca dupa DFS mai raman noduri nevizitate, inseamna ca graful are
    // mai multe componente si repetam.
    //
    // Returneaza un vector de componente, unde fiecare componenta este
    // ea insasi un vector cu indicii nodurilor care ii apartin.
    // Complexitate: O(n + m)
    std::vector<std::vector<int>> componenteConexe() const;
};

#endif // GRAF_NEORIENTAT_H
