// Range minimum/maximum query using a sparse table.
// Set the comparison policy to std::greater<T> for maximum queries.
template <typename T, typename C = std::less<T>>
struct SparseTable {
  int n;
  vector<T> values;
  vector<vector<int>> sparse_table;
  C compare;

  SparseTable(const vector<T>& a = {}, C _compare = C()) {
    compare = _compare;
    if (!a.empty()) Build(a);
  }

  // Builds the sparse table from an array a with size n.
  // Time complexity: O(n lg n).
  void Build(const vector<T>& a) {
    n = (int)a.size();
    values = a;
    int levels = HighestBit(n) + 1;
    sparse_table.resize(levels);
    for (int level = 0; level < levels; level++)
      sparse_table[level].resize(n - (1 << level) + 1);
    for (int i = 0; i < n; i++)
      sparse_table[0][i] = i;
    for (int level = 1; level < levels; level++)
      for (int i = 0; i <= n - (1 << level); i++)
        sparse_table[level][i] =
            BetterIndex(sparse_table[level - 1][i],
                        sparse_table[level - 1][i + (1 << (level - 1))]);
  }

  // Returns floor(lg n) which is the index of the highest set bit
  // or -1 if n is zero.
  // Since C++20, we can use std::bit_width from <bit> header.
  // Fallback for older compilers: 31 - __builtin_clz(n).
  static int HighestBit(unsigned _n) {
    if (_n == 0) return -1;
    return std::bit_width(_n) - 1;
  }

  // Compares two indices and returns the one pointing to the better value.
  // In case of a tie, the rightmost index is returned.
  int BetterIndex(int L, int R) const {
    return compare(values[L], values[R]) ? L : R;
  }

  // Returns the index of the maximum/minimum value in the range [L, R).
  int QueryIndex(int L, int R) const {
    assert(0 <= L && L < R && R <= n);
    int level = HighestBit(R - L);
    return BetterIndex(sparse_table[level][L],
                       sparse_table[level][R - (1 << level)]);
  }

  // Returns the minimum/maximum value in the range [L, R).
  // Time complexity: O(1).
  T QueryValue(int L, int R) const { return values[QueryIndex(L, R)]; }
};