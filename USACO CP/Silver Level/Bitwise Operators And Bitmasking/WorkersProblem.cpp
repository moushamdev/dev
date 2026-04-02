/*
Problem: here are N≤5000 workers. Each worker is available during some days of this month
(which has 30 days). For each worker, you are given a set of numbers, each from interval
[1,30], representing his/her availability. You need to assign an important project to two
workers but they will be able to work on the project only when they are both available.
Find two workers that are best for the job — maximize the number of days when both these
workers are available.
*/

#include <bits/stdc++.h>
using namespace std;

#define solution_manual

#ifdef solution_manual

constexpr int N_MAX = 5e3;
int workers[N_MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N; // no. of workers
    cin >> N;
    for (int i = 0; i < N; i++)
    {
        int num;
        cin >> num;
        while (num--)
        {
            int day;
            cin >> day;
            workers[i] |= 1 << day - 1;
        }
    }

    int max_days = 0;
    for (int i = 0; i < N - 1; i++)
        for (int j = i + 1; j < N; j++)
            max_days = max(max_days, __builtin_popcount(workers[i] & workers[j]));

    cout << max_days << '\n';
    return 0;
}

#endif

#ifdef solution_bitset
#endif
