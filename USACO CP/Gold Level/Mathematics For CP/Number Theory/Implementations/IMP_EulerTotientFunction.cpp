#include <bits/stdc++.h>
using namespace std;

int phi(int n)
{
    int ans = n;
    for (int i = 2; 1LL * i * i <= n; i++)
    {
        if (n % i == 0)
        {
            while (n % i == 0)
                n /= i;
            ans -=  ans / i;
        }
    }
    if (n > 1)
        ans -= ans / n;
    return ans;
}

void precompute(int maxn, vector<int>& phi_val)
{
    phi_val.resize(maxn); // auto initializes too
    
    for (int i = 1; i < maxn; i++)
        phi_val[i] = i;
    for (int i = 2; i < maxn; i++)
        if (phi_val[i] == i)
            for (int j = i; j < maxn; j += i)
                phi_val[j] -= phi_val[j] / i;

    return;
}
