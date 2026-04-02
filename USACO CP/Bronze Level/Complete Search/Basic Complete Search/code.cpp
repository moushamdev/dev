// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=736

#include <bits/stdc++.h>
using namespace std;

/*
A -> 0
C -> 1
G -> 2
T -> 3
*/
inline void process(vector<bitset<4>> &type, int M)
{
    for (int m = 0; m < M; m++)
    {
        char c;
        cin >> c;

        switch (c)
        {
        case 'A':
            type[m][0] = 1;
            break;
        case 'C':
            type[m][1] = 1;
            break;
        case 'G':
            type[m][2] = 1;
            break;
        case 'T':
            type[m][3] = 1;
            break;
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("cownomics.in", "r", stdin);
    freopen("cownomics.out", "w", stdout);

    int N, M;
    cin >> N >> M;

    vector<bitset<4>> spotty(M), plain(M);

    for (int i = 0; i < N; i++)
        process(spotty, M);

    for (int i = 0; i < N; i++)
        process(plain, M);

    int count = 0;
    for (int i = 0; i < M; i++)
    {
        bool working = true;

        for (int j = 0; j < 4; j++)
            if (spotty[i][j] && plain[i][j])
            {
                working = false;
                break;
            }

        if (working)
            count++;
    }

    cout << count << '\n';
    return 0;
}
