// Problem is that give a number n and follows n lines each with a number, we need to check if each of the number is prime where n <= 1e7 and each number is also <= 1e7

#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_LIM((int)1e7);
bitset<MAX_LIM + 1> bs; // automatically false i.e. 0 initialized unless used as bs{...}
// bs[i] = 0 means prime and not prime otherwise

#define solution_n

#ifdef solution_nlogn

void form()
{
    bs[0] = bs[1] = 1;

    for (int i = 2; i <= MAX_LIM; i++)
        if (!bs[i])
            for (int j = 2 * i; j <= MAX_LIM; j += i)
                bs[j] = 1;
}

#endif

#ifdef solution_nloglogn

void form()
{
    bs[0] = bs[1] = 1;
    bs[2] = 0;

    // mark all even numbers > 2
    for (int i = 4; i <= MAX_LIM; i += 2)
        bs[i] = 1;

    for (int i = 3; 1LL * i * i <= MAX_LIM; i += 2)
        if (!bs[i])
            for (int j = i * i; j <= MAX_LIM; j += 2 * i)
                bs[j] = 1;
}

#endif

#ifdef solution_n

vector<int> primes;
int spf[MAX_LIM + 1]; // smallest prime factor

void form()
{
    bs[0] = bs[1] = 1;

    // handle 2 separately
    primes.push_back(2);
    spf[2] = 2;

    // mark all even numbers > 2 as composite
    for (int i = 4; i <= MAX_LIM; i += 2)
    {
        bs[i] = 1;
        spf[i] = 2;
    }

    // process only odd numbers
    for (int i = 3; i <= MAX_LIM; i += 2)
    {
        if (spf[i] == 0)
        {
            spf[i] = i;
            primes.push_back(i);
        }

        for (int p : primes)
        {
            if (p == 2)
                continue; // skip even multiples

            long long x = 1LL * i * p;
            if (x > MAX_LIM || p > spf[i])
                break;

            spf[x] = p;
            bs[x] = 1;
        }
    }
}

#endif

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    if (n)
        form();

    while (n--)
    {
        int elt;
        cin >> elt;
        cout << elt;
        if (bs[elt])
            cout << " is not prime\n";
        else
            cout << " is prime\n";
    }

    return 0;
}
