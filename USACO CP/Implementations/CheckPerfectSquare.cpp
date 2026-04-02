#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Input a non-negative number less than or equal to 10^9: " << flush;
    int num;
    cin >> num;

    int l = 0, r = num;
    while (l <= r)
    {
        int mid = l + (r - l) / 2;
        long long temp = 1LL * mid * mid;
        if (temp == num)
        {
            cout << num << " is square of +-" << mid << '\n';
            return 0;
        }
        else if (temp > num)
            r = mid - 1;
        else
            l = mid + 1;
    }

    cout << num << " is not a perfect square" << '\n';
    return 0;
}
