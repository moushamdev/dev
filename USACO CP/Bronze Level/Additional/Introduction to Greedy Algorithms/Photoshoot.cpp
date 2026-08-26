// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1227

#include <bits/stdc++.h>
using namespace std;

int main()
{
ios:;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    string ordering;
    ordering.reserve(N);
    cin >> ordering;

    vector<int> ok;
    ok.reserve(N << 1);
    for (int i = 0; i < N; i += 2)
        if ((ordering[i] == 'G' && ordering[i + 1] == 'H'))
            ok.emplace_back(0);
        else if ((ordering[i] == 'H' && ordering[i + 1] == 'G'))
            ok.emplace_back(1);

    int end_ind = -1;
    for (int i = ok.size() - 1; i >= 0; i--)
        if (ok[i] == 0)
        {
            end_ind = i;
            break;
        }

    if (end_ind == -1)
    {
        cout << 0 << '\n';
        return 0;
    }

    int want = ok[0];
    int num = 0;

    for (int i = 1; i <= end_ind; i++)
        if (ok[i] != want)
        {
            num++;
            want = ok[i];
        }

    if (num % 2 == 0)
        num--;
    for (int i = 0; i <= end_ind; i++)
    {
        if (ok[i] == 1)
        {
            num--;
            break;
        }
        if (ok[i] == 0)
            break;
    }
    cout << num + 2 << '\n';
    return 0;
}
