// Problem Link: https://www.spoj.com/problems/NAKANJ/?__cf_chl_tk=zBu10eMsHQdMfux.65v.sIjbVc0VL.lKUjBXLA6al1U-1769567745-1.0.1.1-zfeT9AlQ_AQubWjfyqaEubixkMM9vGb3epEDsq.5jvQ

#include <bits/stdc++.h>
using namespace std;

constexpr int LEN(8);
constexpr int LEFT('a'), BOTTOM('1'), RIGHT('h'), TOP('8');

constexpr pair<int, int> possibilities[]{{-2, 1}, {-1, 2}, {1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, -2}, {-2, -1}};
constexpr int size_possible(8);

vector<string> neighbors(string square)
{
    int curr_col = square[0], curr_row = square[1];
    vector<string> res;
    for (int i = 0; i < size_possible; i++)
    {
        int goto_col = curr_col + possibilities[i].first;
        int goto_row = curr_row + possibilities[i].second;
        if (goto_col >= LEFT && goto_row >= BOTTOM && goto_row <= TOP && goto_col <= RIGHT)
            res.emplace_back(string{(char)goto_col, (char)goto_row});
        // res.push_back({(char)goto_col, (char)goto_row});
        // res.emplace_back(initializer_list{(char)goto_col, (char)goto_row});
        // We can also use static_cast<char>(var_name) instead of (char)var_name
    }

    return res;
}

int bfs(string start, string dest)
{
    vector<bool> vis(LEN * LEN);
    auto id = [](int x, int y) -> int
    { return x * LEN + y; };

    queue<pair<string, int>> q; // node, level
    q.emplace(start, 0);
    vis[id(start[0] - LEFT, start[1] - BOTTOM)] = true;

    if (start == dest)
        return 0;

    while (!q.empty())
    {
        auto [curr_sq, level] = q.front();
        q.pop();

       for (string neighbor : neighbors(curr_sq))
        {
            int index = id(neighbor[0] - LEFT, neighbor[1] - BOTTOM);
            if (!vis[index])
            {
                vis[index] = true;
                if (neighbor == dest)
                    return level + 1;
                q.emplace(neighbor, level + 1);
            }
        }
    }

    return -1;
}

int main()
{
    int T;
    cin >> T;

    while (T--)
    {
        string start, dest;
        cin >> start >> dest;
        // a - h
        // 1 - 8

        cout << bfs(start, dest) << '\n';
    }
}
