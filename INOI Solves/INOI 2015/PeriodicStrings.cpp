// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/INOI1502

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    // Divisors
    vector<vector<int>> divisors(N + 1);
    for (int i = 1; i <= N; i++)
        for (int j = 2, end = N / i; j <= end; j++) // proper divisors
            divisors[j * i].emplace_back(i);

    // 1 << d precomputation
    vector<int> pow2(N + 1, 1);
    for (int i = 1; i <= N; i++)
        pow2[i] = (pow2[i - 1] * (2 % M)) % M;

    vector<int> pd_strings(N + 1);
    for (int i = 2; i <= N; i++)
        for (const int &d : divisors[i])
        {
            pd_strings[i] += (pow2[d] - pd_strings[d]) % M;
            pd_strings[i] %= M;
        }

    cout << ((pow2[N] - pd_strings[N]) + M) % M << '\n';

    return 0;
}
