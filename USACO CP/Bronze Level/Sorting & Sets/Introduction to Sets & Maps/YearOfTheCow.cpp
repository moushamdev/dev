// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1107

#include <bits/stdc++.h>
using namespace std;

#define ZODIAC_NUM 12

struct StringHash
{
    size_t operator()(const string &s) const
    {
        static const size_t RAND = chrono::steady_clock::now().time_since_epoch().count();
        return hash<string>{}(s) ^ RAND;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    unordered_map<string, int, StringHash> zodiac_num = {
        {"Ox", 0},
        {"Tiger", 1},
        {"Rabbit", 2},
        {"Dragon", 3},
        {"Snake", 4},
        {"Horse", 5},
        {"Goat", 6},
        {"Monkey", 7},
        {"Rooster", 8},
        {"Dog", 9},
        {"Pig", 10},
        {"Rat", 11},
    };

    unordered_map<string, pair<int, int>, StringHash> counter;
    counter.reserve(100);

    // Base case
    counter["Bessie"] = {0, 0};

    while (N--)
    {
        string info_cow, timeline, zodiac, ref_cow, _;
        cin >> info_cow >> _ >> _ >> timeline >> zodiac >> _ >> _ >> ref_cow;

        // IMP: Take reference jst frm single cow Bessie
        int zodiac_year = zodiac_num[zodiac];
        auto [ref_cow_dist, ref_cow_zodiac] = counter[ref_cow];

        int add = 0;
        if (timeline == "previous")
        {
            if (ref_cow_zodiac <= zodiac_year)
                add = ref_cow_zodiac + (ZODIAC_NUM - zodiac_year);
            else
                add = ref_cow_zodiac - zodiac_year;

            counter[info_cow] = {ref_cow_dist - add, zodiac_year};
        }
        else
        {
            if (ref_cow_zodiac < zodiac_year)
                add = zodiac_year - ref_cow_zodiac;
            else
                add = zodiac_year + (ZODIAC_NUM - ref_cow_zodiac);

            counter[info_cow] = {ref_cow_dist + add, zodiac_year};
        }
    }

    cout << abs(counter["Elsie"].first) << '\n';
    return 0;
}
