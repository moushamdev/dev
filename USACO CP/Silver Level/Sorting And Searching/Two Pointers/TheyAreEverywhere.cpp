// Problem Link: https://codeforces.com/problemset/problem/701/C

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    string S;
    S.reserve(n);
    cin >> S;

    unordered_map<char, int> alphabet;
    for (char &c : S)
        alphabet[c] = 0;
    int total_distinct = alphabet.size();

    int ct = n;
    int l = 0, r = 0;
    alphabet[S[l]]++; // BASE CASE
    int curr_distinct = 1;
    while (r < n - 1)
    {
        r++;
        alphabet[S[r]]++;
        if (alphabet[S[r]] == 1)
            curr_distinct++;

        while (alphabet[S[l]] > 1)
        {
            alphabet[S[l]]--;
            l++;
        }

        if (curr_distinct == total_distinct)
            ct = min(ct, r - l + 1);
    }

    cout << ct << '\n';
    return 0;
}
