#include <bits/stdc++.h>
#include <iostream>
using namespace std;

class Prim {
    int n;
    vector<vector<pair<int,int> > > adj;   // adj[u] = {(v, w), ...}

public:
    Prim(int n) : n(n), adj(n + 1) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    int mst() {
        vector<bool> inTree(n + 1, false);
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;  // {w, v}
        int total = 0;

        inTree[1] = true;
        for (int i = 0; i < (int)adj[1].size(); i++)
            pq.push(make_pair(adj[1][i].second, adj[1][i].first));

        int count = 1;
        while (!pq.empty() && count < n) {
            int w = pq.top().first;
            int v = pq.top().second;
            pq.pop();
            if (inTree[v]) continue;

            inTree[v] = true;
            total += w;
            count++;
            for (int i = 0; i < (int)adj[v].size(); i++)
                if (!inTree[adj[v][i].first])
                    pq.push(make_pair(adj[v][i].second, adj[v][i].first));
        }
        return total;
    }
};

int main() {
    Prim p(7);
    p.addEdge(1, 2, 28);
    p.addEdge(1, 6, 10);
    p.addEdge(2, 7, 14);
    p.addEdge(2, 3, 16);
    p.addEdge(7, 4, 18);
    p.addEdge(7, 5, 24);
    p.addEdge(6, 5, 25);
    p.addEdge(5, 4, 22);
    p.addEdge(4, 3, 12);

    cout << "MST cost: " << p.mst() << "\n";   // 99
}