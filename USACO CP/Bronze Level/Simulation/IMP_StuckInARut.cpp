// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1061

#include <bits/stdc++.h>
using namespace std;

#define solution_EventBasedChronologicalSimulation

// DOUBT -> WON'T WORK AS WE ARE CHECKING IT IN FIXED NO. OF PASSES BUT THE CASCADING CHAIN CAN BE LONGER EFFECTIVELY MEANIGN WE NEED TO CHRONOLOGICALLY SORT THE EVENTS AND CHECK WHICH EVENTS ARE VIABLE WHICH NOT, AND THAT IS WHAT WE DO IN NEXT APPROACH
/*
#ifdef solutionMathematicalSimulation

#define MAXN 50
#define INF 2e9

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<tuple<int, int, int>> details_north;
    vector<tuple<int, int, int>> details_east;
    details_north.reserve(MAXN);
    details_east.reserve(MAXN);

    for (int i = 0; i < N; i++)
    {
        char dirn;
        int x, y;
        cin >> dirn >> x >> y;

        if (dirn == 'N')
            details_north.emplace_back(i, x, y);
        else
            details_east.emplace_back(i, x, y);
    }

    vector<int> ans1(N, INF);
    for (int i = 0, len = details_north.size(); i < len; i++)
    {
        int res = INF;
        for (int j = 0, n = N - len; j < n; j++)
            if (get<2>(details_east[j]) > get<2>(details_north[i]) && get<1>(details_north[i]) >= get<1>(details_east[j]))
                if (get<1>(details_north[i]) - get<1>(details_east[j]) < get<2>(details_east[j]) - get<2>(details_north[i]))
                    res = min(res, get<2>(details_east[j]) - get<2>(details_north[i]));
        ans1[get<0>(details_north[i])] = res;
    }
    for (int i = 0, len = details_east.size(); i < len; i++)
    {
        int res = INF;
        for (int j = 0, n = N - len; j < n; j++)
            if (get<1>(details_north[j]) > get<1>(details_east[i]) && get<2>(details_east[i]) >= get<2>(details_north[j]) && ans1[get<0>(details_north[j])] + get<2>(details_north[j]) >= get<2>(details_east[i]))
                if (get<1>(details_north[j]) - get<1>(details_east[i]) > get<2>(details_east[i]) - get<2>(details_north[j]))
                    res = min(res, get<1>(details_north[j]) - get<1>(details_east[i]));
        ans1[get<0>(details_east[i])] = res;
    }

    vector<int> ans2(N, INF);
    for (int i = 0, len = details_east.size(); i < len; i++)
    {
        int res = INF;
        for (int j = 0, n = N - len; j < n; j++)
            if (get<1>(details_north[j]) > get<1>(details_east[i]) && get<2>(details_east[i]) >= get<2>(details_north[j]))
                if (get<1>(details_north[j]) - get<1>(details_east[i]) > get<2>(details_east[i]) - get<2>(details_north[j]))
                    res = min(res, get<1>(details_north[j]) - get<1>(details_east[i]));
        ans2[get<0>(details_east[i])] = res;
    }
    for (int i = 0, len = details_north.size(); i < len; i++)
    {
        int res = INF;
        for (int j = 0, n = N - len; j < n; j++)
            if (get<2>(details_east[j]) > get<2>(details_north[i]) && get<1>(details_north[i]) >= get<1>(details_east[j]) && ans2[get<0>(details_east[j])] + get<1>(details_east[j]) >= get<1>(details_north[i]))
                if (get<1>(details_north[i]) - get<1>(details_east[j]) < get<2>(details_east[j]) - get<2>(details_north[i]))
                    res = min(res, get<2>(details_east[j]) - get<2>(details_north[i]));
        ans2[get<0>(details_north[i])] = res;
    }

    vector<int> ans(N);
    for (int i = 0; i < N; i++)
        ans[i] = max(ans1[i], ans2[i]);

    for (const int &output : ans)
        if (output == INF)
            cout
                << "Infinity\n";
        else
            cout << output << '\n';

    return 0;
}

#endif
*/

#ifdef solution_EventBasedChronologicalSimulation

struct Cow
{
    char dir;
    int x, y;
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Cow> cows(N);
    for (Cow &cow : cows)
        cin >> cow.dir >> cow.x >> cow.y;

    // stop[i] = time when cow i stops (INT_MAX means "never stops" -> Infinity)
    vector<int> stop(N, INT_MAX);

    // stores all possible interactions: each element is (time_late, time_early, early, late)
    /*
    time_late -> when later cow reaches intersection (possible stop time)
    time_early -> when earlier cow reaches intersection
    early -> index of cow that arrives first (potential blocker)
    late -> index of cow that arrives later (may get stopped)
    */
    vector<tuple<int, int, int, int>> events;

    // Generate all valid intersections: Loop over all pairs where i must be East and j must be North and for each pair compute intersection arrival times
    for (int i = 0; i < N; i++)
        if (cows[i].dir == 'E')
            for (int j = 0; j < N; j++)
                if (cows[j].dir == 'N')
                {
                    int tE = cows[j].x - cows[i].x;
                    int tN = cows[i].y - cows[j].y;

                    // Ignore invalid cases
                    if (tE < 0 || tN < 0 || tE == tN)
                        continue;

                    // Decide who is earlier and who is later
                    if (tE < tN)
                        events.emplace_back(tN, tE, i, j);
                    else
                        events.emplace_back(tE, tN, j, i);
                }

    /*
    Sort events by time_late (first element of tuple)

    Reason:
       1. Process earliest stopping events first
       2. Ensures correct dependency handling
    */
    sort(events.begin(), events.end());

    // Process each event
    /*
    For each event:
       - early -> potential blocker
       - late -> potential victim
       - tEarly -> time early reaches intersection
       - tLate -> time late reaches intersection
    */
    for (auto &[tLate, tEarly, early, late] : events)
        // If late cow already stopped earlier -> skip
        if (stop[late] == INT_MAX)
            // If early cow stops BEFORE or AT reaching intersection -> skip
            if (stop[early] > tEarly)
                stop[late] = tLate;

    // Output
    for (int stopping_time : stop)
        if (stopping_time == INT_MAX)
            cout << "Infinity\n";
        else
            cout << stopping_time << '\n';

    return 0;
}

#endif
