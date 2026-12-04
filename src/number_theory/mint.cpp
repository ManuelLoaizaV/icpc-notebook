// Complete residue system modulo M formed by [0, M).
// This version of inv() requires the modulus M to be prime.
template<long long M>
struct Mint {
  long long v;
  Mint() { v = 0LL; }

  // Normalizes any value into range [0, M).
  Mint(long long _v) {
    v = (-M < _v && _v < M) ? _v : _v % M;
    if (v < 0) v += M;  // Ensure non-negative value.
  }

  explicit operator long long() const { return v; }

  friend bool operator==(const Mint &a, const Mint &b) { return a.v == b.v; }
  friend bool operator!=(const Mint &a, const Mint &b) { return !(a == b); }
  friend bool operator<(const Mint &a, const Mint &b) { return a.v < b.v; }

  Mint &operator+=(const Mint &m) { if ((v += m.v) >= M) v -= M; return *this; }
  Mint &operator-=(const Mint &m) { if ((v -= m.v) < 0LL) v += M; return *this; }
  Mint &operator*=(const Mint &m) { v = v * m.v % M; return *this; }
  Mint &operator/=(const Mint &m) { return (*this) *= inv(m); }
  Mint operator-() const { return Mint(-v); }
  Mint &operator++() { return *this += 1LL; }
  Mint &operator--() { return *this -= 1LL; }
  Mint operator++(int) { Mint old = *this; ++*this; return old; }
  Mint operator--(int) { Mint old = *this; --*this; return old; }

  friend Mint operator+(Mint a, const Mint &b) { return a += b; }
  friend Mint operator-(Mint a, const Mint &b) { return a -= b; }
  friend Mint operator*(Mint a, const Mint &b) { return a *= b; }
  friend Mint operator/(Mint a, const Mint &b) { return a /= b; }

  // Returns a^n (mod M).
  // Time complexity: O(lg n).
  friend Mint pow(Mint a, long long n) {
    Mint p = 1LL;
    while (n > 0LL) {
      if (n & 1LL) p *= a;
      a *= a;
      n >>= 1LL;
    }
    return p;
  }

  // Returns modular inverse via Fermat's little theorem.
  // Time complexity: O(lg M).
  // If M is composite, gcd(a.v, M)==1 and replace this with extended Euclidean algorithm.
  friend Mint inv(const Mint &a) {
    assert(a.v != 0LL);
    return pow(a, M - 2LL);
  }

  friend ostream &operator<<(ostream &os, const Mint &m) { return os << m.v; }
  friend istream &operator>>(istream &is, Mint &m) {
    long long x;
    is >> x;
    m = Mint(x);
    return is;
  }
};
// using mint = Mint<998244353LL>;
using mint = Mint<1000000007LL>;