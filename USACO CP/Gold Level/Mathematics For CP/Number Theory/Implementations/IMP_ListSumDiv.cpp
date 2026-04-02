#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    static constexpr int MAXN((int)1e6);
    static vector<int> divisors[MAXN];
    static int sumDiv[MAXN];

    []() -> void
    {
        for (int i = 1; i <= MAXN; i++)
        {
            for (int j = i; j <= MAXN; j += i)
            {
                divisors[j - 1].emplace_back(i);
                sumDiv[j - 1] += i;
            }
        }
    }();

    int q;
    cin >> q;

    while (q--)
    {
        int n;
        cin >> n;
        cout << "Divisors: ";
        for (int &elt : divisors[n - 1])
            cout << elt << ' ';
        cout << "Sum: " << sumDiv[n - 1];
    }

    return 0;
}
