// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=739

#include <bits/stdc++.h>
using namespace std;

/*
CORE OBSERVATION:
    For fixed triple (i, j, k):
        - Each cow gives a 3-letter combination (like "ACG")
        - If ANY combination appears in BOTH spotty and plain cows -> NOT valid
        - Otherwise -> valid triple

OPTIMIZATION:
    - Instead of usin string ("ACG"), encode each combination into an integer:
        A -> 0, C -> 1, G -> 2, T -> 3
    - So a triple (a, b, c) becomes: value = a * 16 + b * 4 + c (since 4^2 = 16 and 4^1 = 4)
    - Total possile combinations = 4^3 = 64 -> we use bitset<64>

STEPS:
    1. Loop over all triples (i, j, k)
    2. Mark all spotty combinations in seen[]
    3. Check plain cows -> if any match -> invalid
    4. Count valid triples
*/

inline int encode(char c)
{
    if (c == 'A')
        return 0;
    else if (c == 'C')
        return 1;
    else if (c == 'G')
        return 2;
    else
        return 3;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("cownomics.in", "r", stdin);
    freopen("cownomics.out", "w", stdout);

    int N, M;
    cin >> N >> M;

    vector<string> spotty(N), plain(N);
    for (string &s : spotty)
        cin >> s;
    for (string &s : plain)
        cin >> s;

    int ans = 0;
    for (int i = 0; i < M; i++)
        for (int j = i + 1; j < M; j++)
            for (int k = j + 1; k < M; k++)
            {
                bitset<64> seen;
                for (int n = 0; n < N; n++)
                {
                    char a = spotty[n][i], b = spotty[n][j], c = spotty[n][k];
                    int x = encode(a), y = encode(b), z = encode(c);

                    int val = x * 16 + y * 4 + z;
                    seen[val] = true;
                }

                bool valid = true;
                for (int n = 0; n < N; n++)
                {
                    char a = plain[n][i], b = plain[n][j], c = plain[n][k];
                    int x = encode(a), y = encode(b), z = encode(c);

                    int val = x * 16 + y * 4 + z;
                    if (seen[val])
                    {
                        valid = false;
                        break;
                    }
                }

                if (valid)
                    ans++;
            }

    cout << ans << '\n';
    return 0;
}
