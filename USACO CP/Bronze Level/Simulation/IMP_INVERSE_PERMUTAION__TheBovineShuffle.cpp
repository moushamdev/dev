// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=760

#include <bits/stdc++.h>
using namespace std;

#define COUNTER 3

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("shuffle.in", "r", stdin);
    freopen("shuffle.out", "w", stdout);

    int N;
    cin >> N;

    vector<int> shuffle(N), reverse_shuffle(N);
    for (int &s : shuffle)
        cin >> s;
    for (int i = 0; i < N; i++)
        reverse_shuffle[shuffle[i] - 1] = i;

    vector<string> ids(N);
    for (string &id : ids)
        cin >> id;

    for (int ct = 0; ct < COUNTER; ct++)
    {
        int i = 0;
        vector<string> prev(N);
        for (int i = 0; i < N; ++i)
            // IMP: swap(ids[0], ids[reverse_shuffle[i]]); -> THIS FOLLOWS ONLY ONE CYCLE STARTING FROM INDEX 0 SO NOT GOOD APPROACH
            prev[reverse_shuffle[i]] = ids[i];
        ids.swap(prev);
    }

    for (int i = 0; i < N; i++)
        cout << ids[i] << '\n';

    return 0;
}
