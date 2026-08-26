// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=989

#include <bits/stdc++.h>
using namespace std;

#define SOLUTION_NON_CONSTRUCTIVE

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("race.in", "r", stdin);
    freopen("race.out", "w", stdout);

    int K, N;
    cin >> K >> N;

    for (int i = 0; i < N; i++)
    {
        int X;
        cin >> X;

        /*
        TIME COMPLEXITY is same behind both of the following algorithms -> O(N root(K))

        1. Numbe rof iterations we do (per X) is directly proportional to top speed
        2. Bessie's top speed is O(root(K))

        To understand the fact (2),
          if bessie didn't have a speed limit, her ans would be first t that satisfied,
               t(t+1)/2 >= K
            t is proportional to root(K)
        
        So for each X we have O(root K)
        and each test case has N no. of Xs
        so O(N root(K))
        */

#ifdef SOLUTION_CONSTRUCTIVE

        /*
        Every second, Bessie has 3 choices
            1. Increase speed by 1
            2. Keep same speed
            3. Decrease speed by 1
        GREEDY IDEA: Always choose the fastest of these three that still allows you to finish legally
        */

        int left = K; // how much dist still left used to check that if we increase or keep same speed can we retrun to X in that left dist
        int speed = 0;
        int time = 0;

        // b + b+1 + b+2 + ... + a-1 + a
        auto sum = [](int a, int b = 1) -> long long
        {
            return b <= a ? ((a * (a + 1)) >> 1) - ((b * (b - 1)) >> 1) : 0;
        };

        while (left > 0)
        {
            if (left - speed + 1 >= sum(speed, X))
                speed++;
            else if (left - speed < sum(speed - 1, X))
                speed--;

            left -= speed;
            time++;
        }

        cout << time << '\n';

#endif

#ifdef SOLUTION_NON_CONSTRUCTIVE

        /*
        Bessie should continuously speed up until she's forced to slow down because of speed limit

        IDEA: Iterate over peak speed and maintain,
                current distance travelled so far
                distance required to slow down to max allowed speed at finish line
              When total distance covered (sum of above 2) >= K then we have the max peak speed and thus required time

        NOTE: This proves existence not optimal path unlike the previous algorithm which made the optimal path
              e.g. for K = 10, X = 1
                   this algorithm goes like 1 2 3 3 2 1 -> 6 secs in time but dist > K but what the algorithm proves is that any way even if we jst make it 10, we can't be faster than 6 secs
                                       like 1 2 2 2 2 1 -> 10 in dist but still 6 secs
                                       like 1 2 3 2 1 1 -> 10 in dist but still 6 secs

        INTUITION: Imagine the sequence,
                        1 2 3 3 2 1
                    The only wasted sitance is that you reached peak too early (or stay there for long),
                    you could delay it as,
                        1 2 2 3 2 1
                     or 1 2 2 2 2 1
                     or 1 2 3 2 1 1
                    But the total time taken stays same (you reduce the total distance by exactly 1 (or a controlled amount) without changing the total time.)
        */

        int speed_up_dist = 0;
        int slow_down_dist = 0;
        int time = 0;

        for (int curr_speed = 1;; curr_speed++)
        {
            speed_up_dist += curr_speed;
            time++;
            if (speed_up_dist + slow_down_dist >= K) // 1 2 3 4 3 2 1 for example (without repeating max speed if it is possible)
                break;

            if (curr_speed >= X)
            {
                slow_down_dist += curr_speed;
                time++;

                if (speed_up_dist + slow_down_dist >= K) // // 1 2 3 3 4 3 2 1 for example (with repeating max speed if it is possible)
                    break;
            }
        }

        cout << time << '\n';

#endif
    }

    return 0;
}
