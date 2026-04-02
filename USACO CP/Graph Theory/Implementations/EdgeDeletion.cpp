// Link: https://www.interviewbit.com/problems/delete-edge/

#include <bits/stdc++.h>
using namespace std;

int deleteEdge(vector<int> &A, vector<vector<int> > &B) // vector B is not adjacency list but list of edges
{
    static constexpr int M{(int)1e9 + 7};
    int len = A.size();
    
    // Make adjacency list from list of edges as pair of vertices
    vector<vector<int>> adj(len + 1);
    for (auto &e : B)
    {
        int u = e[0];
        int v = e[1];
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
    }
    
    vector<int> sum(len + 1), parents(len + 1); // all 1-indexed
    [&]() -> void {
        stack<pair<int, int>> st; // node, parent
        vector<int> order; // As we don't use state -> We can use new stack for this order instead of vector too
        st.emplace(1, 0);
        
        while (!st.empty())
        {
            auto [u, p] =  st.top();
            st.pop();
            parents[u] = p;
            order.emplace_back(u);
            for (int v : adj[u])
                if (v != p)
                    st.emplace(v, u);
        }
        
        for (int i = sum.size() - 1; i > 0; i--)
        {
            int u = order[i-1]; // order is 0-indexed we can't make it 1-indexed as w eare emplacing back every time
            sum[u] += A[u-1]; // A is 0-indexed
            if (parents[u] != 0)
                sum[parents[u]] += sum[u];
        }
    }();
    
    long long total = sum[1];
    long long res = 0;
    for (int i = 2; i <= len; i++)
        res = max(res, sum[i] * (total - sum[i]));
        
    return res % M;
}

