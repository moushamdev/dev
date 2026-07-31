// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=964

#include <bits/stdc++.h>
using namespace std;

struct StringHash
{
    size_t operator()(string_view s) const
    {
        static const size_t RAND = chrono::steady_clock::now().time_since_epoch().count();
        return hash<string_view>{}(s) ^ RAND;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("whereami.in", "r", stdin);
    freopen("whereami.out", "w", stdout);

    int N;
    cin >> N;

    string seq(N, ' ');
    cin >> seq;
    string_view seq_v = seq;

    unordered_map<string_view, int, StringHash> pre_comp;
    pre_comp.reserve(N * N);

    for (int k = 1; k <= N; k++)
    {
        for (int l = 0, end = N - k + 1; l < end; l++)
            if (pre_comp.count(seq_v.substr(l, k)))
                goto label;
            else
                pre_comp[seq_v.substr(l, k)]++;

        cout << k << '\n';
        break;
    label:;
    }

    return 0;
}
