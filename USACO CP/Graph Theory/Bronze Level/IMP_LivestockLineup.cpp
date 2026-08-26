// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=965

#include <bits/stdc++.h>
using namespace std;

constexpr int CNT(8);
const string COWS[CNT]{"Beatrice", "Belinda", "Bella", "Bessie", "Betsy", "Blue", "Buttercup", "Sue"}; // IMP: BEFORE C++20 WE CAN'T USE constexpr BEFORE string AS ONLY FROM C++20 ONWARDS string IS A LITERAL TYPE
unordered_map<string, int> cow_inds;                                                                   // Use unordered map for mapping string to int
vector<int> adj_list[CNT];
vector<int> order;
bitset<CNT> added;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("lineup.in", "r", stdin);
    freopen("lineup.out", "w", stdout);

    for (int i = 0; i < CNT; i++)
        cow_inds[COWS[i]] = i;

    int N;
    cin >> N;

    while (N--)
    {
        string cow1, cow2, trash;
        cin >> cow1 >> trash >> trash >> trash >> trash >> cow2; // IMP: TO TAKE INPUT STRINGS, UNIMPORTANT WORDS THROW INTO TRASH

        int c1 = cow_inds[cow1];
        int c2 = cow_inds[cow2];

        adj_list[c1].emplace_back(c2);
        adj_list[c2].emplace_back(c1);
    }

    order.reserve(CNT);
    for (int c = 0; c < CNT; c++)
        if (!added[c] && adj_list[c].size() <= 1)
        {
            added[c] = true;
            order.emplace_back(c);

            if (adj_list[c].size() == 1)
            {
                int prev = c;
                int at = adj_list[c][0];

                // Iterate through the whole linked list forming and that can happen only if adj_list[i].size() == 2 as otherwise the only element will be the prev from where we are going
                while (adj_list[at].size() == 2)
                {
                    added[at] = true;
                    order.emplace_back(at);

                    int a = adj_list[at][0];
                    int b = adj_list[at][1];

                    int temp_at = a == prev ? b : a;
                    prev = at;
                    at = temp_at;
                }
                added[at] = true; // add the last element of the linked list forming, i.e. the end which surely has just one element in its adjacency list
                order.emplace_back(at);
            }
        }

    for (int c : order)
        cout << COWS[c] << '\n';

    return 0;
}
