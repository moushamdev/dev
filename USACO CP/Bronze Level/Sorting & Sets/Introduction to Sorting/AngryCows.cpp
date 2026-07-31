// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=592

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("angry.in", "r", stdin);
    freopen("angry.out", "w", stdout);

    int N;
    cin >> N;

    vector<int> hays(N);
    for (int &hay : hays)
        cin >> hay;
    sort(hays.begin(), hays.end());

    int max_ct = 0;
    for (int t_ind = 0; t_ind < N; t_ind++)
    {
        int time = 0;
        int r = 1;

        vector<int> t_burst(N, -1);
        t_burst[t_ind] = time;

        int curr_t_end = t_ind;
        int future_t_end = -1;
        bool cont = true;

        while (cont)
            for (int i = 0; i < N; i++)
                if (t_burst[i] == time)
                {

                    int t_val = hays[i];
                    int r_begin = t_val - r;
                    int r_end = t_val + r;

                    // IMP: CHECKING FRM r_begin TO r_end DIRECTLY BY GETTING LOWER BOUNDS OF EACH

                    auto start_it = lower_bound(hays.begin(), hays.end(), r_begin); // LOWER BOUND ON BEGIN
                    auto end_it = upper_bound(hays.begin(), hays.end(), r_end);     // UPPER BOUND ON END

                    for (auto it = start_it; it != end_it; it++)
                    {
                        int id_to_put = distance(hays.begin(), it);
                        if (t_burst[id_to_put] == -1) // IMP: CHECK IF HAY ALREADY BURSTED
                        {
                            t_burst[id_to_put] = time + 1;
                            future_t_end = max(future_t_end, id_to_put);
                        }
                    }

                    if (i == curr_t_end)
                    {
                        if (future_t_end == -1)
                        {
                            cont = false;
                            break;
                        }

                        curr_t_end = future_t_end;
                        future_t_end = -1;

                        r++;
                        time++;
                        i = -1;
                    }
                }

        int ct = 0;
        for (int i = 0; i < N; i++)
            if (t_burst[i] != -1)
                ct++;

        max_ct = max(max_ct, ct);
    }

    cout << max_ct << '\n';
    return 0;
}
