// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1275

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    string breed;
    breed.reserve(N);
    cin >> breed;

    int minG = -1, maxG = -1, minH = -1, maxH = -1;
    for (int i = 0; i < N; i++)
        if (breed[i] == 'G')
            minG = (minG == -1) ? i : minG, maxG = max(maxG, i);
        else
            minH = (minH == -1) ? i : minH, maxH = max(maxH, i);

    vector<int> Ei(N);
    for (int &e : Ei)
    {
        cin >> e;
        e--;
    }

    int ct = 0;

    if (((Ei[minG] >= maxG) && ((Ei[minH] >= maxH) || ((minH < minG) && (Ei[minH] >= minG))))
        || ((Ei[minH] >= maxH) && ((Ei[minG] >= maxG) || ((minG < minH) && (Ei[minG] >= minH)))))
        ct++;

    if (Ei[minH] >= maxH)
        for (int i = minG + 1; i <= min(maxG, minH); i++)
            if ((breed[i] == 'G') && (Ei[i] >= minH))
                ct++;

    if (Ei[minG] >= maxG)
        for (int i = minH + 1; i <= min(maxH, minG); i++)
            if ((breed[i] == 'H') && (Ei[i] >= minG))
                ct++;

    cout << ct << '\n';
    return 0;
}
