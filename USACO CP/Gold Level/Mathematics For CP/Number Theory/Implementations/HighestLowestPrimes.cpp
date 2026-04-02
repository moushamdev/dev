// Given n queries each query is a number num, s.t. num <= 1e7, find its highest and lowest prime factor

#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN((int)1e7 + 1);
int lpf[MAXN];
int hpf[MAXN];

void sieve()
{
    for (int i = 2; i < MAXN; i++)
    {
        if (lpf[i] == 0)
        {
            lpf[i] = i;
            hpf[i] = i;
            for (long long j = 1LL * i * i; j < MAXN; j+= i)
            {
                if (lpf[j] == 0)
                    lpf[j] = i;
                hpf[j] = i;
            }
        }
    }
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    if (n < 1)
        return 0;

    sieve();

    while (n--)
    {
        int elt;
        cin >> elt;

        if (elt <= 1)
            cout << "Invalid";
        else
            cout << "Hi: " << hpf[elt] << "\nLo: " << lpf[elt] << '\n';
    }

    return 0;
}
