// Problem Link: https://atcoder.jp/contests/agc015/tasks/agc015_c

#include <bits/stdc++.h>
using namespace std;

array<int, 3> operator+(const array<int, 3> &lhs, const array<int, 3> &rhs)
{
    array<int, 3> res;
    for (int i = 0; i < 3; i++)
        res[i] = lhs[i] + rhs[i];

    return res;
}

array<int, 3> operator-(const array<int, 3> &lhs, const array<int, 3> &rhs)
{
    array<int, 3> res;
    for (int i = 0; i < 3; i++)
        res[i] = lhs[i] - rhs[i];

    return res;
}

ostream &operator<<(ostream &os, const array<int, 3> &output)
{
    os << output[0] - output[1] - output[2];
    return os;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    /*
    V. V. IMP: For every pair of 2 blue squares a and b, there is at most one path that starts from 'a'
               and through edges (which exists only between 2 side by side adjacent blue squares)
               finally reaches b, without traversing same square more than once
            [GIVEN IN QUESTION]

    => Graph here is a FOREST
    => no. of connected components = V - E

    In this question,
        V = #{blue cells inside rectangle}
        ans = blue cells - horizontal blue edges - vertical blue edges
    */

    int N, M, Q;
    cin >> N >> M >> Q;

    vector<string> grid(N, string(M, ' '));
    for (int i = 0; i < N; i++)
        cin >> grid[i];

    vector<vector<array<int, 3>>> prefix(N + 1, vector<array<int, 3>>(M + 1));
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= M; j++)
        {
            char S = grid[i - 1][j - 1];
            prefix[i][j] = prefix[i - 1][j] + prefix[i][j - 1] - prefix[i - 1][j - 1];

            if (S == '1')
            {
                prefix[i][j][0]++;

                if (j > 1 && grid[i - 1][j - 2] == '1')
                    prefix[i][j][1]++;
                if (i > 1 && grid[i - 2][j - 1] == '1')
                    prefix[i][j][2]++;
            }
        }

    while (Q--)
    {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        /*
        V. V. IMP:
            For a rectangle defined by (x1, y1) and (x2, y2)
            Since the edges are stored in the bigger val. of x and y
            => when 
            
        */
        cout << array<int, 3>{(prefix[x2][y2][0] - prefix[x2][y1 - 1][0] - prefix[x1 - 1][y2][0] + prefix[x1 - 1][y1 - 1][0]),
                              (prefix[x2][y2][1] - prefix[x2][y1][1] - prefix[x1 - 1][y2][1] + prefix[x1 - 1][y1][1]),
                              (prefix[x2][y2][2] - prefix[x2][y1 - 1][2] - prefix[x1][y2][2] + prefix[x1][y1 - 1][2])}
             << '\n';
    }

    return 0;
}
