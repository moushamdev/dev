// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=572

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("bcount.in", "r", stdin);
    freopen("bcount.out", "w", stdout);

    int N, Q;
    cin >> N >> Q;

    vector<int> holsteins(N + 1), guernseys(N + 1), jerseys(N + 1);
    for (int i = 1; i <= N; i++)
    {
        int type;
        cin >> type;

        holsteins[i] = holsteins[i - 1];
        guernseys[i] = guernseys[i - 1];
        jerseys[i] = jerseys[i - 1];

        if (type == 1)
            holsteins[i]++;
        else if (type == 2)
            guernseys[i]++;
        else
            jerseys[i]++;
    }

    for (int i = 0; i < Q; i++)
    {
        int a, b;
        cin >> a >> b;
        cout << holsteins[b] - holsteins[a-1] << ' ' << guernseys[b] - guernseys[a-1] << ' ' << jerseys[b] - jerseys[a-1] << '\n';
    }

    return 0;
}
