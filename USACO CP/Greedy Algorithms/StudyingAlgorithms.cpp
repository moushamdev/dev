#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, X;
    cin >> N >> X;

    set<int, less<int>> ints;
    for (int i = 0; i < N; i++)
    {
        int ai;
        cin >> ai;
        ints.insert(ai);
    }

    int count = 0;
    int sum = 0;
    for (auto& elt : ints)
    {
        if (sum + elt < X)
        {
            sum += elt;
            count++;
        }
        if (sum == x) break;
    }

    cout << count << '\n';
    return 0;
}
