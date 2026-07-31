// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=667

#include <bits/stdc++.h>
using namespace std;

#define ALPH_COUNT 26

struct stringHash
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

    freopen("citystate.in", "r", stdin);
    freopen("citystate.out", "w", stdout);

    int N;
    cin >> N;

    // BRUTE FORCE for example say making unordered_map of key being firts two letters and keeping a vector or unordered_map inside it won't work as it is O(N^2)
    // Flatten the structure into 1D by makign pre-state keys for example if MIAMI has state code FL then key is MIFL
    unordered_map<string, int, stringHash> store; // pre-state

    // CHECKING IF CITIES RE IN SAME STATE
    // IMPPPPPP: The only way a city can pair with something in its own state is if its own letters are already a mirror image of its state.

    unsigned long long ct = 0;
    while (N--)
    {
        string city, state_code;
        cin >> city >> state_code;

        if (city.substr(0, 2) == state_code)
            continue;

        store[city.substr(0, 2) + state_code]++;

        string code_rev = state_code + city.substr(0, 2);
        if (store.count(code_rev))
            ct += store[code_rev];
    }
    // NOTE: The pair is counted when second city appears not the first one, thus once for each pair  

    cout << ct << '\n';
    return 0;
}
