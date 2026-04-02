// Problem Link: https://saco-evaluator.org.za/cms/sapo2015z/tasks/jazz/description

#include <bits/stdc++.h>
using namespace std;

constexpr int N_MAX(501); // 1 extra index needed to make the dp recursion work without manual if-checks

int dp[N_MAX * N_MAX];
int id(int x, int y)
{
    return x * N_MAX + y;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int len = s.size();

    for (int len2 = 0; len2 < len; len2++) // NOTE: We don't iterate on left and right pointers instead on the length as before iterating on lenght i, lenght i-1 should be calculated not the rest of lefts or right pointer values
    {
        for (int l = 0; l + len2 < len; l++)
        {
            int r = l + len2;
            int index = id(l, r);

            if (l == r)
                dp[index] = 1;
            else
            {
                dp[index] = 1 + dp[id(l + 1, r)];
                for (int k = l + 1; k <= r; k++)
                    if (s[k] == s[l])
                        dp[index] = min(
                            dp[index],
                            dp[id(l + 1, k - 1)] + dp[id(k + 1, r)]);
            }
        }
    }

    cout << dp[id(0, len - 1)];
    return 0;
}
