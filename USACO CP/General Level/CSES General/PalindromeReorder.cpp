// Problem Link: https://cses.fi/problemset/task/1755

#include <bits/stdc++.h>
using namespace std;

#define INVALID "NO SOLUTION\n"
constexpr int ALPHABET(26);

int char_count[ALPHABET];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    cin >> line;

    for (int i = 0, n = line.size(); i < n; i++)
        char_count[line[i] - 'A']++;

    int odd_ind = -1;
    string res;
    for (int i = 0; i < ALPHABET; i++)
        if (char_count[i] & 1)
        {
            if (odd_ind != -1)
            {
                cout << INVALID;
                return 0;
            }
            odd_ind = i;
        }
        else
        {
            char_count[i] >>= 1;
            for (int j = 0; j < char_count[i]; j++)
                res.push_back(i + 'A'); // IMP: std::string has push_back but no emplace_back
        }
    if (odd_ind != -1)
        while (char_count[odd_ind]--)
            res.push_back(odd_ind + 'A');
    for (int i = ALPHABET - 1; i >= 0; i--)
        if (char_count[i] > 0)
            while (char_count[i]--)
                res.push_back(i + 'A');

    cout << res << '\n';
    return 0;
}
