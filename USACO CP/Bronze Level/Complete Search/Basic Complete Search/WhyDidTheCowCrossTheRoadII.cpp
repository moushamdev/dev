// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=712

#include <bits/stdc++.h>
using namespace std;

/*
We are given a string of length 52 where each letter appears exactly twice.
Each letter represents a cow's entry and exit pt. on a circle.

For a cow c:
    c1 = first occurrence index
    c2 = second occurrence index
For another cow x:
    x1 = first occurrence
    x2 = second occurrence

They cross iff:
c1 < x1 < c2 < x2     OR     x1 < c1 < x2 < c2

First time:
    1. Make it active
    2. store index

Second time:
    1. Now interval [c1, c2] is complete
    2. for every other cow x: If x is active -> we have seen x1 but not x2, and x1 > c1 means x started inside c => crossing then mark c inactive
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("circlecross.in", "r", stdin);
    freopen("circlecross.out", "w", stdout);

    string s;
    cin >> s;

    vector<int> first(26, -1); // first[i] = index of FIRST occurence of cow ('A' + i)
    bitset<26> active;         // active[i] tells if the cow is active

    int ans = 0; // ans = total no. of crossing pairs

    for (int i = 0; i < 52; i++)
    {
        int c = s[i] - 'A';

        if (!active[c])
        {
            active[c] = true;
            first[c] = i;
        }
        else
        {
            for (int x = 0; x < 26; x++)
                if (active[x] && first[x] > first[c])
                    ans++;
            active[c] = false;
        }
    }

    cout << ans << '\n';
    return 0;
}
