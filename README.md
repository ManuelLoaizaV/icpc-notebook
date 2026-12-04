# ICPC notebook

My library reference for competitive programming.
It consists of copy-pasteable generic and clean C++ code
for contests like ICPC, IEEExtreme or Codeforces.

## Contents

I am currently refactoring the entire codebase.
The list below is what I have refactored so far.

### Data structures
- [Disjoint-sets](src/data_structures/disjoint_sets.cpp)
- [Fenwick tree](src/data_structures/fenwick_tree.cpp)
- [Sparse table](src/data_structures/sparse_table.cpp)

### Graphs
- [Bipartite graph](src/graphs/bipartite.cpp)

### Linear algebra
- [Matrix](src/linear_algebra/matrix.cpp)

### Miscellaneous
- [Closest smaller element](src/miscellaneous/closest_left_right.cpp)
- [Discretization](src/miscellaneous/discretization.cpp)

### Number theory
- [Modular arithmetic](src/number_theory/mint.cpp)
- [Prime factorization](src/number_theory/prime_factorization.cpp)

# Setup (optional)

Install [Visual Studio Code](https://code.visualstudio.com/Download), and install the
[LaTeX Workshop](https://marketplace.visualstudio.com/items?itemName=James-Yu.latex-workshop) extension.

Setup the `.vscode/settings.json` file with the contents of the
`.vscode/settings.json.sample` file

```bash
$ cp .vscode/settings.json.sample .vscode/settings.json
```

# Compile the LaTeX project with TeX Live
```bash
$ make notebook
```