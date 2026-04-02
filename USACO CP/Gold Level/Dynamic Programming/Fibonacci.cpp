#include <bits/stdc++.h>
using namespace std;

long long dp[(int)1e5];

long long fibonacci_recursive(int i)
{
    // Top down approach
    if (!i)
        return 0;
    else if (i == 1)
        return 1;
    else if (dp[i] != -1)
        return dp[i];
    else
        return dp[i] = fibonacci_recursive(i - 1) + fibonacci_recursive(i - 2);
}

long long fibonacci_iterative(int i)
{
    dp[0] = 0;
    dp[1] = 1;
    for (int count = 2; count <= i; count++)
        dp[count] = dp[count - 1] + dp[count - 2];
    return dp[i];
}

int main()
{
    int n;
    cin >> n;
    memset(dp, -1, sizeof(dp));
    cout << fibonacci_iterative(n) << '\n';
    return 0;
}
