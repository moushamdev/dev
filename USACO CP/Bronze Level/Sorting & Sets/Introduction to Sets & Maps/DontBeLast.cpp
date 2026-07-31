// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=687

#include <bits/stdc++.h>
using namespace std;

#define NUM_COWS 7

struct StringHash
{
    size_t operator()(const string &s) const
    {
        static const size_t RAND = chrono::steady_clock::now().time_since_epoch().count();
        return hash<string>{}(s) ^ RAND;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("notlast.in", "r", stdin);
    freopen("notlast.out", "w", stdout);

    int N;
    cin >> N;

    unordered_map<string, int, StringHash> log = {
        {"Bessie", {}},
        {"Elsie", {}},
        {"Daisy", {}},
        {"Gertie", {}},
        {"Annabelle", {}},
        {"Maggie", {}},
        {"Henrietta", {}}};

    while (N--)
    {
        string cow;
        int amt;
        cin >> cow >> amt;

        log[cow] += amt;
    }

    int min1 = INT_MAX;
    string min1_cow;
    int min2 = INT_MAX;
    string min2_cow;
    for (const auto &[k, v] : log)
    {
        if (v > min1 && (v < min2))
            min2 = v, min2_cow = k;
        else if (v < min1)
            min2 = min1, min1 = v, min2_cow = min1_cow, min1_cow = k;
    }

    if (min2 != INT_MAX)
    {
        int ct = 0;
        for (const auto &[k, v] : log)
            if (min2 == v)
                ct++;

        if (ct > 1)
            cout << "Tie\n";
        else
            cout << min2_cow;
    }
    else
        cout << "Tie\n";

    return 0;
}
