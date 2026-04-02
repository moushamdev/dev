// Problem Link: https://cses.fi/problemset/task/1687

#include <bits/stdc++.h>
using namespace std;

/*
BINARY JUMPING/LIFTING involves finding the kth ancestor node
We go from linear to logarithmic time complexity per query (after some precomputation)

IMP: For going to logarithmic time complexity there are basically 2 ways in any general problem statment -
        1. Divide by k repeatedly to get log base k -> e.g. binary search
        2. Divide number into powers of k (base k numebr system representation) -> e.g. binary lifting

So there are two things we do for binary lifting:
    1. Somehow precompute values for jumps of powers of 2
    2. Then we express any input into sum of powers of 2
*/

class BinaryLifting
{
public:
    int n; // no. of nodes in the tree
    int LOG; // max. power such that 2^LOG >= n
    vector<vector<int>> up; // 1-indexed

    BinaryLifting(int n) : n(n)
    {
        LOG = 0;
        while ((1 << LOG) <= n) LOG++;

        up.assign(n + 1, vector<int>(LOG, -1));
    }

    // Must be called after setting up[v][0] for all v -> i.e. after storing immediate parents
    void build()
    {
        for (int j = 1; j < LOG; j++)
            for (int v = 1; v <= n; v++)
            {
                int p = up[v][j-1]; // p = 2^(j-1)-th ancestor of v

                if (p == -1)
                    up[v][j] = -1;
                else
                    up[v][j] = up[p][j-1];
            }
    }

    int jump(int v, int k)
    {
        for (int j = 0; j < LOG; j++)
            // If j-th bit of k set
            if (k & (1 << j))
            {
                // jump 2 ^ j steps up
                v = up[v][j];

                // If we moved past the root, stop early
                if (v == -1)
                    break;
            }

        // final node after all jumps (or -1 of nonexistent)
        return v;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    BinaryLifting bl(n);

    bl.up[1][0] = -1;
    for (int i = 2; i <= n; i++)
        cin >> bl.up[i][0];

    bl.build();

    while (q--)
    {
        int x, k;
        cin >> x >> k;

        cout << bl.jump(x, k) << '\n';
    }

    return 0;
}
