// Problem Link: https://codeforces.com/contest/1398/problem/C

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        long long good = 0;
        unordered_map<int, int> ct;
        ct[0]++; // BASE CASE ***IMP***
        int pref = 0;

        for (int j = 1; j <= n; j++)
        {
            char x;
            cin >> x;
            int a = x - '0';

            /*
            MATHEMATICAL FORMULA: prefix[j] - prefix[i-1] = j - i + 1
                                  prefix[j] - j = prefix[i-1] - (i-1)
                    So store prefix[a] - a for every position a

            INTUITION: prefix[j] - j is extra of during 0 to j
                       so for any subarray to be exactly same as length of subarray, i.e. no extra,
                       we need all that extra to come from before that subarray i.e. prefix[i-1] - (i-1)

            BASE CASE ***IMP*** : For 1-indexed array with arr[0] = 0 base case handeled
                                  But for 0-indexed array,
                                    for starting from index 0 we need to have something stored beforehand,
                                    so we make anothe p0 = 0 i.e. increasing freq[0] by 1
            */
            pref += a;
            int lhs = pref - j;
            auto it = ct.find(lhs);
            if (it != ct.end())
                good += it->second;
            ct[pref - j]++; // pref[i] - (i + 1)
        }

        cout << good << '\n';
    }

    return 0;
}
