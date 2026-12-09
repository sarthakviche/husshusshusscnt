#include <iostream>
#include <vector>
using namespace std;

const int INF = 1000000000;  // "no link / unreachable"

int main() {
    int n = 0, m = 0;
    cout << "Number of routers: ";
    cin >> n;
    cout << "Number of links: ";
    cin >> m;
    if (n <= 0 || m < 0) return 1;

    vector<vector<int>> g(n, vector<int>(n, INF));  // g[u][v] = link cost

    cout << "Enter undirected links u v cost (0-based):\n";
    for (int i = 0; i < m; i++) {
        int u = 0, v = 0, w = 0;
        cin >> u >> v >> w;
        if (u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            cout << "Invalid link\n";
            return 1;
        }
        g[u][v] = w;  // links work in both directions
        g[v][u] = w;
    }

    int src = -1;
    cout << "Source router: ";
    cin >> src;
    if (src < 0 || src >= n) return 1;

    vector<int> dist(n, INF);    // shortest known cost from src
    vector<int> parent(n, -1);   // previous router on that path
    vector<bool> done(n, false);
    dist[src] = 0;

    for (int round = 0; round < n; round++) {
        // Pick the closest router that is not finished yet
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] == INF) break;
        done[u] = true;

        // See if going through u gives a shorter path to its neighbours
        for (int v = 0; v < n; v++) {
            if (g[u][v] != INF && dist[v] > dist[u] + g[u][v]) {
                dist[v] = dist[u] + g[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "Shortest paths (OSPF SPF/Dijkstra demonstration):\n";
    for (int v = 0; v < n; v++) {
        cout << src << " -> " << v << ": ";
        if (dist[v] == INF) {
            cout << "unreachable\n";
            continue;
        }

        // Rebuild the path by walking back through parent[]
        vector<int> path;
        for (int x = v; x != -1; x = parent[x]) path.push_back(x);

        cout << "cost " << dist[v] << ", path ";
        for (int i = (int)path.size() - 1; i >= 0; i--) {
            cout << path[i];
            if (i > 0) cout << " -> ";
        }
        cout << '\n';
    }
}
