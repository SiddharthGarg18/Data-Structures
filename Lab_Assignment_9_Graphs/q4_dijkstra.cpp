#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

void printPath(int target, const vector<int>& parent) {
    vector<int> path;
    for (int curr = target; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
    }
    reverse(path.begin(), path.end());
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];
        if (i + 1 < path.size()) {
            cout << " -> ";
        }
    }
}

/**
 * Runs Dijkstra's algorithm from `source` on a graph with non-negative weights.
 */
void dijkstra(int vertices, const vector<vector<pair<int, long long>>>& adj, int source) {
    const long long INF = numeric_limits<long long>::max();
    vector<long long> dist(vertices, INF);
    vector<int> parent(vertices, -1);

    typedef pair<long long, int> QueueNode;
    priority_queue<QueueNode, vector<QueueNode>, greater<QueueNode>> pq;

    dist[source] = 0;
    pq.push(make_pair(0LL, source));

    while (!pq.empty()) {
        long long currentDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDist > dist[u]) {
            continue;
        }

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            long long weight = edge.second;
            if (dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    cout << "\nShortest paths from source vertex " << source << ":\n";
    for (int i = 0; i < vertices; ++i) {
        cout << "Vertex " << i << ": ";
        if (dist[i] == INF) {
            cout << "Unreachable\n";
        } else {
            cout << "distance = " << dist[i] << ", path = ";
            printPath(i, parent);
            cout << "\n";
        }
    }
}

int main() {
    int vertices = 0;
    int edges = 0;
    int isDirected = 0;

    cout << "Enter number of vertices (V) and edges (E): ";
    if (!(cin >> vertices >> edges) || vertices <= 0 || edges < 0) {
        cout << "Error: Invalid number of vertices or edges.\n";
        return 1;
    }

    cout << "Is graph directed? (1 for Yes, 0 for No): ";
    if (!(cin >> isDirected) || (isDirected != 0 && isDirected != 1)) {
        cout << "Error: Enter 1 for directed or 0 for undirected.\n";
        return 1;
    }

    vector<vector<pair<int, long long>>> adj(vertices);
    cout << "Enter " << edges << " weighted edges (u v w) with w >= 0 [0.."
         << vertices - 1 << "]:\n";
    for (int i = 0; i < edges; ++i) {
        int u = 0;
        int v = 0;
        long long w = 0;
        if (!(cin >> u >> v >> w) || u < 0 || u >= vertices || v < 0 || v >= vertices || w < 0) {
            cout << "Error: Invalid edge vertices or negative weight.\n";
            return 1;
        }
        adj[u].push_back(make_pair(v, w));
        if (!isDirected && u != v) {
            adj[v].push_back(make_pair(u, w));
        }
    }

    int source = 0;
    cout << "Enter source vertex: ";
    if (!(cin >> source) || source < 0 || source >= vertices) {
        cout << "Error: Invalid source vertex.\n";
        return 1;
    }

    dijkstra(vertices, adj, source);
    return 0;
}
