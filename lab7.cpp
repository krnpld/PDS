#include <iostream>
#include <vector>
#include <unordered_map>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <windows.h>

using namespace std;
using namespace std::chrono;

using u64 = unsigned long long;

struct BenchResult {
    u64 result;
    u64 multiplications;
    double elapsedUs;
};

u64 mulMod(u64 a, u64 b, u64 mod, u64& multCounter) {
    u64 res = 0;
    a %= mod;
    while (b > 0) {
        if (b & 1ULL) {
            res = (res + a) % mod;
        }
        a = (a + a) % mod;
        b >>= 1ULL;
    }
    multCounter++;
    return res;
}

BenchResult modPowNaive(u64 a, u64 x, u64 p) {
    u64 mults = 0;
    auto start = high_resolution_clock::now();

    u64 y = 1 % p;
    for (u64 i = 0; i < x; ++i) {
        y = mulMod(y, a, p, mults);
    }

    auto end = high_resolution_clock::now();
    double us = duration<double, micro>(end - start).count();
    return {y, mults, us};
}

BenchResult modPowFast(u64 a, u64 x, u64 p) {
    u64 mults = 0;
    auto start = high_resolution_clock::now();

    u64 y = 1 % p;
    u64 s = a % p;
    while (x > 0) {
        if (x & 1ULL) {
            y = mulMod(y, s, p, mults);
        }
        s = mulMod(s, s, p, mults);
        x >>= 1ULL;
    }

    auto end = high_resolution_clock::now();
    double us = duration<double, micro>(end - start).count();
    return {y, mults, us};
}

BenchResult discreteLogBruteForce(u64 a, u64 y, u64 p) {
    u64 mults = 0;
    auto start = high_resolution_clock::now();

    u64 cur = 1 % p;
    u64 found = 0;
    bool ok = false;

    for (u64 x = 0; x < p; ++x) {
        if (cur == y % p) {
            found = x;
            ok = true;
            break;
        }
        cur = mulMod(cur, a, p, mults);
    }

    auto end = high_resolution_clock::now();
    double us = duration<double, micro>(end - start).count();
    return {ok ? found : 0, mults, us};
}

BenchResult discreteLogBabyGiant(u64 a, u64 y, u64 p) {
    u64 mults = 0;
    auto start = high_resolution_clock::now();

    u64 m = static_cast<u64>(ceil(sqrt(static_cast<long double>(p))));
    if (m == 0) m = 1;

    unordered_map<u64, u64> babySteps;
    babySteps.reserve(static_cast<size_t>(m) * 2);

    u64 cur = y % p;
    for (u64 j = 0; j < m; ++j) {
        babySteps[cur] = j;
        cur = mulMod(cur, a, p, mults);
    }

    u64 factor = 1 % p;
    u64 baseA = a % p;
    for (u64 k = 0; k < m; ++k) {
        factor = mulMod(factor, baseA, p, mults);
    }

    u64 giant = 1 % p;
    u64 found = 0;
    bool ok = false;

    for (u64 i = 1; i <= m + 1; ++i) {
        giant = mulMod(giant, factor, p, mults);
        auto it = babySteps.find(giant);
        if (it != babySteps.end()) {
            u64 j = it->second;
            if (i * m >= j) {
                found = i * m - j;
                ok = true;
                break;
            }
        }
    }

    auto end = high_resolution_clock::now();
    double us = duration<double, micro>(end - start).count();
    return {ok ? found : 0, mults, us};
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    u64 basePow = 3;
    u64 modPow = 1000000007ULL;
    vector<u64> exponents = {100, 1000, 10000, 100000, 1000000};

    cout << "--- Возведение в степень (a = " << basePow << ", p = " << modPow << ") ---" << endl;
    cout << left
         << setw(12) << "Степень x"
         << setw(18) << "   Наивн. умн."
         << setw(16) << "       Наивн. (мкс)"
         << setw(18) << "    Быстр. умн."
         << setw(16) << "       Быстр. (мкс)" << endl;

    for (u64 x : exponents) {
        BenchResult rNaive = modPowNaive(basePow, x, modPow);
        BenchResult rFast = modPowFast(basePow, x, modPow);

        cout << left
             << setw(12) << x
             << setw(18) << rNaive.multiplications
             << setw(16) << fixed << setprecision(2) << rNaive.elapsedUs
             << setw(18) << rFast.multiplications
             << setw(16) << fixed << setprecision(2) << rFast.elapsedUs << endl;
    }

    vector<u64> primes = {1009ULL, 10007ULL, 100003ULL, 1000003ULL};
    u64 a = 5ULL;

    cout << "\n--- Дискретное логарифмирование (a = " << a << ") ---" << endl;
    cout << left
         << setw(12) << "Модуль p"
         << setw(10) << "    Найден x"
         << setw(18) << "  Перебор умн."
         << setw(16) << "      Перебор (мкс)"
         << setw(18) << "   Шэнкс умн."
         << setw(16) << "        Шэнкс (мкс)" << endl;

    for (u64 p : primes) {
        u64 secretX = p / 2;
        u64 y = modPowFast(a, secretX, p).result;

        BenchResult rBrute = discreteLogBruteForce(a, y, p);
        BenchResult rShanks = discreteLogBabyGiant(a, y, p);

        cout << left
             << setw(12) << p
             << setw(10) << rShanks.result
             << setw(18) << rBrute.multiplications
             << setw(16) << fixed << setprecision(2) << rBrute.elapsedUs
             << setw(18) << rShanks.multiplications
             << setw(16) << fixed << setprecision(2) << rShanks.elapsedUs << endl;
    }

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}