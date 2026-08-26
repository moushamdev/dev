// Problem Link: https://cses.fi/problemset/task/1661

#include <bits/stdc++.h>
using namespace std;

struct customHash {
    size_t operator()(uint64_t x) const {
        static const uint64_t RAND = chrono::steady_clock::now().time_since_epoch().count();
        return (x ^ RAND) * 1000000007ULL;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;

    unordered_map<long long, int, customHash> ct(n);
    ct[0]++;
    long long pref = 0;
    long long sub = 0;

    for (int i = 0; i < n; i++)
    {
        int a;
        cin >> a;

        pref += a;
        auto it = ct.find(pref - x);
        if (it != ct.end())
            sub += it->second;

        ct[pref]++;
    }

    cout << sub << '\n';
    return 0;
}
