#include <bits/stdc++.h>
using namespace std;

static inline unsigned long long sum_proper_divisors(unsigned long long n) {
    if (n <= 1) return 0ULL;
    unsigned long long m = n;
    __int128 total = 1; // sum of divisors starts at 1

    // factor 2
    if ((m & 1ULL) == 0ULL) {
        unsigned long long p_pow = 1;
        __int128 term_sum = 1; // 1 + 2 + 4 + ...
        while ((m & 1ULL) == 0ULL) {
            m >>= 1;
            p_pow <<= 1; // multiply by 2
            term_sum += p_pow;
        }
        total *= term_sum;
    }

    // factor odd primes
    for (unsigned long long p = 3; p * p <= m; p += 2) {
        if (m % p == 0ULL) {
            unsigned long long p_pow = 1;
            __int128 term_sum = 1;
            do {
                m /= p;
                p_pow *= p;
                term_sum += p_pow;
            } while (m % p == 0ULL);
            total *= term_sum;
        }
    }

    // remaining prime factor
    if (m > 1ULL) {
        total *= (__int128)(1 + m);
    }

    unsigned long long sum_divisors = (unsigned long long)total; // fits in 64-bit for n <= 1e12
    unsigned long long sum_proper = sum_divisors - n;
    return sum_proper;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    if (!(cin >> m)) return 0;
    for (int i = 0; i < m; ++i) {
        unsigned long long n; cin >> n;
        unsigned long long s = sum_proper_divisors(n);
        cout << (s == n ? 1 : 0) << "\n";
    }
    return 0;
}
