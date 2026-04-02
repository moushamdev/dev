// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=963

#include <bits/stdc++.h>
using namespace std;

#define precomputation_approach

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("gymnastics.in", "r", stdin);
    freopen("gymnastics.out", "w", stdout);

    int K, N;
    cin >> K >> N;

#ifdef brute_force // redundant find function

    if (N < 1)
    {
        cout << "0\n";
        return 0;
    }

    vector<vector<int>> rankings(K, vector<int>(N)); // cow no. is 1-based
    for (int i = 0; i < K; i++)
        for (int j = 0; j < N; j++)
            cin >> rankings[i][j];

    int count = 0;
    for (int i = 1; i <= N; i++)
        for (int j = i + 1; j <= N; j++)
        {
            bool i_j = true, j_i = true;

            for (int k = 0; k < K; k++)
            {
                if (i_j == true && find(rankings[k].begin(), rankings[k].end(), i) > find(rankings[k].begin(), rankings[k].end(), j))
                    i_j = false;
                else if (j_i == true && find(rankings[k].begin(), rankings[k].end(), i) < find(rankings[k].begin(), rankings[k].end(), j))
                    j_i = false;

                if (!i_j && !j_i)
                    break;
            }

            if (i_j || j_i)
                count++;
        }

    cout << count << '\n';

#endif

#ifdef precomputation_approach // optimal approach

    vector<vector<int>> pos(K, vector<int>(N)); // pos[k][cow] = index of cow in kth list
    for (int i = 0; i < K; i++)
        for (int j = 0; j < N; j++)
        {
            int cow;
            cin >> cow;
            cow--; // cow no. is 0-indexed

            pos[i][cow] = j;
        }

    int count = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) // since we have constant O(1) to find who ranks better we can fix direction and thus iterate over all ordered pairs (a, b)
        {
            if (i == j) // IMP: SKIP SELF PAIRS
                continue;

            bool consistent = true;

            for (int k = 0; k < K; k++)
                if (pos[k][i] > pos[k][j])
                {
                    consistent = false;
                    break;
                }

            if (consistent)
                count++;
        }

    cout << count << '\n';

#endif

    return 0;
}
