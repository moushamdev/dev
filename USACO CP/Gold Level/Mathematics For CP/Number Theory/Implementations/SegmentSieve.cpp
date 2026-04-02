#include <bits/stdc++.h>
using namespace std;

vector<int> primes;

void sieve_small(int limit)
{
    vector<bool> is_comp(limit + 1, false);

    for (int i = 2; i <= limit; i++)
    {
        if (!is_comp[i])
        {
            primes.push_back(i);
            if (1LL * i * i <= limit)
                for (int j = i * i; j <= limit; j += i)
                    is_comp[j] = true;
        }
    }
}

vector<bool> segment;

void segmented_sieve(long long L, long long R)
{
    segment.assign(R - L + 1, true);

    if (L == 1)
        segment[0] = false;

    for (int p : primes)
    {
        if (1LL * p * p > R)
            break;

        long long start = max(
            1LL * p * p,
            ((L + p - 1) / p) * p
        );

        for (long long x = start; x <= R; x += p)
            segment[x - L] = false;
    }
}
