// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1037

#include <bits/stdc++.h>
using namespace std;

struct State
{
    bool infected;
    int ki;
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("tracing.in", "r", stdin);
    freopen("tracing.out", "w", stdout);

    int N, T; // No. of cows, No. of interactions
    cin >> N >> T;

    vector<bool> end_state(N);
    vector<array<int, 3>> interactions(T); // time, cow1, cow2

    string S(N, ' ');
    cin >> S;
    for (int i = 0; i < N; i++)
        end_state[i] = (S[i] == '1');

    for (auto &interaction : interactions)
        cin >> interaction[0] >> interaction[1] >> interaction[2];
    sort(interactions.begin(), interactions.end());

    // x = no. of possible cows who could have been patient 0
    // y = smallest possible k consistent with the data
    // z = largest possible k consistent with the data
    int x = 0, y = T, z = 0;
    //--> check initializing values what to put

    for (int p0 = 0; p0 < N; p0++) // iterate over all possible patient 0
    {
        bool patient_loaded = false;

        if (end_state[p0] == 1)
            for (int k = 0; k <= T; k++)
            {
                vector<State> diseased(N, State{false, k});
                diseased[p0].infected = true;

                // Simulate interactions
                for (auto &interaction : interactions)
                {
                    int cow1 = interaction[1] - 1, cow2 = interaction[2] - 1;

                    if (diseased[cow1].infected && diseased[cow1].ki > 0)
                    {
                        if (diseased[cow2].infected && diseased[cow2].ki > 0)
                            diseased[cow1].ki--, diseased[cow2].ki--;

                        else
                        {
                            diseased[cow2].infected = true;
                            diseased[cow1].ki--;
                        }
                    }

                    else if (diseased[cow2].infected && diseased[cow2].ki > 0)
                    {
                        diseased[cow1].infected = true;
                        diseased[cow2].ki--;
                    }
                }

                bool works = true;
                // Compare vectors
                for (int i = 0; i < N; i++)
                    if (diseased[i].infected != end_state[i])
                    {
                        works = false;
                        break;
                    }

                if (works)
                {
                    y = min(y, k), z = max(z, k);

                    if (patient_loaded == false)
                    {
                        patient_loaded = true;
                        x++;
                    }
                }
            }
    }

    cout << x << ' ' << y << ' ';
    if (z < T)
        cout << z;
    else
        cout << "Infinity";

    return 0;
}
