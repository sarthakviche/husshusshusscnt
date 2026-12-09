#include <iostream>
#include <vector>
using namespace std;

const int INF = 1000000000;  // "no link / unreachable"

struct Edge {
    int from, to, cost;
};

// Print the path to 'node' by walking back through the parent[] array
void printPath(const vector<int>& parent, int node) {
    vector<int> path;
    for (int x = node; x != -1; x = parent[x]) path.push_back(x);

    for (int j = (int)path.size() - 1; j >= 0; j--) {
        cout << path[j];
        if (j > 0) cout << " -> ";
    }
}

// OSPF style: Dijkstra's shortest path
void dijkstra(const vector<vector<int>>& g, int src) {
    int n = g.size();
    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> done(n, false);
    dist[src] = 0;

    for (int round = 0; round < n; round++) {
        // Pick the closest node that is not finished yet
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] == INF) break;
        done[u] = true;

        // See if going through u gives a shorter path to its neighbours
        for (int v = 0; v < n; v++) {
            if (g[u][v] < INF && dist[v] > dist[u] + g[u][v]) {
                dist[v] = dist[u] + g[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "Dijkstra/OSPF shortest paths from " << src << ":\n";
    for (int i = 0; i < n; i++) {
        cout << "to " << i << ": ";
        if (dist[i] == INF) {
            cout << "unreachable\n";
        } else {
            cout << "cost=" << dist[i] << ", path ";
            printPath(parent, i);
            cout << '\n';
        }
    }
}

// RIP style: Bellman-Ford (keep relaxing every link)
void bellmanFord(int n, const vector<Edge>& edges, int src) {
    vector<int> dist(n, INF);
    dist[src] = 0;

    for (int round = 1; round < n; round++) {
        bool changed = false;
        for (const Edge& e : edges) {
            if (dist[e.from] != INF && dist[e.to] > dist[e.from] + e.cost) {
                dist[e.to] = dist[e.from] + e.cost;
                changed = true;
            }
        }
        if (!changed) break;
    }

    // If something can still improve, there is a negative cycle
    for (const Edge& e : edges) {
        if (dist[e.from] != INF && dist[e.to] > dist[e.from] + e.cost) {
            cout << "Negative-weight cycle detected.\n";
            return;
        }
    }

    cout << "Bellman-Ford/RIP distances from " << src << ":\n";
    for (int i = 0; i < n; i++) {
        cout << "to " << i << ": " << (dist[i] == INF ? -1 : dist[i]) << '\n';
    }
}

int main() {
    int n = 0, m = 0;
    cout << "Number of routers/nodes: ";
    cin >> n;
    cout << "Number of links: ";
    cin >> m;
    if (n <= 0 || m < 0) return 1;

    vector<vector<int>> g(n, vector<int>(n, INF));  // g[u][v] = link cost
    vector<Edge> edges;

    cout << "Enter each link: u v cost (0-based node IDs):\n";
    for (int i = 0; i < m; i++) {
        int u = 0, v = 0, w = 0;
        cin >> u >> v >> w;
        if (u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            cout << "Invalid link\n";
            return 1;
        }
        g[u][v] = w;  // links work in both directions
        g[v][u] = w;
        edges.push_back({u, v, w});
        edges.push_back({v, u, w});
    }

    int src = -1;
    cout << "Source router: ";
    cin >> src;
    if (src < 0 || src >= n) return 1;

    dijkstra(g, src);
    bellmanFord(n, edges, src);
    cout << "OSPF uses link-state information and Dijkstra; "
         << "RIP is distance-vector and is commonly explained using Bellman-Ford.\n";
}
