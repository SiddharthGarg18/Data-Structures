#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void dfsHelper(int node, const vector<vector<int>>& adj, vector<bool>& visited,
               vector<int>& order) {
    visited[node] = true;
    order.push_back(node);

    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfsHelper(neighbor, adj, visited, order);
        }
    }
}

/**
 * Performs Depth First Search starting from `start` on adjacency list `adj`.
 */
vector<int> dfsTraversal(int vertices, const vector<vector<int>>& adj, int start) {
    vector<bool> visited(vertices, false);
    vector<int> order;
    dfsHelper(start, adj, visited, order);
    return order;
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

    vector<vector<int>> adj(vertices);
    cout << "Enter " << edges << " edges (u v) using 0-based vertex indices [0.."
         << vertices - 1 << "]:\n";
    for (int i = 0; i < edges; ++i) {
        int u = 0;
        int v = 0;
        if (!(cin >> u >> v) || u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cout << "Error: Invalid edge vertices.\n";
            return 1;
        }
        adj[u].push_back(v);
        if (!isDirected && u != v) {
            adj[v].push_back(u);
        }
    }

    for (int i = 0; i < vertices; ++i) {
        sort(adj[i].begin(), adj[i].end());
    }

    int start = 0;
    cout << "Enter starting vertex for DFS: ";
    if (!(cin >> start) || start < 0 || start >= vertices) {
        cout << "Error: Invalid starting vertex.\n";
        return 1;
    }

    vector<int> order = dfsTraversal(vertices, adj, start);
    cout << "DFS Traversal: ";
    for (size_t i = 0; i < order.size(); ++i) {
        cout << order[i];
        if (i + 1 < order.size()) {
            cout << " ";
        }
    }
    cout << "\n";
    return 0;
}
