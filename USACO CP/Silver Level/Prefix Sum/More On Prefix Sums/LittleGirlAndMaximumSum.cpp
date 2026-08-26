// Problem Link: https://codeforces.com/contest/276/problem/C

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> array_elts(n);
    for (int &elt : array_elts)
        cin >> elt;
    sort(array_elts.begin(), array_elts.end());

    vector<int> queries(n + 1);
    for (int i = 0; i < q; i++)
    {
        int l, r;
        cin >> l >> r;
        l--, r--;

        queries[l]++;
        queries[r + 1]--;
    }
    for (int i = 1; i <= n; i++)
        queries[i] += queries[i - 1];
    sort(queries.begin(), queries.end() - 1);

    long long res = 0;
    for (int i = 0; i < n; i++)
        res += 1LL * array_elts[i] * queries[i];

    cout << res << '\n';
    return 0;
}
