vector<int> smallest_factor;
vector<bool> prime;
vector<int> primes;

// Computes primes, smallest prime factors and prime flags up to N.
// Time complexity: O(N lg lg N).
void Sieve(int maximum) {
  maximum = std::max(maximum, 1);
  smallest_factor.assign(maximum + 1, 0);
  prime.assign(maximum + 1, true);
  prime[0] = prime[1] = false;
  primes = {};
  for (int p = 2; p <= maximum; p++) {
    if (prime[p]) {
      smallest_factor[p] = p;
      primes.push_back(p);
      for (int64_t m = int64_t(p) * p; m <= maximum; m += p) {
        if (prime[m]) {
          prime[m] = false;
          smallest_factor[m] = p;
        }
      }
    }
  }
}

// Returns true if n is prime, false otherwise.
// Time complexity: O(1)      if n <= N,
//                  O(sqrt n) otherwise.
bool IsPrime(int64_t n) {
  int64_t sieve_max = int64_t(smallest_factor.size()) - 1;
  assert(1 <= n && n <= sieve_max * sieve_max);
  if (n <= sieve_max) return prime[n];
  for (int64_t p : primes) {
    if (p * p > n) break;
    if (n % p == 0) return false;
  }
  return true;
}

// Returns the prime factorization of n as a vector of (prime, exponent) pairs.
// Time complexity: O(lg n)   if n <= N,
//                  O(sqrt n) otherwise.
template<typename T>
vector<pair<T, int>> PrimeFactorize(T n) {
  int64_t sieve_max = int64_t(smallest_factor.size()) - 1;
  assert(1 <= n && n <= sieve_max * sieve_max);
  vector<pair<T, int>> factors;
  if (n <= sieve_max) {
    while (n != 1) {
      int p = smallest_factor[n];
      int exponent = 0;
      do {
        n /= p;
        exponent++;
      } while (n % p == 0);
      factors.emplace_back(p, exponent);
    }
    return factors;
  }
  for (int64_t p : primes) {
    if (p * p > n) break;
    if (n % p != 0) continue;
    int exponent = 0;
    do {
      n /= p;
      exponent++;
    } while (n % p == 0);
    factors.emplace_back(p, exponent);
  }
  if (n > 1) factors.emplace_back(n, 1);
  return factors;
}

// tau(n): number of divisors of n
// tau(n) = prod_i (e_i + 1).
// tau(n) is odd iff n is a perfect square.
// sigma(n) = prod_i (p_i^{e_i + 1} - 1)/(p_i - 1).

// Returns every divisor of n given its prime factorization.
// Time complexity: O(tau(n)).
template<typename T>
vector<T> GenerateDivisors(const vector<pair<T, int>>& prime_factors, bool sorted = false) {
  vector<T> divisors{1};
  for (auto [p, exponent] : prime_factors) {
    int before_size = (int)divisors.size();
    for (int i = 0; i < exponent * before_size; i++) {
      divisors.push_back(divisors[i] * p);
    }
  }
  if (sorted) sort(divisors.begin(), divisors.end());
  return divisors;
}

// All primes <= 100:
//
// { 2,  3,  5,  7, 11,
//  13, 17, 19, 23, 29,
//  31, 37, 41, 43, 47,
//  53, 59, 61, 67, 71,
//  73, 79, 83, 89, 97}

// pi(n):  number of primes <= n.
// max_tau(n): largest number of divisors of any i <= n.
//
//    n   pi(n)  max_tau(n)
//   10      4           4
//  100     25          12
// 1000    168          32
// 10^4   1229          64
// 10^5   9592         128
// 10^6  78498         240

// p# = product of all primes <= p.
// 47# fits in int64_t, 53 does not.
//
//  p                       p#
//  2                        2
//  3                        6
//  5                       30
//  7                      210
// 11                    2 310
// 13                   30 030
// 17                  510 510
// 19                9 699 690
// 23              223 092 870
// 29            6 469 693 230
// 31          200 560 490 130
// 37        7 420 738 134 810
// 41      304 250 263 527 210
// 43   13 082 761 331 670 030
// 47  614 889 782 588 491 410