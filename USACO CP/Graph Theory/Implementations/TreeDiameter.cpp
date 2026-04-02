#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, int>>> tree; // 1-indexed

pair<int, int> max_dist(int root, int par = 0)
{
    int end = root, distance = 0;

    for (auto neighbor : tree[root])
    {
        int vert = neighbor.first;
        if (vert != par)
        {
            auto [e, d] = max_dist(vert, root);
            int temp = neighbor.second + d;
            if (temp > distance)
            {
                distance = temp;
                end = e;
            }
        }
    }

    return {end, distance};
}

pair<pair<int, int>, int> diameter() // returns end1, end2; distance
{
    int end1 = max_dist(1).first;
    auto [end2, dist] = max_dist(end1);

    return {{end1, end2}, dist};
}
