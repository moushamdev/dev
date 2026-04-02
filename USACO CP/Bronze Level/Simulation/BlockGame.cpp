// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=664

#include <bits/stdc++.h>
using namespace std;

#define ALPHABET_SIZE 26
#define SIDES 2

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("blocks.in", "r", stdin);
    freopen("blocks.out", "w", stdout);

    int N;
    cin >> N;

    vector<array<string, SIDES>> boards(N);
    for (auto &[u, d] : boards)
        cin >> u >> d;

    vector<array<int, ALPHABET_SIZE>> details(N, array<int, ALPHABET_SIZE>{});
    for (int i = 0; i < N; i++)
    {
        for (int ct = 0; ct < SIDES; ct++)
        {
            array<int, ALPHABET_SIZE> count{}; // set everything to 0 in std::array by {}
            for (const char &c : boards[i][ct])
                count[c - 'a']++;

            for (int j = 0; j < ALPHABET_SIZE; j++)
                details[i][j] = max(count[j], details[i][j]);
        }
    }

    for (int i = 0; i < ALPHABET_SIZE; i++)
    {
        int ct = 0;
        for (int j = 0; j < N; j++)
            ct += details[j][i];

        cout << ct << '\n';
    }
    return 0;
}
