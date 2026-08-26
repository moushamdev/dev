#include <bits/stdc++.h>
using namespace std;

// Vector + Sort is more efficient so use it in offline cases, use multiset only for online cases
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("haybales.in", "r", stdin);
    freopen("haybales.out", "w", stdout);

    int N, Q;
    cin >> N >> Q;

    vector<int> arr(N);
    for (int &elt : arr)
        cin >> elt;
    sort(arr.begin(), arr.end());

    vector<pair<int, int>> queries(Q);
    for (auto &elt : queries)
        cin >> elt.first >> elt.second;

    for (auto &elt : queries)
    {
        auto it_first = lower_bound(arr.begin(), arr.end(), elt.first);
        auto it_second = upper_bound(arr.begin(), arr.end(), elt.second);
        cout << distance(it_first, it_second) << '\n';
    }

    return 0;
}
