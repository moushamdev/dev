// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/TWOPATHS

#include <bits/stdc++.h>
using namespace std;

#define FULL_SOLUTION

#define INT_MIN_LIM ((int)-2e9)
#define INT_MAX_LIM ((int)2e9)

#ifdef BRUTE_FORCE

int N, M, K;
int id(int &row, int &left, int &right, int &left_k, int &right_k)
{
    int id = row;
    id = id * M + left;
    id = id * M + right;
    id = id * (K + 1) + left_k;
    id = id * (K + 1) + right_k;

    return id;
};

int recurse(int row, int left, int right, int left_k, int right_k, const vector<vector<int>> &row_pref, vector<int> &dp)
{
    if (dp[id(row, left, right, left_k, right_k)] != INT_MIN_LIM)
        return dp[id(row, left, right, left_k, right_k)];

    int curr_row = row_pref[row][right + 1] - row_pref[row][left];

    if (row == 0)
        return dp[id(row, left, right, left_k, right_k)] = curr_row;

    if ((left > 0) && (left_k > 0))
        if (right_k > 0)
            return dp[id(row, left, right, left_k, right_k)] = (curr_row + max({recurse(row - 1, left - 1, right - 1, left_k - 1, right_k - 1, row_pref, dp), recurse(row - 1, left - 1, right, left_k - 1, right_k, row_pref, dp), recurse(row - 1, left, right - 1, left_k, right_k - 1, row_pref, dp), recurse(row - 1, left, right, left_k, right_k, row_pref, dp)}));
        else
            return dp[id(row, left, right, left_k, right_k)] = (curr_row + max(recurse(row - 1, left - 1, right, left_k - 1, right_k, row_pref, dp), recurse(row - 1, left, right, left_k, right_k, row_pref, dp)));
    else if (right_k > 0)
        return dp[id(row, left, right, left_k, right_k)] = (curr_row + max(recurse(row - 1, left, right - 1, left_k, right_k - 1, row_pref, dp), recurse(row - 1, left, right, left_k, right_k, row_pref, dp)));
    else
        return dp[id(row, left, right, left_k, right_k)] = (curr_row + recurse(row - 1, left, right, left_k, right_k, row_pref, dp));
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        cin >> N >> M >> K;

        vector<vector<int>> grid(N, vector<int>(M));
        for (auto &row : grid)
            for (int &cell : row)
                cin >> cell;

        vector<vector<int>> row_pref(N, vector<int>(M + 1));
        for (int row = 0; row < N; row++)
            for (int cell = 1; cell <= M; cell++)
                row_pref[row][cell] = row_pref[row][cell - 1] + grid[row][cell - 1];

        vector<int> dp(N * M * M * (K + 1) * (K + 1), INT_MIN_LIM);

        int res = INT_MIN_LIM;
        for (int r = K + 1; r < M; r++)
            for (int l = 0, end = r - K; l < end; l++)
                res = max(res, recurse(N - 1, l, r, K, K, row_pref, dp));

        cout << res << '\n';
    }

    return 0;
}

#endif

#ifdef SUBTASK_3

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        int N, M, K;
        cin >> N >> M >> K;

        if (K != 0)
            return 0;

        vector<vector<int>> grid(N, vector<int>(M));
        for (auto &row : grid)
            for (int &cell : row)
                cin >> cell;

        vector<int> col(M);
        for (int c = 0; c < M; c++)
            for (int r = 0; r < N; r++)
                col[c] += grid[r][c];

        vector<int> pref(M + 1);
        for (int i = 1; i <= M; i++)
            pref[i] = pref[i - 1] + col[i - 1];

        int res = INT_MIN_LIM;
        for (int i = 1; i <= M; i++)
            for (int j = 1; j < i; j++)
                res = max(res, pref[i] - pref[j - 1]);

        cout << res << '\n';
    }

    return 0;
}

#endif

#ifdef SUBTASK_4

int N, M, K;
int id(int &row, int &right_k)
{
    int id = row;
    id = id * (K + 1) + right_k;

    return id;
};

int recurse(int row, int right_k, const vector<vector<int>> &row_pref, vector<int> &dp)
{
    int right = M - 1 - (K - right_k);
    if (dp[id(row, right_k)] != INT_MIN_LIM)
        return dp[id(row, right_k)];

    int curr_row = row_pref[row][right + 1] - row_pref[row][0];

    if (row == 0)
        return dp[id(row, right_k)] = curr_row;

    if (right_k > 0)
        return dp[id(row, right_k)] = (curr_row + max(recurse(row - 1, right_k - 1, row_pref, dp), recurse(row - 1, right_k, row_pref, dp)));
    else
        return dp[id(row, right_k)] = (curr_row + recurse(row - 1, right_k, row_pref, dp));
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        cin >> N >> M >> K;
        if (K != M - 2)
            return 0;

        vector<vector<int>> grid(N, vector<int>(M));
        for (auto &row : grid)
            for (int &cell : row)
                cin >> cell;

        vector<vector<int>> row_pref(N, vector<int>(M + 1));
        for (int row = 0; row < N; row++)
            for (int cell = 1; cell <= M; cell++)
                row_pref[row][cell] = row_pref[row][cell - 1] + grid[row][cell - 1];

        /*
        Since the left is always at 0 and right starts at M-1
        so state of the states row, left, right, left_k, right_k
        left and left_k vanishes

        and right_k and right and dependent => right = M- 1 - (K - right_k)
         */

        vector<int> dp(N * (K + 1), INT_MIN_LIM);

        int res = INT_MIN_LIM;
        for (int r = K + 1; r < M; r++)
            for (int l = 0, end = r - K; l < end; l++)
                res = max(res, recurse(N - 1, K, row_pref, dp));

        cout << res << '\n';
    }

    return 0;
}

#endif

#ifdef FULL_SOLUTION

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        int N, M, K;
        cin >> N >> M >> K;

        vector<vector<int>> grid(N, vector<int>(M));
        for (auto &row : grid)
            for (int &cell : row)
                cin >> cell;

        vector<vector<int>> P(N, vector<int>(M + 1));
        for (int row = 0; row < N; row++)
            for (int cell = 1; cell <= M; cell++)
                P[row][cell] = P[row][cell - 1] + grid[row][cell - 1];

        /*
        In Brute Force,
        DP[i, l, r, x, y] = P[i, r+1] - P[i, l] + max(...)

        Note that inside the max is every combination of Rd, Rs, Ld, Ls
        where d represents going digonally and s is straight for R(ight) and L(eft)

        DP = current obs + future obs
        FUTURE OBS: So since every combination is taken we don't need to optimize for the maximum seperately instead we can optimize for R and L seperately
        CURRENT OBS: also P[i, r+1] and P[i, l] are purely independent

        In that case for any of R or L basically any strating point we need => row, current_index and K_left

        BASE CASE:
        Original base case is: return P[row][right + 1] - P[row][left];
        L(0, l, x) = P[0][l]
        R(0, r, y) = P[0][r+1]
        DP[0, l, r, x, y]  = R(0, r, y) - L(0, l, x) is BASE CASE

        RECURSIVE CASE:
        DP = P[i][r+1] - P[i][l] + max(Rd - Ld, Rd - Ls, Rs - Ld, Rs - Ls)
        but the term inside max is optimized seperately,
        max(Rd - Ld, Rd - Ls, Rs - Ld, Rs - Ls) = max(Rd, Rs) - min(Ls, Ld)
        DP[i, l, r, x, y] = ((P[i][r+1] + max(Rd, Rs)) - (P[i][l] + min(Ls, Ld)))
        So, putting Rd, Rs, Ld, Ls values
        R[i, r, y] = P[i][r+1] + max(R[i -1, r-1, y-1], R[i-1, r, y])
        L[i, l, x] = P[i][l] + min(L[i-1, l-1, x-1], L[i-1, l, x])
        */

        vector<int> L(M * (K + 1)), R(M * (K + 1));

        auto id = [&](int ind, int left) -> int
        {
            int index = ind;
            index = index * (K + 1) + left;

            return index;
        };

        // BASE CASES
        for (int l = 0; l < M; l++)
            for (int x = 0; x <= K; x++)
                L[id(l, x)] = P[0][l];
        for (int r = 0; r < M; r++)
            for (int y = 0; y <= K; y++)
                R[id(r, y)] = P[0][r + 1];

        // RECURSIVE CASES
        for (int i = 1; i < N; i++)
            for (int l = M - 1; l >= 0; l--)
                for (int x = 0; x <= K; x++)
                    if (l > 0 && x > 0)
                        L[id(l, x)] = P[i][l] + min(L[id(l - 1, x - 1)], L[id(l, x)]);
                    else
                        L[id(l, x)] = P[i][l] + L[id(l, x)];
        for (int i = 1; i < N; i++)
            for (int r = M - 1; r >= 0; r--)
                for (int y = 0; y <= K; y++)
                    if (r > 0 && y > 0)
                        R[id(r, y)] = P[i][r + 1] + max(R[id(r - 1, y - 1)], R[id(r, y)]);
                    else
                        R[id(r, y)] = P[i][r + 1] + R[id(r, y)];

        int res = INT_MIN_LIM;
        int min_L = INT_MAX_LIM;
        for (int r = K + 1; r < M; r++)
        {
            int l = r - K - 1; // new_l
            min_L = min(L[id(l, K)], min_L);
            res = max(res, R[id(r, K)] - min_L);
        }
        cout
            << res << '\n';
    }

    return 0;
}

#endif
