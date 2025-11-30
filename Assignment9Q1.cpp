#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int INF = 1000000000; 

void BFS(int start, vector<vector<pair<int,int>>>& adj) {
    int n = adj.size();
    vector<int> vis(n, 0);
    queue<int> q;

    vis[start] = 1;
    q.push(start);

    cout << "BFS: ";
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (auto &p : adj[u]) {
            int v = p.first;
            if (!vis[v]) {
                vis[v] = 1;
                q.push(v);
            }
        }
    }
    cout << "\n";
}

void DFSUtil(int u, vector<vector<pair<int,int>>>& adj, vector<int>& vis) {
    vis[u] = 1;
    cout << u << " ";
    for (auto &p : adj[u]) {
        int v = p.first;
        if (!vis[v])
            DFSUtil(v, adj, vis);
    }
}

void DFS(int start, vector<vector<pair<int,int>>>& adj) {
    int n = adj.size();
    vector<int> vis(n, 0);
    cout << "DFS: ";
    DFSUtil(start, adj, vis);
    cout << "\n";
}

struct DSU {
    vector<int> parent, rankv;

    DSU(int n) {
        parent.resize(n);
        rankv.resize(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int x, int y) {
        x = find(x); y = find(y);
        if (x != y) {
            if (rankv[x] < rankv[y]) swap(x, y);
            parent[y] = x;
            if (rankv[x] == rankv[y]) rankv[x]++;
        }
    }
};

struct Edge {
    int u, v, w;
};

void Kruskal(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(),
        [](Edge &a, Edge &b){ return a.w < b.w; });

    DSU dsu(n);
    int mst_cost = 0;

    cout << "Kruskal MST:\n";
    for (auto &e : edges) {
        if (dsu.find(e.u) != dsu.find(e.v)) {
            dsu.unite(e.u, e.v);
            cout << e.u << " - " << e.v << " (w=" << e.w << ")\n";
            mst_cost += e.w;
        }
    }
    cout << "Total MST cost (Kruskal): " << mst_cost << "\n\n";
}


void Prim(int n, vector<vector<pair<int,int>>>& adj) {
    vector<int> key(n, INF);
    vector<int> inMST(n, 0);
    vector<int> parent(n, -1);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    key[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = 1;

        for (auto &p : adj[u]) {
            int v = p.first;
            int w = p.second;

            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push({w, v});
            }
        }
    }

    int mst_cost = 0;
    cout << "Prim MST:\n";
    for (int i = 1; i < n; i++) {
        cout << parent[i] << " - " << i 
             << " (w=" << key[i] << ")\n";
        mst_cost += key[i];
    }
    cout << "Total MST cost (Prim): " << mst_cost << "\n\n";
}

void Dijkstra(int start, int n, vector<vector<pair<int,int>>>& adj) {
    vector<int> dist(n, INF);
    dist[start] = 0;

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;

        for (auto &p : adj[u]) {
            int v = p.first;
            int w = p.second;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "Dijkstra distances from " << start << ":\n";
    for (int i = 0; i < n; i++)
        cout << "Node " << i << ": " << dist[i] << "\n";
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int,int>>> adj(n);
    vector<Edge> edges;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }

    BFS(0, adj);
    DFS(0, adj);
    Kruskal(n, edges);
    Prim(n, adj);
    Dijkstra(0, n, adj);
}
