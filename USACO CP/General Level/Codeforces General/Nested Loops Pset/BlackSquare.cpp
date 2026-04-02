#include <bits/stdc++.h>
using namespace std;

#define IMPOSSIBLE -1

int blacking(const int &min_i, const int &min_j, const int &max_i, const int &max_j, const vector<vector<char>> &characters);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; // no. of rows = n and no. of columns = m
    cin >> n >> m;

    int min_i = INT_MAX, max_i = INT_MIN;
    int min_j = INT_MAX, max_j = INT_MIN;

    vector<vector<char>> characters(n, vector<char>(m));
    for (int j = 0; j < n; j++)
    {
        for (int i = 0; i < m; i++)
        {
            cin >> characters[j][i];
            if (characters[j][i] == 'B')
            {
                min_i = min(min_i, i);
                max_i = max(max_i, i);
                min_j = min(min_j, j);
                max_j = max(max_j, j);
            }
        }
    }

    if (min_i == INT_MAX)
    {
        cout << 1 << '\n';
        return 0;
    }

    int side_i = max_i - min_i + 1;
    int side_j = max_j - min_j + 1;

    int num;
    if (side_i == side_j)
        num = blacking(min_i, min_j, max_i, max_j, characters);
    else if (side_i > side_j)
    {
        if (side_i > n)
        {
            cout << IMPOSSIBLE << '\n';
            return 0;
        }
        else
        {
            num = blacking(min_i, min_j, max_i, max_j, characters);
            num += side_i * (side_i - side_j);
        }
    }
    else
    {
        if (side_j > m)
        {
            cout << IMPOSSIBLE << '\n';
            return 0;
        }
        else
        {
            num = blacking(min_i, min_j, max_i, max_j, characters);
            num += side_j * (side_j - side_i);
        }
    }

    cout << num << '\n';
    return 0;
}

int blacking(const int &min_i, const int &min_j, const int &max_i, const int &max_j, const vector<vector<char>> &characters)
{
    int count = 0;
    for (int j = min_j; j <= max_j; j++)
    {
        for (int i = min_i; i <= max_i; i++)
        {
            if (characters[j][i] == 'W')
                count++;
        }
    }

    return count;
}

/*
1. The optimal way for min, max is to iterate over calculating min, max using cmath
2. Either use a very low and very high value or flagged initialization (with handling the initial case) of the variables at beginning
3. Using cin >> c for reading text
4. for INF you can either have user-defined values like 1e9 or std::numeric_limits<int>::max() as a constexpr from limits or INT_MAX as a macro from climits
5. In indexing and using indexes as calculations make sure to be sure abt +-1
6. Note down edge cases in the beginning of each question and make sure to handle them
*/
