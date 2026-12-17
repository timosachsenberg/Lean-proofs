// Independent checks for the two finite computations in the Apéry proof.
// Build with c++ -std=c++17 -O3 verify_finite.cpp -o verify_finite
// No input, precomputed masks, arbitrary-precision library or floating point.
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>

using U = std::uint64_t;
constexpr U limit = U{1} << 36;
constexpr int last_prime = 109;
constexpr U N = 100000;

bool prime(int p) {
    for (int d = 2; d * d <= p; ++d)
        if (p % d == 0) return false;
    return p >= 2;
}

// At residue a, some reciprocal digit polynomial must vanish at -a.
// Pascal's rule also computes binom(d+k,k) correctly when d+k >= p.
std::vector<int> allowed(int p) {
    int C[2 * last_prime][2 * last_prime] = {};
    for (int j = 0; j < 2 * p; ++j) {
        C[j][0] = 1;
        for (int k = 1; k <= j; ++k)
            C[j][k] = (C[j-1][k-1] + C[j-1][k]) % p;
    }
    std::vector<int> ok(p);
    for (int a = 0; a < p; ++a) {
        for (int d = 0; d < p; ++d) {
            int value = 0;
            for (int k = 0; k <= d; ++k) {
                int B = C[d][k] * C[d+k][k] % p;
                value = ((p-a) * value + B * B) % p;
            }
            if (value == 0) {
                ok[a] = 1;
                break;
            }
        }
    }
    return ok;
}

using Tables = std::vector<std::vector<int>>;

// The progression base + j*step already passes each earlier prime.
// Split j by its next residue modulo p. When step >= limit only base
// can occur. The largest product step*p used to split is < 109*2^36.
void sieve(const Tables& tables, std::size_t i, U base, U step,
           std::vector<U>& hits) {
    if (step >= limit) {
        for (; i < tables.size(); ++i)
            if (!tables[i][base % tables[i].size()]) return;
        hits.push_back(base);
        return;
    }
    const auto& ok = tables.at(i);  // Product of the primes exceeds limit.
    const U next = step * ok.size();
    for (U b = base; b < limit && b < base + next; b += step)
        if (ok[b % ok.size()]) sieve(tables, i+1, b, next, hits);
}

// Include every odd q >= 3 with q^r | 2n+1-2r for some r >= 2 and
// q not dividing 2r-2. The quotient is odd, so n starts at (q^r+2r-1)/2
// and increases by q^r. Even non-prime-powers q may enter this bound.
bool windows() {
    constexpr U cap = U{1} << 27;
    std::vector<U> z(N+1, 1);
    for (U q = 3; q*q <= 2*N; q += 2) {
        for (U r = 2, v = q*q; v <= 2*N; ++r, v *= q) {
            if ((2*r-2) % q == 0) continue;
            for (U n = (v+2*r-1)/2; n <= N; n += v) {
                // Both inputs are below cap. Fail before any further growth.
                z[n] = std::lcm(z[n], q);
                if (z[n] >= cap) return false;
            }
        }
    }
    U maximum = 0, index = 0;
    for (U n = 2; n <= N; ++n) {
        const U bound = (2*n-1) * z[n];
        if (bound > maximum) {
            maximum = bound;
            index = n;
        }
    }
    std::cout << "max (2n-1) z(n) = " << maximum << " at n = " << index
              << ", z(n) = " << z[index] << '\n';
    return maximum < cap;
}

int main() {
    Tables tables;
    for (int p = 3; p <= last_prime; p += 2)
        if (prime(p)) tables.push_back(allowed(p));

    std::vector<U> hits;
    sieve(tables, 0, 2, 4, hits);
    sieve(tables, 0, 4, 16, hits);
    std::cout << "digit sieve survivors";
    for (U b : hits) std::cout << ' ' << b;
    std::cout << '\n';
    if (hits != std::vector<U>{4} || !windows()) {
        std::cerr << "finite check failed\n";
        return 1;
    }
    std::cout << "both checks passed\n";
}
