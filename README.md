<div align="center">

# Graph Algorithms in C++

### Classic graph theory algorithms implemented in modern C++17

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C.svg?style=for-the-badge&logo=cplusplus&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Cross--platform-lightgrey.svg?style=for-the-badge)

</div>

---

## Projects

### Connected Components — [`ComponenteConexe/`](ComponenteConexe/)

Finds **all connected components** of an undirected graph using Depth-First Search.

> **Complexity:** `O(n + m)`

### Dijkstra's Shortest Path — [`Dijkstra/`](Dijkstra/)

Computes the **shortest path** from a source vertex to all other vertices in a weighted undirected graph, using a min-heap priority queue.

> **Complexity:** `O((n + m) · log n)`

---

## How to Run

Requires a **C++17** compiler such as `g++` or `clang++`.

### Connected Components

```bash
cd ComponenteConexe
g++ -std=c++17 -o componente_conexe main.cpp GrafNeorientat.cpp
./componente_conexe
```

### Dijkstra

```bash
cd Dijkstra
g++ -std=c++17 -o dijkstra main.cpp GrafPonderat.cpp
./dijkstra
```

Each program reads its input from a **`graf.in`** file located in the current directory. Example input files are included in each project folder.

---

## Input Format

**Connected Components** — first line holds `n m` (nodes, edges), followed by `m` lines of `u v`:

```
10 8
1 2
2 3
...
```

**Dijkstra** — first line holds `n m`, followed by `m` lines of `u v cost`:

```
6 9
1 2 7
1 3 9
...
```

---

<div align="center">

### Developed for the **Graph Algorithms** course
**Politehnica University of Timișoara** · Faculty of Automation and Computers

</div>
