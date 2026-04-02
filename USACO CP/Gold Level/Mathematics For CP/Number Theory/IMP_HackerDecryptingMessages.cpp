// Problem Link: https://www.hackerearth.com/practice/math/number-theory/basic-number-theory-2/practice-problems/algorithm/hacker-with-prime-bebe28ac/

#include <bits/stdc++.h>
using namespace std;

/*
IDEA CONCEPT:
   - We have a function which takes an integer and returns array of its distinct prime factors
   - We have an array which we precompute, it stores lowest prime factor of each of all the numbers
   - We have 2 bitset,
     One is hsh where if hsh[i] is set then i is a number in the array and unset otherwise
     And the other bitset is canRemove where canRemove[i] is set iff we can remove that number using a single element of the array, we also make this precomputed
   - For each query get the vector of its distinct primes and then iterate over them, at once take 2 primes not necesarily distinct (may be same only if power of that prime factor in the prime factorization is atleast 2), and the rest need to be removed so check canRemove if they can be removed
*/

constexpr int MAXN((int)1e6 + 1);
int lpf[MAXN];          // Lowest prime factor
bitset<MAXN> hsh;       // If hsh[i] = 0 then the input array doesn't have i otherwise does
bitset<MAXN> canRemove; // If canRemove[i]

vector<int> distinctPF(int x)
{
    vector<int> ans;
    while (x > 1)
    {
        int pf = lpf[x];
        while (x % pf == 0)
            x /= pf;
        ans.emplace_back(pf);
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    for (int i = 0; i < N; i++)
    {
        int elt;
        cin >> elt;
        hsh.set(elt);
    }

    // Build LPF
    for (int i = 2; i < MAXN; i++)
    {
        if (lpf[i] == 0)
            for (int j = i; j < MAXN; j += i)
                if (lpf[j] == 0)
                    lpf[j] = i;
    }

    // Build canRemove
    for (int i = 2; i < MAXN; i++)
        if (hsh[i])
            for (long long j = i; j < MAXN; j *= i)
                canRemove.set(j);

    // Process queries
    while (Q--)
    {
        int X;
        cin >> X;

        vector<int> pf = distinctPF(X);
        bool isPossible = false;

        for (int i = 0, len = pf.size(); i < len; i++)
        {
            for (int j = i; j < len; j++)
            {
                // We have two primes pf[i], pf[j]
                int product = pf[i] * pf[j];

                if (i == j && X % product != 0)
                    continue; // Skip if same prime choosen but actual number has only one power

                int toRemove = X / product;
                if (toRemove == 1 || canRemove[toRemove])
                {
                    isPossible = true;
                    break;
                }
            }
            if (isPossible)
                break;
        }
        cout << (isPossible ? "YES\n" : "NO\n");
    }

    return 0;
}

/*
1. IMP: hash exists in std namespace so don't use hash as name of a variable
2. Use long long iterator while having j *= i like when iterator increases exponentially or so
*/

/*
NOTE - IDEA CONCEPT IF WE COULD DIVIDE BY NOT JUST ANY ONE NUMBER OF THE ARRAY BUT MULTIPLE TOO:
   - We have a number X, we are allowed to divide X by any number from the array, but to NOTE after all possible divisions only prime powers in X reduce
   - Focus on only one prime, suppose in the array, one number has 2 powers of 2, another no power, another 4 powers and another 6, so when I divide a certain query by any number of the arr, the reovable amount is multiples of gcd(2, 4, 6) = 2
   - If a prime never appears in the array you can never remove it at all
   - then we maintain a variable leftover.... For each prime we divide by g[p] as much possible and if leftover power is > 2 then ans is NO or else go on to other primes, ultimately if leftover == 2 then ans is YES..... Note that even if leftover is 0, 1 we need to check if we can make it 2 by not removing some of the prime powers
*/
