// Problem Link: https://codeforces.com/contest/1808/problem/B

#include <bits/stdc++.h>
using namespace std;

#define SOLUTION_DirectContribution

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
    {
        int n, m;
        cin >> n >> m;

        vector<vector<int>> cards(m, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                cin >> cards[j][i];

        unsigned long long res = 0;

#ifdef SOLUTION_BruteForce

        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                for (int M = 0; M < m; M++)
                    res += abs(cards[i][M] - cards[j][M]);

#endif

/*
Note that absolute difference depends on col k, i.e. elts of col 1 have no effect on differences in col 2 so since addition is commutative so we can sum each column first
i.e. we translate the probelm from "Find sum of all absolute differences of all m numbers of each pair of cards"
                                to "For each column (there are m columns), we have n cards, i.e. basiclaly for each column we have an array of n integers and we need sum of absolute differences of all the pairs of integers possible"

NOTE: Here columns basically mean n rows of each card and m columns of each number of each card tho in the problem we take input in reverse order i.e. m rows of each number and n columns of each card to transverse and sort easily and work in the efficient approaches
*/

/*
First sort arr

Say arr = {2, 5, 8, 9}
Then we have the differences
    for num = 2 -> null
    for num = 5 -> (5-2)
    for num = 8 -> (8 - 2) + (8 - 5)
    for num = 9 -> (9 - 2) + (9 - 5) + (9 - 8)
See that for each num we add it index times and subtract all elements before it once

Clearly for the sorted array we don't even need the concept of absolute value anymore

For Sum of the whole column of n integers we take sum of j = 0 to j < n of:
    j . arr[j] - Prefix_sum[j-1]
*/
#ifdef SOLUTION_PrefixSum

        for (int i = 0; i < m; i++)
        {
            sort(cards[i].begin(), cards[i].end());

            vector<unsigned long long> psum(n + 1);
            for (int j = 0; j < n; j++)
                psum[j + 1] = psum[j] + cards[i][j];

            for (int j = 0; j < n; j++)
                res += 1LL * j * cards[i][j] - psum[j];
        }

#endif

/*
We sort the array

Say arr = {2, 5, 8, 9}
We have total sum,
    S = (5 - 2) + (8 - 2) + (8 - 5) + (9 - 2) + (9 - 5) + (9 - 8)
ELEMENT     INDEX (i)          TIMES ADDED (+)          TIMES SUBTRACTED (-)          NET COEFFICIENT
2            i = 0         0 (0 elements smaller)      3 (3 elements smaller)           0 - 3 = -3
5            i = 1         1 (1 elements smaller)      2 (2 elements smaller)           1 - 2 = -1
8            i = 2         2 (2 elements smaller)      1 (1 elements smaller)           2 - 1 = +1
9            i = 3         3 (3 elements smaller)      0 (0 elements smaller)           3 - 0 = +3

Net contribution of element with 0-indexed index i is: elt * (i - (n - 1 - i)) = elt * (2i - n + 1)
*/
#ifdef SOLUTION_DirectContribution

        for (int i = 0; i < m; i++)
        {
            sort(cards[i].begin(), cards[i].end());

            for (int j = 0; j < n; j++)
                res += 1LL * ((j << 1) - n + 1) * cards[i][j];
        }

#endif

        cout << res << '\n';
    }

    return 0;
}
