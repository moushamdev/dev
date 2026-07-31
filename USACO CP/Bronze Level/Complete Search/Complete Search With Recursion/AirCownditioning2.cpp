// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1276

#include <bits/stdc++.h>
using namespace std;

#define MAX_COST_LIM 1e6
#define STALLS_COUNT 100

int N, M;

struct COW
{
    int start_stall;
    int end_stall;
    int cooling;
};

struct AC
{
    int cost;
    int start_stall;
    int end_stall;
    int cooling;
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;

    vector<COW> cows(N);
    vector<AC> acs(M);

    for (COW &cow : cows)
        cin >> cow.start_stall >> cow.end_stall >> cow.cooling;

    for (AC &ac : acs)
        cin >> ac.start_stall >> ac.end_stall >> ac.cooling >> ac.cost;

    int min_cost = MAX_COST_LIM;

    // choose random subset of acs
    for (int i = 0; i < (1 << M); i++)
    {
        int curr_cost = 0;
        vector<int> stalls(STALLS_COUNT);
        for (int j = 0; j < M; j++)
            if ((1 << j) & i)
            {
                curr_cost += acs[j].cost;
                for (int a = acs[j].start_stall - 1, b = acs[j].end_stall; a < b; a++)
                    stalls[a] += acs[j].cooling;
            }

        bool working = true;
        for (COW &cow : cows)
        {
            for (int a = cow.start_stall - 1, b = cow.end_stall; a < b; a++)
                if (stalls[a] < cow.cooling)
                {
                    working = false;
                    break;
                }
            if (!working)
                break;
        }

        if (working)
            min_cost = min(min_cost, curr_cost);
    }

    cout << min_cost << '\n';
    return 0;
}
