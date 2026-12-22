#include <bits/stdc++.h>
#include <iostream>
using namespace std;

class Kruskal {
    int n;
    vector<vector<pair<int,int> > > adj;   // adj[u] = {(v, w), ...}
    vector<int> parent;

    int find(int x) {
        if (parent[x] == x) return x;
        parent[x] = find(parent[x]);
        return parent[x];
    }

public:
    Kruskal(int n) : n(n), adj(n + 1), parent(n + 1) {
        for (int i = 0; i <= n; i++) parent[i] = i;
    }

    void addEdge(int u, int v, int w) {
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    int mst() {
        // collect each edge once as (w, (u, v))
        vector<pair<int, pair<int,int> > > edges;
        for (int u = 1; u <= n; u++)
            for (int i = 0; i < (int)adj[u].size(); i++) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;
                if (u < v) edges.push_back(make_pair(w, make_pair(u, v)));
            }

        sort(edges.begin(), edges.end());

        int total = 0, count = 0;
        for (int i = 0; i < (int)edges.size() && count < n - 1; i++) {
            int w = edges[i].first;
            int u = edges[i].second.first;
            int v = edges[i].second.second;
            int a = find(u), b = find(v);
            if (a == b) continue;      // same set, would form a cycle
            parent[a] = b;
            total += w;
            count++;
        }
        return total;
    }
};

int main() {
    Kruskal k(7);
    k.addEdge(1, 2, 28);
    k.addEdge(1, 6, 10);
    k.addEdge(2, 7, 14);
    k.addEdge(2, 3, 16);
    k.addEdge(7, 4, 18);
    k.addEdge(7, 5, 24);
    k.addEdge(6, 5, 25);
    k.addEdge(5, 4, 22);
    k.addEdge(4, 3, 12);

    cout << "MST cost: " << k.mst() << "\n";   // 99
}