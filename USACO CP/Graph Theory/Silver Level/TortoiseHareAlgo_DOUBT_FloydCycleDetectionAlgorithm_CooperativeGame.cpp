#include <bits/stdc++.h>
using namespace std;

#ifdef solution_DOUBT

#define FIRST_TWO "01"
#define FINISH_ALL "0123456789"

#define ALL "next 0 1 2 3 4 5 6 7 8 9\n"
#define FIRST "next 0\n"
#define SECOND "next 1\n"

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    bool met = false;
    while (!met)
    {
        cout << FIRST << flush;
        cout << FIRST << flush;
        cout << SECOND << flush;
        string trash;
        cin.ignore();
        getline(cin, trash), getline(cin, trash);
        string word;
        while (cin >> word)
            if (word == FIRST_TWO)
            {
                met = true;
                break;
            }
    }

    bool finish = false;
    while (!finish)
    {
        cout << ALL << flush;
        string word;
        while (cin >> word)
            if (word == FINISH_ALL)
                finish = true;
    }

    cout << "done\n";
    return 0;
}

#endif

#ifdef solution_NOTWORKING_USACO

constexpr int FRNDS(10);

// IMP constexpr doesn't exist for string, vector etc

#define FIRST_TWO {0, 1}
#define SECOND {1}
#define ALL {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}

vector<int> move_result(const vector<int> &to_move) // takes vector of frnds to be moved and outputs the vector with its ith index is the grp in which frnd i belongs to
{
    cout << "next ";
    // groups[i] = group index where friend i is standing

    for (size_t i = 0, n = to_move.size() - 1; i < n; i++)
        cout << to_move[i] << ' ';
    cout << to_move.back() << '\n' << flush;

    int grp_num;
    cin >> grp_num;
    vector<int> grps(FRNDS);
    for (int g = 0; g < grp_num; g++)
    {
        string grp;
        cin >> grp;
        for (char i : grp)
            grp[i - '0'] = g;
    }

    return grps;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    move_result(FIRST_TWO);
    vector<int> grps = move_result(SECOND);
    while (grps[0] != grps[1])
        move_result(FIRST_TWO), grps = move_result(SECOND);

    while (grps[2] != grps[1])
        grps = move_result(ALL);

    cout << "done\n";
    return 0;
}

#endif
