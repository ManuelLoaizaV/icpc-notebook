// For each index i, returns the closest index j < i such that
// compare(v[j], v[i]) is true, or -1 if no such index exists.
// By default, this returns the nearest smaller value to the left.
// Use std::greater<T> for the nearest greater value to the left.
// Time complexity: O(n).
template<typename T, typename C = std::less<T>>
vector<int> ClosestLeft(const vector<T>& v, C compare = C()) {
  int n = (int)v.size();
  vector<int> closest(n, -1);
  stack<int> s;
  for (int i = 0; i < n; i++) {
    while (!s.empty() && !compare(v[s.top()], v[i])) s.pop();
    if (!s.empty()) closest[i] = s.top();
    s.push(i);
  }
  return closest;
}

// For each index i, returns the closest index j > i such that
// compare(v[j], v[i]) is true, or n if no such index exists.
// By default, this returns the nearest smaller value to the right.
// Use std::greater<T> for the nearest greater value to the right.
// Time complexity: O(n).
template<typename T, typename C = std::less<T>>
vector<int> ClosestRight(const vector<T>& v, C compare = C()) {
  int n = (int)v.size();
  vector<int> closest(n, n);
  stack<int> s;
  for (int i = n - 1; i >= 0; i--) {
    while (!s.empty() && !compare(v[s.top()], v[i])) s.pop();
    if (!s.empty()) closest[i] = s.top();
    s.push(i);
  }
  return closest;
}