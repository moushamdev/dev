// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=916

#include <bits/stdc++.h>
using namespace std;

#define COL 4

#define SOLUTION_CONFLICT_REPAIR

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("revegetate.in", "r", stdin);
    freopen("revegetate.out", "w", stdout);

    int N, M;
    cin >> N >> M;

    /*
    WRONG APPROACH: DFS traversal to the nodes and coloring them on the go  using stack (iterative approach)
                    This does produce valid coloring but not lexicographic

    LEXICOGRAPHIC QUESTIONS:
        Problem Type 1: Only 1 unique order exists so leicographic or not doesn't matter
        Problem Type 2: Main thing is to solve the problem, and the order can be transferred to lexicographic later
        Problem Type 3: Lexicographic needs to be inherently inside algorithm

    This problem is type 3.

    If we use stack say the edges are among pastures which can't be same color, then
     1-2, 2-100
    then here we deal with 100 before dealing with 3, 4, ... meaning we can never get lexicographic order even after post processing

    1-2
    1-3
    1-4
    2-3
    The DFS traversal will produce 1322 to 1233 after post processing both of which are corrrect but,
    But lexicographical correct ans is 1232
    */

    /*
    DATA STRUCTURE: Two pastures connected if they can't have same color
                    This way, we don't need two data structures of cows and pastures
    */

#ifdef SOLUTION_GREEDY_ADJ // O(N + M)

/*
Get to each pasture from first to last (lexicographic)
and for each check for the other pastures edged to it, and increase color of the current pasture till when its color not same as any of its edged
*/

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; i++)
    {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[max(a, b)].emplace_back(min(a, b)); // e.g. we have 2-7 edge then adj[7] has 2 i.e. when we wanna give 7 a color then we check the vector attached to 7 which are pastures smaller than 7 (for lexicographic order) so we use max, min concept
    }

    const int MAX_COLORS = 4;
    vector<int> color(N, 1);

    for (int i = 0; i < N; i++)
    {
        vector<bool> used(MAX_COLORS + 1);
        for (int a : adj[i])
            used[color[a]] = true;
        while (used[color[i]]) // increase color[i] till its unused
            color[i]++;
        cout << color[i];
    }

    cout << '\n';

#endif

#ifdef SOLUTION_CONFLICT_REPAIR // O(N^2)

/*
Start with all padtures with color 1
Whenever we go to any edge between pasture (which are stored in lexicographic order (in the pair<int, int> of cow vector we have .first < .second)),
    If the pastures are same color then we increase color of .second pasture
    Then we check its accordance with all previous pastures already colored, and if any of them violate due to this, then we change them
*/

    vector<pair<int, int>> cows(M);
    for (auto &[p1, p2] : cows)
    {
        cin >> p1 >> p2;
        p1--, p2--;

        if (p1 > p2)
            swap(p1, p2); // We want p1 < p2 so that when we encounter edge between p1 and p2 we change p2 for lexicographically smallest
    }

    vector<int> pastures(N, 1); // start with all '1' unless we find constraint not allowing it

    sort(cows.begin(), cows.end()); // lexicographical
    for (int i = 0; i < M; i++)
    {
        const auto &[p1, p2] = cows[i];

        if (pastures[p1] != pastures[p2])
            continue;

        pastures[p2]++; // if pastures not diff. color then increase color of p2 by 1 (NOTE: We don't need modulus etc as question explicitly states the no. of cows max one pasture connected to is 3 i.e. only 3 connected pastures at most with 4 colors so no issue)

        for (int j = 0; j < i; j++)
        {
            const auto &[a, b] = cows[j];
            if (pastures[a] == pastures[b])
                pastures[p2]++; // If any of the previous pastures conflict then change this (later) pasture
        }
    }

    for (int p : pastures)
        cout << p;
    cout << '\n';

#endif

    return 0;
}
