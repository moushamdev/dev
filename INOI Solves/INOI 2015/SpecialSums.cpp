// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/INOI1501

#include <bits/stdc++.h>
using namespace std;

#define MIN_LIM ((long long)-1e18)

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> a(N + 1), b(N + 1);
    for (int i = 1; i <= N; i++)
        cin >> a[i];
    for (int i = 1; i <= N; i++)
        cin >> b[i];

    vector<long long> pref_b(N + 1);
    for (int i = 1; i <= N; i++)
        pref_b[i] = pref_b[i - 1] + b[i];

    vector<long long> max_ij(N + 1, MIN_LIM), max_ji(N + 1, MIN_LIM);
    for (int i = 1; i <= N; i++)
    {
        max_ij[i] = max(max_ij[i - 1], a[i] - pref_b[i]);
        max_ji[i] = max(max_ji[i - 1], pref_b[i - 1] + a[i]);
    }

    long long max_val = MIN_LIM;
    for (int j = 1; j <= N; j++)
    // max_val, i < j, i > j
        max_val = max({max_val, max_ij[j-1] + a[j] + pref_b[j - 1], max_ji[j-1] + pref_b[N] - pref_b[j] + a[j], 1LL * a[j]});

        cout << max_val << '\n';
    return 0;
}
